#include "tier0/platform.h"

extern "C" s32 Sub_14104CD40(void* vm); // 0x14104cd40
extern "C" s32 Sub_1410622C0(void* vm); // 0x1410622c0
extern "C" s32 Sub_141064570(void* vm); // 0x141064570

// @decomp va=0x140b1faf0 symbol=Method_Forward_140B1FAF0 status=cleaned name=sub_140b1faf0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Method_Forward_140B1FAF0(void* vm)
{
    return Sub_141064570(vm);
}

// @decomp va=0x140b1fcc0 symbol=Method_Forward_140B1FCC0 status=cleaned name=sub_140b1fcc0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Method_Forward_140B1FCC0(void* vm)
{
    return Sub_1410622C0(vm);
}

// @decomp va=0x14104ce40 symbol=Method_Forward_14104CE40 status=cleaned name=sub_14104ce40 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 Method_Forward_14104CE40(void* vm)
{
    return Sub_14104CD40(vm);
}
