/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <system_error>

#include "esp_err.h"
#include "esp_wifi_types_generic.h"

namespace brilliant::ESPWifi {

  struct Errc {
    esp_err_t err;
  };

  struct ReasonErrc {
    wifi_err_reason_t err;
  };

  class WifiErrorCategory : public std::error_category {
    [[nodiscard]] inline auto name() const noexcept -> const char* override {
      return "WifiError";
    }

    [[nodiscard]] inline auto message(int e) const -> std::string override {
      return esp_err_to_name(e);
    }
  };

  class ReasonErrorCategory : public std::error_category {
    [[nodiscard]] inline auto name() const noexcept -> const char* override {
      return "WifiReason";
    }

    [[nodiscard]] inline auto message(int e) const -> std::string override {
      switch (static_cast<wifi_err_reason_t>(e)) {
      case WIFI_REASON_UNSPECIFIED:
        return "Unspecified reason";
      case WIFI_REASON_AUTH_EXPIRE:
        return "Authentication expired";
      case WIFI_REASON_AUTH_LEAVE:
        return "Authentication left";
      case WIFI_REASON_DISASSOC_DUE_TO_INACTIVITY:
        return "Disassociated due to inactivity";
      case WIFI_REASON_ASSOC_TOOMANY:
        return "Too many associated stations";
      case WIFI_REASON_CLASS2_FRAME_FROM_NONAUTH_STA:
        return "Class 2 frame from non-authenticated station";
      case WIFI_REASON_CLASS3_FRAME_FROM_NONASSOC_STA:
        return "Class 3 frame from non-associated station";
      case WIFI_REASON_ASSOC_LEAVE:
        return "Association left";
      case WIFI_REASON_ASSOC_NOT_AUTHED:
        return "Association not authenticated";
      case WIFI_REASON_DISASSOC_PWRCAP_BAD:
        return "Disassociated due to bad power capability";
      case WIFI_REASON_DISASSOC_SUPCHAN_BAD:
        return "Disassociated due to bad supported channel";
      case WIFI_REASON_BSS_TRANSITION_DISASSOC:
        return "Disassociated due to BSS transition";
      case WIFI_REASON_IE_INVALID:
        return "Invalid information element";
      case WIFI_REASON_MIC_FAILURE:
        return "MIC failure";
      case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
        return "4-way handshake timed out";
      case WIFI_REASON_GROUP_KEY_UPDATE_TIMEOUT:
        return "Group key update timed out";
      case WIFI_REASON_IE_IN_4WAY_DIFFERS:
        return "IE in 4-way handshake differs";
      case WIFI_REASON_GROUP_CIPHER_INVALID:
        return "Invalid group cipher";
      case WIFI_REASON_PAIRWISE_CIPHER_INVALID:
        return "Invalid pairwise cipher";
      case WIFI_REASON_AKMP_INVALID:
        return "Invalid AKMP";
      case WIFI_REASON_UNSUPP_RSN_IE_VERSION:
        return "Unsupported RSN IE version";
      case WIFI_REASON_INVALID_RSN_IE_CAP:
        return "Invalid RSN IE capability";
      case WIFI_REASON_802_1X_AUTH_FAILED:
        return "802.1X authentication failed";
      case WIFI_REASON_CIPHER_SUITE_REJECTED:
        return "Cipher suite rejected";
      case WIFI_REASON_TDLS_PEER_UNREACHABLE:
        return "TDLS peer unreachable";
      case WIFI_REASON_TDLS_UNSPECIFIED:
        return "TDLS unspecified";
      case WIFI_REASON_SSP_REQUESTED_DISASSOC:
        return "SSP requested disassociation";
      case WIFI_REASON_NO_SSP_ROAMING_AGREEMENT:
        return "No SSP roaming agreement";
      case WIFI_REASON_BAD_CIPHER_OR_AKM:
        return "Bad cipher or AKM";
      case WIFI_REASON_NOT_AUTHORIZED_THIS_LOCATION:
        return "Not authorized in this location";
      case WIFI_REASON_SERVICE_CHANGE_PERCLUDES_TS:
        return "Service change precludes TS";
      case WIFI_REASON_UNSPECIFIED_QOS:
        return "Unspecified QoS reason";
      case WIFI_REASON_NOT_ENOUGH_BANDWIDTH:
        return "Not enough bandwidth";
      case WIFI_REASON_MISSING_ACKS:
        return "Missing ACKs";
      case WIFI_REASON_EXCEEDED_TXOP:
        return "Exceeded TXOP";
      case WIFI_REASON_STA_LEAVING:
        return "Station leaving";
      case WIFI_REASON_END_BA:
        return "End of Block Ack";
      case WIFI_REASON_UNKNOWN_BA:
        return "Unknown Block Ack";
      case WIFI_REASON_TIMEOUT:
        return "Timeout";
      case WIFI_REASON_PEER_INITIATED:
        return "Peer initiated disassociation";
      case WIFI_REASON_AP_INITIATED:
        return "AP initiated disassociation";
      case WIFI_REASON_INVALID_FT_ACTION_FRAME_COUNT:
        return "Invalid FT action frame count";
      case WIFI_REASON_INVALID_PMKID:
        return "Invalid PMKID";
      case WIFI_REASON_INVALID_MDE:
        return "Invalid MDE";
      case WIFI_REASON_INVALID_FTE:
        return "Invalid FTE";
      case WIFI_REASON_TRANSMISSION_LINK_ESTABLISH_FAILED:
        return "Transmission link establishment failed";
      case WIFI_REASON_ALTERATIVE_CHANNEL_OCCUPIED:
        return "Alternative channel occupied";
      case WIFI_REASON_BEACON_TIMEOUT:
        return "Beacon timeout";
      case WIFI_REASON_NO_AP_FOUND:
        return "No AP found";
      case WIFI_REASON_AUTH_FAIL:
        return "Authentication failed";
      case WIFI_REASON_ASSOC_FAIL:
        return "Association failed";
      case WIFI_REASON_HANDSHAKE_TIMEOUT:
        return "Handshake timeout";
      case WIFI_REASON_CONNECTION_FAIL:
        return "Connection failed";
      case WIFI_REASON_AP_TSF_RESET:
        return "AP TSF reset";
      case WIFI_REASON_ROAMING:
        return "Roaming";
      case WIFI_REASON_ASSOC_COMEBACK_TIME_TOO_LONG:
        return "Association comeback time too long";
      case WIFI_REASON_SA_QUERY_TIMEOUT:
        return "SA query timeout";
      case WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY:
        return "No AP found with compatible security";
      case WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD:
        return "No AP found in auth mode threshold";
      case WIFI_REASON_NO_AP_FOUND_IN_RSSI_THRESHOLD:
        return "No AP found in RSSI threshold";
      }
      return "Unknown Wi-Fi reason";
    }
  };

}  // namespace brilliant::ESPWifi

namespace std {
  inline auto make_error_code(brilliant::ESPWifi::Errc errc) -> error_code {
    static brilliant::ESPWifi::WifiErrorCategory category;
    return {static_cast<int>(errc.err), category};
  }

  inline auto make_error_code(brilliant::ESPWifi::ReasonErrc errc)
      -> error_code {
    static brilliant::ESPWifi::ReasonErrorCategory category;
    return {static_cast<int>(errc.err), category};
  }

  template <>
  struct is_error_code_enum<brilliant::ESPWifi::Errc> : true_type {};

  template <>
  struct is_error_code_enum<brilliant::ESPWifi::ReasonErrc> : true_type {};
}  // namespace std
