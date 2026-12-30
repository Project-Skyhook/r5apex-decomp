#include "tier1/stricmp.h"
#include <intrin.h>

namespace
{
extern "C" u32 Hash_Aligned_14046CB70(const char*);
extern "C" u32 Hash_Unaligned_14046CC50(const char*);
extern "C" const char** g_MaterialNames_141985AC8;
extern "C" const s32* g_MaterialNameLookup_141985AD0;
extern "C" u32 g_MaterialNameMask_141985AE8;
}

// @decomp va=0x1403db220 symbol=Lookup_1403DB220 status=cleaned name=FindMaterialName subsys=rendering
extern "C" DECOMP_NOINLINE u16 Lookup_1403DB220(const char* name)
{
    char normalized[1024];
    size_t length = 0;
    for (; length < sizeof(normalized) - 1; ++length)
    {
        const auto c = static_cast<u8>(name[length]);
        if (!c)
            break;
        normalized[length] = static_cast<char>(c ^ ((static_cast<u8>(c - 'A') <= 'Z' - 'A') ? 0x20 : 0));
    }
    normalized[length] = 0;

    const auto hashName = (reinterpret_cast<uintptr_t>(normalized) & 3) ? Hash_Unaligned_14046CC50 : Hash_Aligned_14046CB70;
    u32 index = hashName(normalized);
    auto* names = g_MaterialNames_141985AC8;
    for (;; ++index)
    {
        _ReadBarrier();
        index &= g_MaterialNameMask_141985AE8;
        const s32 entry = g_MaterialNameLookup_141985AD0[index];
        if (entry >= 0)
        {
            auto* result = names + entry;
            const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(result));
            const auto* candidate = reinterpret_cast<const char**>(_mm_cvtsi128_si64(address));
            if (V_stricmp_Unrolled(*candidate, normalized) == 0)
            {
                if (!result)
                    return 0xffff;
                const u16 slot = static_cast<u16>(result - g_MaterialNames_141985AC8);
                return static_cast<u16>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(slot)));
            }
        }
        else if (entry == -1)
            return 0xffff;
    }
}
