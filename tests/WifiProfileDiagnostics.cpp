// SPDX-License-Identifier: GPL-3.0-or-later
#include "frontend/qt_sdl/WifiProfileSelection.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace melonDS;
static void SetOverride(const char* value)
{
#ifdef _WIN32
    _putenv_s("MELONDS_TEST_WIFI_PROFILE", value ? value : "");
#else
    if (value) setenv("MELONDS_TEST_WIFI_PROFILE", value, 1);
    else unsetenv("MELONDS_TEST_WIFI_PROFILE");
#endif
}
static void Check(bool ok) { if (!ok) throw std::runtime_error("Radio diagnostic override policy failed"); }
int main()
{
    SetOverride(nullptr);
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Ranger);
    Check(ConnectivityWifiProfileForGameCode("APAE") == WifiProfile::Legacy);
    SetOverride("ranger");
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
    Check(ConnectivityWifiProfileForGameCode("APAE") == WifiProfile::Ranger);
#else
    Check(ConnectivityWifiProfileForGameCode("APAE") == WifiProfile::Legacy);
#endif
    SetOverride("legacy");
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Legacy);
#else
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Ranger);
#endif
    SetOverride("invalid");
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Ranger);
    Check(ConnectivityWifiProfileForGameCode("IPKE") == WifiProfile::Legacy);
    SetOverride(nullptr);
    std::cout << "PASS automatic profiles, diagnostic overrides, invalid-value fallback and release-build isolation\n";
}
