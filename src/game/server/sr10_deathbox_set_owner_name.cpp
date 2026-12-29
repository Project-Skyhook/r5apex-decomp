#include "tier0/platform.h"
#include <intrin.h>

extern "C" void sub_1401F9C10(char* dst, const char* src, u64 size);
extern "C" u8 g_Global_14D4EC368[];

// @decomp va=0x140dfb870 symbol=CDeathBoxProp_SetCustomOwnerName_140DFB870 status=cleaned name=CDeathBoxProp::SetCustomOwnerName subsys=server_and_world
extern "C" DECOMP_NOINLINE void CDeathBoxProp_SetCustomOwnerName_140DFB870(u8* self, const char* name)
{
    s16 netIndex = *reinterpret_cast<s16*>(self + 0x58);
    char* customOwnerName = reinterpret_cast<char*>(self + 0x1330);
    if (netIndex != -1)
    {
        u8* globals = *reinterpret_cast<u8**>(g_Global_14D4EC368);
        volatile short* flags = reinterpret_cast<volatile short*>(*reinterpret_cast<u8**>(globals + 0x78) + 2LL * netIndex + 0x40);
        _InterlockedOr16(flags, 0x200);
    }
    sub_1401F9C10(customOwnerName, name, 64);
}
