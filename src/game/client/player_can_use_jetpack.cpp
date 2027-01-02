// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{

struct GlobalVars { u8 pad[16]; float curtime; };
}

extern "C" GlobalVars*    g_pGlobals_14171f448;
extern "C" u32            g_Off_142385970;
extern "C" u32            g_Off_142385748;
extern "C" u32            g_Off_142385700;
extern "C" u32            g_Off_142386160;
extern "C" u32            g_Off_142386310;
extern "C" u32            g_Off_142386ee8;
extern "C" u32            g_Off_1423864d0;
extern "C" bool  Target_IsValid_140869D50(void* player);

// @decomp va=0x1408637e0 symbol=CanUseJetpack_1408637E0 status=cleaned name=CanUseJetpack subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanUseJetpack_1408637E0(u8* self, const Vector* vec)
{
    union { u8* data; u64 addressBits; };
    data = *reinterpret_cast<u8**>(self + 0x2240);
    if (data[g_Off_142385970] && !self[0x730] && (!self[0x2800] || !self[0x27b8]))
    {
        if ((!(*reinterpret_cast<float*>(data + g_Off_142385748) >= vec->z) || !data[g_Off_142385700]) &&
            self[0x452] == 2 && !Target_IsValid_140869D50(self) &&
            !self[0x2a7c] && !self[0x2a73] && !self[0x2a70])
        {
            if ((self[0x2a68] && self[0x2a6a] && data[g_Off_142386160]) ||
                *reinterpret_cast<s32*>(data + g_Off_142386310) <= 1 ||
                !(g_pGlobals_14171f448->curtime - *reinterpret_cast<float*>(self + 0x30bc) <=
                    *reinterpret_cast<float*>(data + g_Off_142386ee8)))
            {
                if (*reinterpret_cast<float*>(self + 0x2a74) > 0.0f ||
                    *reinterpret_cast<float*>(data + g_Off_1423864d0) <= 0.0f)
                    return true;
            }
        }
    }
    return false;
}
