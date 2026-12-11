/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#include "BrilliantESPWifi/Scanner.hpp"

#include <algorithm>
#include <cstdint>

#include "BrilliantESPEventAwaitable/EventAwaitable.hpp"
#include "BrilliantESPEventLoop/EventLoop.hpp"
#include "WifiError.hpp"
#include "boost/capy/ex/this_coro.hpp"
#include "boost/capy/io_result.hpp"
#include "esp_wifi.h"
#include "esp_wifi_types_generic.h"

namespace brilliant::ESPWifi {

  struct WifiEvent {};

  Scanner::Scanner(Driver& driver) : _driver(driver) {}

  auto Scanner::scan(std::span<wifi_ap_record_t> records,
                     const wifi_scan_config_t* config)
      -> boost::capy::io_task<uint16_t> {
    const auto modeResult = _driver.getMode();
    if (modeResult && *modeResult != WIFI_MODE_APSTA &&
        *modeResult != WIFI_MODE_STA) {
      if (const auto ec = _driver.setMode(
              *modeResult == WIFI_MODE_AP ? WIFI_MODE_APSTA : WIFI_MODE_STA)) {
        co_return {ec, 0u};
      }
    } else if (!modeResult) {
      co_return {modeResult.error(), 0u};
    }

    auto [ec, numAps] =
        co_await [](Scanner* self, const wifi_scan_config_t* config, std::span<wifi_ap_record_t> records) -> boost::capy::io_task<uint16_t> {
      if (const auto ec = self->_driver.start()) {
        // TODO test if this fails if start was already called. Shouldn't?
        co_return {ec, 0u};
      }

      auto eventLoop = ESPEventLoop::EventLoop::getDefault();
      if (!eventLoop) {
        co_return {eventLoop.error(), 0u};
      }

      auto scanEvent = ESPEventLoop::EventAwaitable<WifiEvent>::create(
          *eventLoop.value(), WIFI_EVENT, WIFI_EVENT_SCAN_DONE, 2);
      if (!scanEvent) {
        co_return {scanEvent.error(), 0u};
      }

      if (const auto ret = esp_wifi_scan_start(config, false); ret != ESP_OK) {
        co_return {std::make_error_code(Errc{ret}), 0u};
      }

      // don't care about the event struct, just that we received the event
      if (const auto [ec, _] = co_await scanEvent->wait(); ec) {
        // wait was cancelled or failed, stop scanning
        esp_wifi_scan_stop();
        // if this fails there are bigger problems
        esp_wifi_clear_ap_list();
        co_return {ec, 0u};
      }

      uint16_t numAps = static_cast<uint16_t>(records.size());
      if (const auto ret =
              esp_wifi_scan_get_ap_records(&numAps, records.data());
          ret != ESP_OK) {
        esp_wifi_clear_ap_list();
        co_return {std::make_error_code(Errc{ret}), numAps};
      }

      if (const auto ret = esp_wifi_clear_ap_list(); ret != ESP_OK) {
        co_return {std::make_error_code(Errc{ret}), numAps};
      }

      co_return {{}, numAps};
    }(this, config, records);

    // reset to previous mode and restart
    if (const auto ec2 = _driver.setMode(*modeResult)) {
      co_return {ec ? ec : ec2, numAps};
    }
    if (const auto ec2 = _driver.start()) {
      co_return {ec ? ec : ec2, numAps};
    }

    co_return {ec, numAps};
  }
}  // namespace brilliant::ESPWifi
