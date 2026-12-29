// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x14033a950 symbol=ClientTableLookup_14033A950 status=cleaned name=ClientTableLookup subsys=network
extern "C" DECOMP_NOINLINE void* ClientTableLookup_14033A950(const u8* self, u32 row, u32 key)
{
    if (!self[0])
        return nullptr;
    if (key == 0xFFFFFFFFu)
        return nullptr;
    u32 stride = *reinterpret_cast<const u32*>(self + 0x08);
    s32 idx = static_cast<s32>(row * stride + key % stride);
    u8* entry = *reinterpret_cast<u8* const*>(self + 0x20) + static_cast<s64>(idx) * 0x24;
    return (*reinterpret_cast<const u32*>(entry) == key) ? entry : nullptr;
}
