#include <array>
#include <boost/capy/cond.hpp>
#include <boost/capy/test/run_blocking.hpp>
#include <chrono>
#include <cstdint>
#include <exception>
#include <stop_token>
#include <thread>
#include <tuple>
#include <utility>

#include "BrilliantESPWifi/Scanner.hpp"
#include "WifiTestContext.hpp"
#include "esp_wifi.h"
#include "esp_wifi_types_generic.h"
#include "unity.h"

using brilliant::ESPWifi::Scanner;
using brilliant::ESPWifi::test::wifiTestContext;

TEST_CASE("Scanner completes an asynchronous scan", "[wifi][scanner]") {
  auto& context = wifiTestContext();
  TEST_ASSERT_TRUE_MESSAGE(context.ready(), context.error().c_str());

  std::array<wifi_ap_record_t, 8> records{};
  boost::capy::io_result<uint16_t> result;
  Scanner scanner(context.driver());

  boost::capy::test::run_blocking(
      [&](boost::capy::io_result<uint16_t> scanResult) {
        result = std::move(scanResult);
      })(scanner.scan(records));

  TEST_ASSERT_FALSE_MESSAGE(result.ec, result.ec.message().c_str());
  const auto count = std::get<0>(result.values);
  TEST_ASSERT_TRUE_MESSAGE(count <= records.size(), "count > records.size()");
  auto mode = context.driver().getMode();
  TEST_ASSERT_TRUE_MESSAGE(mode.has_value(), mode.error().message().c_str());
  TEST_ASSERT_EQUAL(WIFI_MODE_NULL, *mode);
}

TEST_CASE("Scanner stops an in-progress scan when cancelled",
          "[wifi][scanner]") {
  auto& context = wifiTestContext();
  TEST_ASSERT_TRUE_MESSAGE(context.ready(), context.error().c_str());

  const auto previousMode = context.driver().getMode();
  TEST_ASSERT_TRUE_MESSAGE(previousMode.has_value(),
                           previousMode.error().message().c_str());

  wifi_scan_config_t config{};
  config.scan_type = WIFI_SCAN_TYPE_PASSIVE;
  config.channel = 1;
  config.scan_time.passive = 1200;

  std::array<wifi_ap_record_t, 8> records{};
  boost::capy::io_result<uint16_t> result;
  std::stop_source stopSource;
  std::exception_ptr scanException;

  // stop_source uses pthread functions that panic when called from
  // freeRTOS tasks so request_stop() and the actual cancellation 
  // need to be performed in a thread.
  // In practice, EventAwaitable coroutines will almost always be 
  // executed on a thread, most likely a threadpool so this shouldn't 
  // be an issue.
  std::thread t{[&stopSource]() {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    stopSource.request_stop();
  }};
  Scanner scanner(context.driver());

  std::thread scanThread{[&]() {
    boost::capy::test::run_blocking(
        stopSource.get_token(),
        [&](boost::capy::io_result<uint16_t> scanResult) {
          result = std::move(scanResult);
        },
        [&](std::exception_ptr exception) {
          scanException = std::move(exception);
        })(scanner.scan(records, &config));
  }};
  t.join();
  scanThread.join();

  TEST_ASSERT_FALSE_MESSAGE(scanException, "Scanner coroutine threw");
  TEST_ASSERT_TRUE_MESSAGE(result.ec == boost::capy::cond::canceled,
                           result.ec.message().c_str());

  const auto restoredMode = context.driver().getMode();
  TEST_ASSERT_TRUE_MESSAGE(restoredMode.has_value(),
                           restoredMode.error().message().c_str());
  TEST_ASSERT_EQUAL(*previousMode, *restoredMode);

  // ensure the scan was actually stopped by Scanner
  TEST_ASSERT_FALSE(context.driver().setMode(WIFI_MODE_STA));
  const auto restartedScan = esp_wifi_scan_start(&config, false);
  (void)esp_wifi_scan_stop();
  (void)esp_wifi_clear_ap_list();
  const auto modeReset = context.driver().setMode(*previousMode);

  TEST_ASSERT_EQUAL(ESP_OK, restartedScan);
  TEST_ASSERT_FALSE_MESSAGE(modeReset, modeReset.message().c_str());
}
