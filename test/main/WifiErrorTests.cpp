#include <string>
#include <system_error>

#include "WifiError.hpp"
#include "esp_err.h"
#include "esp_wifi_types_generic.h"
#include "unity.h"

using brilliant::ESPWifi::Errc;
using brilliant::ESPWifi::ReasonErrc;

TEST_CASE("Wi-Fi ESP error codes preserve their category and value",
          "[wifi][error]") {
  const auto error = std::make_error_code(Errc{ESP_ERR_INVALID_ARG});

  TEST_ASSERT_EQUAL_STRING("WifiError", error.category().name());
  TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, error.value());
  TEST_ASSERT_EQUAL_STRING(esp_err_to_name(ESP_ERR_INVALID_ARG),
                           error.message().c_str());
}

TEST_CASE("Wi-Fi disconnect reasons have readable messages", "[wifi][error]") {
  const auto error = std::make_error_code(ReasonErrc{WIFI_REASON_AUTH_FAIL});
  TEST_ASSERT_EQUAL_STRING("WifiReason", error.category().name());
  TEST_ASSERT_EQUAL_STRING("Authentication failed", error.message().c_str());

  const auto unknown = std::make_error_code(
      ReasonErrc{static_cast<wifi_err_reason_t>(0xffff)});
  TEST_ASSERT_EQUAL_STRING("Unknown Wi-Fi reason", unknown.message().c_str());
}
