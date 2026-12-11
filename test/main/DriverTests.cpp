#include <cstring>

#include "BrilliantESPWifi/Driver.hpp"
#include "WifiTestContext.hpp"
#include "esp_wifi.h"
#include "unity.h"

using brilliant::ESPWifi::Driver;
using brilliant::ESPWifi::test::wifiTestContext;

TEST_CASE("Driver initializes and changes Wi-Fi mode", "[wifi][driver]") {
  auto& context = wifiTestContext();
  TEST_ASSERT_TRUE_MESSAGE(context.ready(), context.error().c_str());

  auto& driver = context.driver();
  const auto initialMode = driver.getMode();
  TEST_ASSERT_TRUE(initialMode.has_value());
  TEST_ASSERT_EQUAL(WIFI_MODE_NULL, initialMode.value());

  TEST_ASSERT_FALSE(driver.setMode(WIFI_MODE_STA));
  const auto stationMode = driver.getMode();
  TEST_ASSERT_TRUE(stationMode.has_value());
  TEST_ASSERT_EQUAL(WIFI_MODE_STA, stationMode.value());

  wifi_config_t staConfig{};
  constexpr char ssid[] = "wifi-unit-test";
  std::memcpy(staConfig.sta.ssid, ssid, sizeof(ssid));
  TEST_ASSERT_FALSE(driver.setSTAConfig(staConfig));

#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
  TEST_ASSERT_FALSE(driver.setMode(WIFI_MODE_AP));

  wifi_config_t apConfig{};
  constexpr char apSsid[] = "wifi-unit-test-ap";
  std::memcpy(apConfig.ap.ssid, apSsid, sizeof(apSsid));
  apConfig.ap.ssid_len = sizeof(apSsid) - 1;
  apConfig.ap.authmode = WIFI_AUTH_OPEN;
  apConfig.ap.max_connection = 1;
  TEST_ASSERT_FALSE(driver.setAPConfig(apConfig));
#endif

  TEST_ASSERT_FALSE(driver.setMode(WIFI_MODE_NULL));
}

TEST_CASE("Driver rejects a second Wi-Fi initialization", "[wifi][driver]") {
  auto& context = wifiTestContext();
  TEST_ASSERT_TRUE_MESSAGE(context.ready(), context.error().c_str());

  auto secondDriver = Driver::create();
  TEST_ASSERT_FALSE(secondDriver.has_value());
  TEST_ASSERT_EQUAL_STRING("WifiError", secondDriver.error().category().name());
  TEST_ASSERT_EQUAL(ESP_ERR_INVALID_STATE, secondDriver.error().value());
}
