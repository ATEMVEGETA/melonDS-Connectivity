// SPDX-License-Identifier: GPL-3.0-or-later
#include "NDS.h"
#include "Args.h"
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace melonDS;
static void Check(bool ok,const char* text){if(!ok)throw std::runtime_error(text);}
static void Put32(std::vector<u8>& rom,size_t offset,u32 value){std::memcpy(rom.data()+offset,&value,4);}
static void Command(NDS& nds,u8 opcode,u32 address=0){u8 cmd[8]={opcode,u8(address>>24),u8(address>>16),u8(address>>8),u8(address)};nds.NDSCartSlot.GetCart()->ROMCommandStart(nds.NDSCartSlot,cmd);}
static u32 ReadWord(NDS& nds,u32 address){Command(nds,0xb7,address);return nds.NDSCartSlot.GetCart()->ROMCommandReceive();}
static std::unique_ptr<NDS> MakeCart(bool saveBase){
    std::vector<u8> rom(0x80000);
    std::memcpy(rom.data(),"NAND TEST",9);std::memcpy(rom.data()+12,"Y8PE",4);
    Put32(rom,0x20,0x8000);Put32(rom,0x24,0x02000000);Put32(rom,0x28,0x02000000);Put32(rom,0x2c,4);
    Put32(rom,0x30,0xa000);Put32(rom,0x34,0x03800000);Put32(rom,0x38,0x03800000);Put32(rom,0x3c,4);
    rom[0x96]=saveBase?1:0; // Save start is in 128 KiB units.
    Put32(rom,0x30000,0x11223344);Put32(rom,0x10000,0x55667788);
    auto nds=std::make_unique<NDS>();nds->Reset();
    nds->SetNDSCart(NDSCart::ParseROM(rom.data(),rom.size(),nullptr));nds->Reset();
    Check(nds->NDSCartSlot.GetCart()->Type()==NDSCart::CartType::RetailNAND,"Factory selected wrong cart type");
    nds->NDSCartSlot.SetupDirectBoot("synthetic.nds");
    return nds;
}
int main(){
    auto readonly=MakeCart(false);
    Check(ReadWord(*readonly,0x30000)==0x11223344,"Zero save base hides ROM data");
    Check(ReadWord(*readonly,0x10000)==0x55667788,"Zero save base changes ordinary ROM reads");
    auto writable=MakeCart(true);
    Check(ReadWord(*writable,0x30000)==0xffffffff,"Defined NAND area must stay hidden in ROM mode");
    Check(ReadWord(*writable,0x10000)==0x55667788,"Defined NAND base hides unrelated ROM data");
    Command(*writable,0xb2,0x20000);Command(*writable,0x85);Command(*writable,0x81,0x20000);
    for(unsigned i=0;i<0x200;++i)writable->NDSCartSlot.GetCart()->ROMCommandTransmit(0x12340000+i);
    Command(*writable,0x82);
    Check(ReadWord(*writable,0x20000)==0x12340000,"NAND commit/readback changed");
    Command(*writable,0x8b);
    Check(ReadWord(*writable,0x10000)==0x55667788,"Return to ROM mode failed");
    std::cout<<"PASS zero-base NAND ROM reads, defined save-region protection, NAND write/commit/readback and ROM-mode restoration\n";
}
