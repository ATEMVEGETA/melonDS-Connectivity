// SPDX-License-Identifier: GPL-3.0-or-later
#include "frontend/qt_sdl/WifiProfileSelection.h"
#include <cstdlib>
#include <iostream>
#include <string>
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
    for (const char* prefix : {"ARG", "YP2", "B3R", "ADA", "APA", "CPU", "IPK", "IPG"})
        for (const char region : std::string("EPJKFDIS"))
            Check(ConnectivityWifiProfileForGameCode(std::string(prefix) + region) == WifiProfile::Ranger);
    for (const char* code : {"", "A", "AP", "IRBO", "IRAO", "IREO", "IRDO", "Y8PE", "Y6OE", "Y6XP", "ABCE"})
        Check(ConnectivityWifiProfileForGameCode(code) == WifiProfile::Legacy);
    SetOverride("ranger");
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
    Check(ConnectivityWifiProfileForGameCode("Y8PE") == WifiProfile::Ranger);
#else
    Check(ConnectivityWifiProfileForGameCode("Y8PE") == WifiProfile::Legacy);
#endif
    SetOverride("legacy");
#ifdef MELONDS_CONNECTIVITY_DIAGNOSTICS
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Legacy);
#else
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Ranger);
#endif
    SetOverride("invalid");
    Check(ConnectivityWifiProfileForGameCode("ARGE") == WifiProfile::Ranger);
    Check(ConnectivityWifiProfileForGameCode("IPKE") == WifiProfile::Ranger);
    Check(ConnectivityWifiProfileForGameCode("IRBO") == WifiProfile::Legacy);
    SetOverride(nullptr);
    std::cout << "PASS 64 regional Ranger/Gen4 IDs; Gen5, Event and firmware defaults; diagnostic/release isolation\n";
}
