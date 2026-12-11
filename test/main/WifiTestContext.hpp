#pragma once

#include <optional>
#include <string>
#include <utility>

#include "BrilliantESPEventLoop/EventLoop.hpp"
#include "BrilliantESPNetif/Netif.hpp"
#include "BrilliantESPWifi/Driver.hpp"

namespace brilliant::ESPWifi::test {

  class WifiTestContext {
  public:
    WifiTestContext() {
      if (auto eventLoop = ESPEventLoop::EventLoop::getDefault(); !eventLoop) {
        _error = eventLoop.error().message();
        return;
      }

      auto staNetif = ESPNetif::Netif::createDefaultWifiSta();
      if (!staNetif) {
        _error = staNetif.error().message();
        return;
      }
      _staNetif.emplace(std::move(*staNetif));

#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
      auto apNetif = ESPNetif::Netif::createDefaultWifiAp();
      if (!apNetif) {
        _error = apNetif.error().message();
        return;
      }
      _apNetif.emplace(std::move(*apNetif));
#endif

      auto created = Driver::create();
      if (!created) {
        _error = created.error().message();
        return;
      }
      _driver.emplace(std::move(*created));
    }

    ~WifiTestContext() {
      _driver.reset();
#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
      _apNetif.reset();
#endif
      _staNetif.reset();
    }

    auto ready() const -> bool { return _driver.has_value(); }

    auto error() const -> const std::string& { return _error; }

    auto driver() -> Driver& { return *_driver; }

  private:
    std::string _error;
    std::optional<ESPNetif::Netif> _staNetif;
#ifdef CONFIG_ESP_WIFI_SOFTAP_SUPPORT
    std::optional<ESPNetif::Netif> _apNetif;
#endif
    std::optional<Driver> _driver;
  };

  inline auto wifiTestContext() -> WifiTestContext& {
    static WifiTestContext context;
    return context;
  }

}  // namespace brilliant::ESPWifi::test
