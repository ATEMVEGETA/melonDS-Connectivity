/*
    Copyright 2016-2026 melonDS team

    This file is part of melonDS.

    melonDS is free software: you can redistribute it and/or modify it under
    the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    melonDS is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with melonDS. If not, see http://www.gnu.org/licenses/.
*/

#include "CartRetailIR.h"
#include "../NDS.h"
#include "../Utils.h"
#include <algorithm>

// CartRetailIR: NDS cartridge with IR transceiver (Pokémon games)
// the IR transceiver is connected to the SPI interface, with a passthrough command for SRAM access

namespace melonDS
{
using Platform::Log;
using Platform::LogLevel;

namespace NDSCart
{

CartRetailIR::CartRetailIR(const u8* rom, u32 len, u32 chipid, u32 irversion, bool badDSiDump, ROMListEntry romparams, std::unique_ptr<u8[]>&& sram, u32 sramlen, void* userdata) :
    CartRetailIR(CopyToUnique(rom, len), len, chipid, irversion, badDSiDump, romparams, std::move(sram), sramlen, userdata)
{
}

CartRetailIR::CartRetailIR(
    std::unique_ptr<u8[]>&& rom,
    u32 len,
    u32 chipid,
    u32 irversion,
    bool badDSiDump,
    ROMListEntry romparams,
    std::unique_ptr<u8[]>&& sram,
    u32 sramlen,
    void* userdata
) :
    CartRetail(std::move(rom), len, chipid, badDSiDump, romparams, std::move(sram), sramlen, userdata, CartType::RetailIR),
    IRVersion(irversion)
{
}

CartRetailIR::~CartRetailIR() = default;

void CartRetailIR::Reset()
{
    CartRetail::Reset();

    Platform::IRClose(UserData);
    IRCmd = 0;
    IRPos = 0;
    memset(TxBuf, 0, sizeof(TxBuf));
    memset(RxBuf, 0, sizeof(RxBuf));
}

void CartRetailIR::DoSavestate(Savestate* file)
{
    CartRetail::DoSavestate(file);

    file->Var8(&IRCmd);
    file->Var32(&IRPos);
    file->VarArray(TxBuf, sizeof(TxBuf));
    file->VarArray(RxBuf, sizeof(RxBuf));
    if (!file->Saving) Platform::IRClose(UserData);
}

void CartRetailIR::SPISelect()
{
    CartRetail::SPISelect();
    IRPos = 0;
}

void CartRetailIR::SPIRelease()
{
    if (IRCmd == 0x00)
        CartRetail::SPIRelease();
    else if (IRCmd == 0x02 && IRPos > 1)
    {
        const u8 len = static_cast<u8>(std::min<u32>(IRPos - 1, sizeof(TxBuf)));
        SendIR(len);
        memset(TxBuf, 0, sizeof(TxBuf));
    }
}

u8 CartRetailIR::SendIR(u8 len)
{
    if (static_cast<u8>(TxBuf[0]) == 0x5E)
        Platform::Sleep(10000);
    return Platform::IRSendPacket(TxBuf, len, UserData);
}

u8 CartRetailIR::ReadIR()
{
    memset(RxBuf, 0, sizeof(RxBuf));
    char temporary[0xB8];
    u8 pointer = 0;
    int length = Platform::IRReceivePacket(temporary, sizeof(temporary), UserData);
    if (length <= 0) return 0;
    u64 lastRxTime = Platform::GetUSCount();
    while (true)
    {
        const int copied = std::min<int>(length, sizeof(RxBuf) - pointer);
        memcpy(RxBuf + pointer, temporary, copied);
        pointer += static_cast<u8>(copied);
        if (pointer >= sizeof(RxBuf)) break;
        do
        {
            if (Platform::GetUSCount() - lastRxTime > 3500) return pointer;
            length = Platform::IRReceivePacket(temporary, sizeof(temporary), UserData);
        } while (length <= 0);
        lastRxTime = Platform::GetUSCount();
    }
    return pointer;
}

u8 CartRetailIR::SPITransmitReceive(u8 val)
{
    if (IRPos == 0)
    {
        IRCmd = val;
        IRPos++;
        return 0;
    }

    u8 ret = 0;
    switch (IRCmd)
    {
    case 0x00: // pass-through
        ret = CartRetail::SPITransmitReceive(val);
        break;

    case 0x01:
        if (IRPos == 1) ret = ReadIR();
        else if (IRPos - 2 < sizeof(RxBuf)) ret = static_cast<u8>(RxBuf[IRPos - 2]);
        break;

    case 0x02:
        if (IRPos - 1 < sizeof(TxBuf)) TxBuf[IRPos - 1] = static_cast<char>(val);
        break;

    case 0x08: // ID
        ret = 0xAA;
        break;
    }

    IRPos++;
    return ret;
}


}

}
