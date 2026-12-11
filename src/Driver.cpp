/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#include "BrilliantESPWifi/Driver.hpp"

#include <cstdint>
#include <utility>

#include "BrilliantESPNvs/Nvs.hpp"
#include "WifiError.hpp"
#include "esp_wifi.h"

namespace brilliant::ESPWifi {

  Driver::~Driver() {
    if (_ownsDriver) {
      esp_wifi_stop();
      esp_wifi_deinit();
    }
  }

  Driver::Driver(Driver&& other)
      : _ownsDriver(std::exchange(other._ownsDriver, false)) {}

  auto Driver::operator=(Driver&& other) -> Driver& {
    if (this != &other) {
      if (!_ownsDriver) {
        _ownsDriver = std::exchange(other._ownsDriver, false);
      } else {
        other._ownsDriver = false;
      }
    }
    return *this;
  }

  auto Driver::create() -> std::expected<Driver, std::error_code> {
    // ensure NVS is set up
    if (const auto result = ESPNvs::Nvs::get(); !result) {
      return std::unexpected(result.error());
    }

    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    if (const auto ret = esp_wifi_init(&config); ret != ESP_OK) {
      return std::unexpected(std::make_error_code(Errc{ret}));
    }
    if (const auto ret = esp_wifi_set_mode(WIFI_MODE_NULL); ret != ESP_OK) {
      esp_wifi_deinit();
      return std::unexpected(std::make_error_code(Errc{ret}));
    }

    return Driver();
  }

  std::error_code Driver::start() {
    if (const auto ret = esp_wifi_start(); ret != ESP_OK) {
      return std::make_error_code(Errc{ret});
    }
    return {};
  }

  std::error_code Driver::setMode(wifi_mode_t mode) {
    if (const auto ret = esp_wifi_set_mode(mode); ret != ESP_OK) {
      return std::make_error_code(Errc{ret});
    }
    return {};
  }

  std::expected<wifi_mode_t, std::error_code> Driver::getMode() {
    wifi_mode_t mode{};
    if (const auto ret = esp_wifi_get_mode(&mode); ret != ESP_OK) {
      return std::unexpected(std::make_error_code(Errc{ret}));
    }
    return mode;
  }

#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
  auto Driver::setAPConfig(wifi_config_t& config) -> std::error_code {
    return std::make_error_code(Errc{esp_wifi_set_config(WIFI_IF_AP, &config)});
  }
#endif

  auto Driver::setSTAConfig(wifi_config_t& config) -> std::error_code {
    return std::make_error_code(
        Errc{esp_wifi_set_config(WIFI_IF_STA, &config)});
  }

  auto Driver::connect() -> std::error_code {
    return std::make_error_code(Errc{esp_wifi_connect()});
  }

  Driver::Driver() : _ownsDriver(true) {}

}  // namespace brilliant::ESPWifi
