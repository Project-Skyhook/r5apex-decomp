#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"

struct StaticPropVisNode
{
    u64 pad00;
    void* value; // +0x08
};

struct StaticPropVisExtra
{
    u64 pad00;
    void* value; // +0x08
    u64 pad10;
};
static_assert(sizeof(StaticPropVisExtra) == 0x18, "StaticPropVisExtra");

extern s16 g_PropVisMaxSlot_16705B930;
extern u64* g_PropVisBase_1666EDE88;
extern s32 g_PropVisStride_1666ED2DC;
extern s32 g_PropVisCount_141744EBC;
extern StaticPropVisNode* g_PropNodes_141744E98;
extern StaticPropVisExtra* g_PropExtra_16705B990;
extern s16* g_PropExtraMap_1666ED408;

// @decomp va=0x1402909f0 symbol=CStaticPropMgr_vfunc1 status=cleaned name=CStaticPropMgr::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStaticPropMgr_vfunc1(void* self, s32 slot, void* val)
{
    // Valid slots are nonnegative. Slots above the maximum use the default bitset.
    (void)self;
    const s32 maxSlot = g_PropVisMaxSlot_16705B930;
    const u64* bits = slot > maxSlot ? g_PropVisBase_1666EDE88
        : g_PropVisBase_1666EDE88 + static_cast<u32>(slot) * g_PropVisStride_1666ED2DC;
    const u32 words = (static_cast<u32>(g_PropVisCount_141744EBC) + 63) >> 6;
    u32 idx = 0xffffffffu;
    u64 cur = 0;
    for (;;)
    {
        while (!cur)
        {
            if (++idx == words)
            {
                if (g_PropExtra_16705B990 && slot <= maxSlot)
                {
                    s32 e = g_PropExtraMap_1666ED408[slot];
                    if (e != -1)
                        g_PropExtra_16705B990[e].value = val;
                }
                return;
            }
            cur = bits[idx];
        }
        // The word is nonzero, so the trailing-zero count is in [0, 63].
        const u32 bit = static_cast<u32>(__popcnt64((cur - 1) & ~cur));
        cur &= ~WideOps::ThroughCarry(1ull << bit);
        PointerOps::ThroughSimd(g_PropNodes_141744E98 + ((idx << 6) + bit))->value = val;
    }
}
