// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct EntityInfo
{
    u8* entity;
    s32 serial;
    byte pad[0x20 - 12];
};
extern "C" EntityInfo g_Entities_141F33F58[];
}

// @decomp va=0x1408afad0 size=59 status=cleaned name=ResolvePackedHandle subsys=client_entities symbol=ResolvePackedHandle_1408AFAD0
extern "C" DECOMP_NOINLINE u8* ResolvePackedHandle_1408AFAD0(u32 packed)
{
    if (packed == 0xFFFFFFu)
        return nullptr;
    u32 idx = packed & 0x3FFFu;
    u32 serial = (packed << 2) & 0xFFFF0000u;
    u32 hInput = serial | idx;
    unsigned hBits = IndexOps::ThroughSimd(hInput);
    u32 h = static_cast<u32>(IndexOps::ThroughCarry(hBits));
    EntityInfo* info = &PointerOps::ThroughCarry(g_Entities_141F33F58)[static_cast<u16>(IndexOps::ThroughSimd(h))];
    if (info->serial == static_cast<s32>(IndexOps::ThroughSimd(h) >> 16))
        return PointerOps::ThroughSimd(info)->entity;
    return nullptr;
}
