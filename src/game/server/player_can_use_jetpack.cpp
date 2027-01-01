// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{

struct GlobalVars { u8 pad[16]; float curtime; };
}

extern "C" GlobalVars*    g_pGlobals_14d4ec368;
extern "C" u32            g_Off_142385970;
extern "C" u32            g_Off_142385748;
extern "C" u32            g_Off_142385700;
extern "C" u32            g_Off_142386160;
extern "C" u32            g_Off_142386310;
extern "C" u32            g_Off_142386ee8;
extern "C" u32            g_Off_1423864d0;
extern "C" bool  Target_IsValid_140BF5480(void* player);

// @decomp va=0x140bec190 symbol=CanUseJetpack_140BEC190 status=cleaned name=CanUseJetpack subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanUseJetpack_140BEC190(u8* self, const Vector* vec)
{
    union { u8* data; u64 addressBits; };
    data = *reinterpret_cast<u8**>(self + 0x5f08);
    if (data[g_Off_142385970] && !self[0x499] && (!self[0x67b8] || !self[0x6780]))
    {
        if ((!(*reinterpret_cast<float*>(data + g_Off_142385748) >= vec->z) || !data[g_Off_142385700]) &&
            self[0x308] == 2 && !Target_IsValid_140BF5480(self) &&
            !self[0x6968] && !self[0x695f] && !self[0x695c])
        {
            if ((self[0x6955] && self[0x6957] && data[g_Off_142386160]) ||
                *reinterpret_cast<s32*>(data + g_Off_142386310) <= 1 ||
                !(g_pGlobals_14d4ec368->curtime - *reinterpret_cast<float*>(self + 0x6214) <=
                    *reinterpret_cast<float*>(data + g_Off_142386ee8)))
            {
                if (*reinterpret_cast<float*>(self + 0x6960) > 0.0f ||
                    *reinterpret_cast<float*>(data + g_Off_1423864d0) <= 0.0f)
                    return true;
            }
        }
    }
    return false;
}
