// SPDX-License-Identifier: GPL-3.0-or-later
// Runs against the real radios with the ROM-free NDS event fixture.
#include "NDS.h"
#include <iostream>

using namespace melonDS;
using W = Wifi;

static void SetCounter(Wifi& wifi, u64 value)
{
    wifi.Write(W::W_USCount3, value >> 48);
    wifi.Write(W::W_USCount2, value >> 32);
    wifi.Write(W::W_USCount1, value >> 16);
    wifi.Write(W::W_USCount0, value);
}

static void SetCompare(Wifi& wifi, u64 value, bool rearm = true)
{
    wifi.Write(W::W_USCompare3, value >> 48);
    wifi.Write(W::W_USCompare2, value >> 32);
    wifi.Write(W::W_USCompare1, value >> 16);
    wifi.Write(W::W_USCompare0, value | (rearm ? 1 : 0));
}

int main()
{
    unsigned cases = 0;
    for (const auto profile : {WifiProfile::Legacy, WifiProfile::Ranger})
    for (const int rf : {2, 3})
    for (const int console : {0, 1})
    for (const u64 interval : {1024ULL, 0x123456789400ULL})
    {
        NDS n;
        n.ConsoleType = console;
        n.SPI.FW.Data.RFChipType = rf;
        n.Wifi.RequestProfile(profile);
        n.Wifi.Reset();
        auto& wifi = n.Wifi;
        wifi.SetPowerCnt(2);
        wifi.Write(W::W_PowerUS, 0);
        wifi.Write(W::W_USCountCnt, 1);
        wifi.Write(W::W_USCompareCnt, 1);
        wifi.Write(W::W_IE, 1 << 14);
        SetCounter(wifi, interval);
        // Let the millisecond comparison pass before software rearms it.
        for (int tick = 0; tick < 5; ++tick) n.Tick();
        wifi.Write(W::W_IF, 0xffff);
        const int before = n.IRQs;
        SetCompare(wifi, interval);
        if (!(wifi.Read(W::W_IF) & (1 << 14)) || n.IRQs != before + 1)
        {
            std::cerr << "FAIL missed current-interval rearm profile=" << int(profile)
                      << " RF=" << rf << " console=" << console << '\n';
            return 1;
        }
        wifi.Write(W::W_IF, 0xffff);
        for (int tick = 0; tick < 8; ++tick) n.Tick();
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        SetCompare(wifi, interval + 1024);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        for (int tick = 0; tick < 128; ++tick) n.Tick();
        assert(wifi.Read(W::W_IF) & (1 << 14));
        wifi.Write(W::W_IF, 0xffff);
        SetCompare(wifi, interval);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        SetCounter(wifi, interval + 40);
        SetCompare(wifi, interval, false);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        wifi.Write(W::W_USCompareCnt, 0);
        SetCompare(wifi, interval);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        wifi.Write(W::W_USCompareCnt, 1);
        wifi.Write(W::W_USCountCnt, 0);
        SetCompare(wifi, interval);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        wifi.Write(W::W_USCountCnt, 1);
        wifi.SetPowerCnt(0);
        SetCompare(wifi, interval);
        assert(!(wifi.Read(W::W_IF) & (1 << 14)));
        ++cases;
    }
    std::cout << "PASS " << cases << " comparator cases: both radios, RF2/RF3, DS/DSi, "
                 "64-bit clocks, immediate/future/past, disabled and no duplicate IRQ\n";
}
