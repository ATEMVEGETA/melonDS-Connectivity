// SPDX-License-Identifier: GPL-3.0-or-later
#include "NDS.h"
#include "frontend/qt_sdl/WifiProfileSelection.h"
#include <iostream>

using namespace melonDS;
using W = Wifi;

int main()
{
    unsigned cases = 0;
    for (const int rf : {2, 3})
    for (const bool gen4First : {false, true})
    for (const char* gen4 : {"ADAE", "APAJ", "CPUF", "IPKE", "IPGS"})
    for (const char* gen5 : {"IRBO", "IRAJ"})
    {
        NDS client, host;
        client.SPI.FW.Data.RFChipType = host.SPI.FW.Data.RFChipType = rf;
        client.Wifi.RequestProfile(ConnectivityWifiProfileForGameCode(gen4));
        client.Wifi.Reset();
        host.Wifi.Reset();
        bool firmware = true;
        client.Wifi.SetProfileSelector([&] {
            return ConnectivityWifiProfileForGameCode(gen4, firmware);
        });
        host.Wifi.SetProfileSelector([&] { return ConnectivityWifiProfileForGameCode(gen5); });
        const auto start = [](NDS& n) {
            n.Wifi.SetPowerCnt(2);
            n.Wifi.Write(W::W_PowerUS, 0);
        };
        if (gen4First) { start(client); start(host); }
        else { start(host); start(client); }
        assert(client.Wifi.GetProfile() == WifiProfile::Legacy);
        assert(host.Wifi.GetProfile() == WifiProfile::Legacy);
        client.Wifi.Write(W::W_MACAddr0, 0x1234);
        auto* const timer = client.Target;
        firmware = false;
        client.Wifi.SetPowerCnt(2);
        assert(client.Wifi.GetProfile() == WifiProfile::Legacy);
        assert(client.Wifi.Read(W::W_MACAddr0) == 0x1234 && client.Target == timer);
        client.Tick();
        client.Wifi.SetPowerCnt(0);
        assert(!client.Scheduled);
        start(client);
        assert(client.Wifi.GetProfile() == WifiProfile::Ranger && client.Scheduled);
        assert(client.Registrations == client.Unregistrations + 1);
        client.Wifi.Write(W::W_USCountCnt, 1);
        client.Wifi.Write(W::W_USCompareCnt, 1);
        client.Wifi.Write(W::W_USCount0, 1064);
        client.Wifi.Write(W::W_USCompare0, 1025);
        assert(!(client.Wifi.Read(W::W_IF) & (1 << 14)));
        Savestate save;
        client.Wifi.DoSavestate(&save);
        save.Finish();
        assert(!save.Error);
        Savestate load(save.Buffer(), save.Length(), false);
        client.Wifi.DoSavestate(&load);
        assert(!load.Error && client.Wifi.GetProfile() == WifiProfile::Ranger);
        ++cases;
    }
    for (const char* code : {"ARGE", "YP2J", "B3RE", "IRBO", "IREO", "Y6OE", "Y8PE", ""})
        assert(ConnectivityWifiProfileForGameCode(code, true) == WifiProfileForGameCode(code));
    std::cout << "PASS " << cases << " pair-selection cases: either launch order, all Gen4, Black/White, "
                 "RF2/RF3; active radio pinned, firmware/game power-cycle selection, "
                 "Ranger timer unchanged, per-mode savestate\n";
}
