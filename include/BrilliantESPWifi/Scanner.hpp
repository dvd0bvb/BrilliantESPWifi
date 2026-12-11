/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

/**
 * @file Scanner.hpp
 * @brief Asynchronous Wi-Fi access-point scanning.
 */

 #pragma once

#include <boost/capy.hpp>
#include <optional>
#include <span>

#include "BrilliantESPWifi/Driver.hpp"
#include "esp_wifi_types_generic.h"

namespace brilliant::ESPWifi {

  /**
   * @brief Scans for nearby Wi-Fi access points.
   *
   * The referenced Driver must outlive the Scanner. Scan completion is
   * observed through the default ESP event loop, and the Wi-Fi driver remains
   * started after scanning.
   */
  class Scanner {
  public:
    /**
     * @brief Creates a scanner using an existing Wi-Fi driver.
     * @param driver Driver used to configure and start Wi-Fi.
     */
    Scanner(Driver& driver);

    /**
     * @brief Performs an asynchronous Wi-Fi scan.
     *
     * The scanner selects a station-capable mode for the scan and restores the
     * previous mode before completing. Cancellation requests that ESP-IDF stop
     * the active scan.
     * @param records Writable storage for discovered access-point records.
     *        The storage must remain valid until the task completes.
     * @param config Scan configuration, or nullptr to use ESP-IDF defaults.
     *        A non-null configuration must remain valid until the task
     *        completes.
     * @return An I/O task yielding an error code and the number of records
     *         copied into @p records.
     */
    auto scan(std::span<wifi_ap_record_t> records,
              const wifi_scan_config_t* config = nullptr)
        -> boost::capy::io_task<uint16_t>;

  private:
    Driver& _driver;
  };

}  // namespace brilliant::ESPWifi
