// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef MELONDS_WIFI_PROFILE_SELECTION_H
#define MELONDS_WIFI_PROFILE_SELECTION_H

#include <string_view>
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
#include <cstdlib>
#endif
#include "WifiBackend.h"

namespace melonDS
{
constexpr WifiProfile WifiProfileForGameCode(std::string_view code)
{
    const auto game = code.substr(0, 3);
    // Ranger and its receiving games must agree before either radio starts.
    const bool ranger = game == "ARG" || game == "YP2" || game == "B3R";
    const bool generation4 = game == "ADA" || game == "APA" || game == "CPU" ||
                             game == "IPK" || game == "IPG";
    return ranger || generation4
        ? WifiProfile::Ranger : WifiProfile::Legacy;
}

inline WifiProfile ConnectivityWifiProfileForGameCode(std::string_view code, bool firmware = false)
{
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
    if (const char* value = std::getenv("MELONDS_TEST_WIFI_PROFILE"))
    {
        if (std::string_view(value) == "ranger") return WifiProfile::Ranger;
        if (std::string_view(value) == "legacy") return WifiProfile::Legacy;
    }
#endif
    const auto game = code.substr(0, 3);
    const bool generation4 = game == "ADA" || game == "APA" || game == "CPU" ||
                             game == "IPK" || game == "IPG";
    // An inserted Gen4 cartridge is not the program running in Download Play.
    // Keep that receiver on the legacy radio used by the Relocator host.
    return generation4 && firmware ? WifiProfile::Legacy : WifiProfileForGameCode(code);
}
}
#endif
