#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

extern "C" s32 __fastcall ParseInt_1411ADD80(const char* str);                 // 0x1411add80

#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

extern "C" const char* g_ButtonNames_141309700[0x135]; // 0x141309700
extern "C" const char* g_AuxButtonNames_1413090F0[0xc2]; // 0x1413090f0

static __forceinline bool StrnicmpN(const char* s1, const char* s2, size_t n)
{
    while (n-- > 0)
    {
        s32 c1 = *s1++;
        s32 c2 = *s2++;
        if (c1 != c2)
        {
            s32 u1 = (static_cast<u32>(c1 - 'a') <= 25u) ? (c1 - 32) : c1;
            unsigned u2Bits;
            _addcarry_u32(0, (static_cast<u32>(c2 - 'a') <= 25u) ? (c2 - 32) : c2, 0, &u2Bits);
            s32 u2 = static_cast<s32>(u2Bits);
            if (u1 != u2)
                return false;
            c1 = u1;
        }
        if (c1 == 0)
            break;
    }
    return true;
}

// @decomp va=0x14039f2f0 symbol=CInputSystem_StringToButtonCode status=cleaned name=CInputSystem::StringToButtonCode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 CInputSystem_StringToButtonCode(void* self, const char* str)
{
    (void)self;
    if (!str || !str[0])
        return -1;

    if (StrnicmpN(str, "aux", 3))
    {
        s32 idx = ParseInt_1411ADD80(str + 3);
        if (idx < 29)
            return idx + 0x73;
        if (idx <= 32)
            return idx + 0xd6;
        return -1;
    }

    if (!Compare_140466D30(str, "command"))
        return 0x55;

    for (s32 i = 0; i < 0x135; ++i)
    {
        if (!Compare_140466D30(g_ButtonNames_141309700[i], str))
            return i;
    }

    for (u32 i = 0; i < 0xc2u; ++i)
    {
        if (!Compare_140466D30(g_AuxButtonNames_1413090F0[i], str))
            return static_cast<s32>(i) + 0x73;
    }

    return -1;
}
