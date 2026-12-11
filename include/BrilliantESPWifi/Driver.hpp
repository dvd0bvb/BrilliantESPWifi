/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

/**
 * @file Driver.hpp
 * @brief RAII interface to the ESP-IDF Wi-Fi driver.
 */

#pragma once

#include <expected>
#include <system_error>

#include "esp_wifi_types_generic.h"
#include "sdkconfig.h"

namespace brilliant::ESPWifi {

  /**
   * @brief Owns and controls the process-wide ESP-IDF Wi-Fi driver.
   *
   * Network interfaces are not created or owned by this class.
   */
  class Driver {
  public:
    /** @brief Stops and deinitializes the owned Wi-Fi driver. */
    ~Driver();

    /** @brief Copying Wi-Fi driver ownership is not supported. */
    Driver(const Driver&) = delete;

    /** @brief Copy assignment is not supported. */
    auto operator=(const Driver&) -> Driver& = delete;

    /**
     * @brief Transfers Wi-Fi driver ownership from another object.
     * @param other Driver to move from.
     */
    Driver(Driver&& other);

    /**
     * @brief Transfers ownership when this object does not already own it.
     *
     * If this object already owns the process-wide driver, it retains
     * ownership and @p other becomes non-owning.
     * @param other Driver to move from.
     * @return A reference to this driver.
     */
    auto operator=(Driver&& other) -> Driver&;

    /**
     * @brief Initializes NVS and the Wi-Fi driver.
     *
     * The driver is initialized in WIFI_MODE_NULL. Only one owning Driver can
     * exist for the process-wide ESP-IDF Wi-Fi driver.
     * @return The owning driver, or an initialization error.
     */
    static auto create() -> std::expected<Driver, std::error_code>;

    /**
     * @brief Starts Wi-Fi using the currently configured mode.
     * @return An empty error code on success, or an ESP-IDF error.
     */
    auto start() -> std::error_code;

    /**
     * @brief Sets the Wi-Fi operating mode.
     * @param mode Mode to set.
     * @return An empty error code on success, or an ESP-IDF error.
     */
    auto setMode(wifi_mode_t mode) -> std::error_code;

    /**
     * @brief Gets the current Wi-Fi operating mode.
     * @return The mode, or an ESP-IDF error.
     */
    auto getMode() -> std::expected<wifi_mode_t, std::error_code>;

    /**
     * @brief Sets the station interface configuration.
     * @note ESP-IDF requires a mutable configuration reference.
     * @param config Station configuration.
     * @return An empty error code on success, or an ESP-IDF error.
     */
    auto setSTAConfig(wifi_config_t& config) -> std::error_code;

#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
    /**
     * @brief Sets the access-point interface configuration.
     * @note ESP-IDF requires a mutable configuration reference.
     * @param config Access-point configuration.
     * @return An empty error code on success, or an ESP-IDF error.
     */
    auto setAPConfig(wifi_config_t& config) -> std::error_code;
#endif

    /**
     * @brief Requests a station connection using the configured credentials.
     *
     * This returns when the request is submitted; connection completion is
     * reported through Wi-Fi events.
     * @return An empty error code on success, or an ESP-IDF error.
     */
    auto connect() -> std::error_code;

  private:
    Driver();

    bool _ownsDriver;
  };

}  // namespace brilliant::ESPWifi
