#include "tier0/platform.h"

namespace
{
#pragma pack(push, 1)
struct EngineSlot
{
    u8  pad00[0x171];
    u8 flags[2];   // +0x171
    u8  pad173;
    s32 index;   // +0x174
    u8  pad178[0x34a28 - 0x178];
};
#pragma pack(pop)

struct SlotMethods
{
    u8 pad00[0x28];
    s32 (__fastcall *GetActiveSlot)(void* self);
};

struct SlotManager { SlotMethods* vtbl; };
extern "C" SlotManager g_EngineSlotMgr_14180A080; // 0x14180a080

static inline s64 ResolveSlotIdx(s32 slotIdx)
{
    if (slotIdx == -1)
        return g_EngineSlotMgr_14180A080.vtbl->GetActiveSlot(&g_EngineSlotMgr_14180A080);
    return slotIdx;
}
}

// @decomp va=0x140202630 symbol=CEngineClient_vfunc_41 status=cleaned name=CEngineClient::vfunc_41 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_41(void*, s32 slotIdx)
{
    auto slots = reinterpret_cast<EngineSlot*>(&g_EngineSlotMgr_14180A080);
    EngineSlot* s = &slots[ResolveSlotIdx(slotIdx)];
    s->flags[0] = 0;
    s->flags[1] = 0;
    s->index = -1;
}
