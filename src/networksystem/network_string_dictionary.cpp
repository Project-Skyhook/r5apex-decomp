// @decomp-flags /std:c++20
#include "tier0/platform.h"

extern "C" u16* TreeLinks_14026BF70(u8*, u16);

// @decomp va=0x14025bc30 symbol=NetworkStringDict_IsValidIndex status=matched name=CNetworkStringDict::IsValidIndex subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetworkStringDict_IsValidIndex(u8* dict, int index)
{
    u8* tree = dict + 0x10;
    if (u16(index) < *reinterpret_cast<u16*>(tree + 0x10)) [[unlikely]]
    {
        if (u16(index) > *reinterpret_cast<u16*>(tree + 0x26))
            return false;
        return *TreeLinks_14026BF70(tree, u16(index)) != u16(index);
    }
    return false;
}
