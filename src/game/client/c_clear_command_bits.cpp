// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Command
{
    int source;
    int argc;
    byte pad[0x408];
    const char* argv[64];
};
extern "C" u32 g_Bitset_14232FB7C[512];
extern "C" u64 g_Reset_14D4D9718;
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1409112e0 symbol=ClearCommandBits_1409112E0 status=cleaned name=ClearCommandBits subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearCommandBits_1409112E0(const Command* args)
{
    if (args->argc <= 1)
    {
        memset(g_Bitset_14232FB7C, 0, sizeof(g_Bitset_14232FB7C));
        g_Reset_14D4D9718 = 0;
        return;
    }

    for (s32 i = 1; i < args->argc; ++i)
    {
        const char* s = (i >= 0 && i < args->argc) ? args->argv[i] : "";
        s32 idx = ParseInt_1411ADD80(s);
        if (idx < 0x4000)
        {
            u32 maskInput = 1;
            unsigned maskBits;
            _addcarry_u32(0, maskInput, 0, &maskBits);
            u32 mask = _mm_cvtsi128_si32(_mm_cvtsi32_si128(maskBits));
            mask <<= (idx & 31);
            g_Bitset_14232FB7C[idx >> 5] &= ~mask;
        }
    }
}
