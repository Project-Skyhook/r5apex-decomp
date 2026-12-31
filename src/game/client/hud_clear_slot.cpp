#include "tier0/wide_bits.h"

namespace
{
struct HudSlotManager
{
    u8 pad_00[0x1C0];
    u8* m_pManager;
};

extern "C" void sub_1407d7e40(void* obj, s32 bits);
extern "C" void ResetLayer_1407C0BE0(void* mgr, s32 slot);

}

// @decomp va=0x14091e100 symbol=HUD_ClearSlot_14091E100 status=cleaned name=sub_14091E100 subsys=client_entities
extern "C" DECOMP_NOINLINE void HUD_ClearSlot_14091E100(HudSlotManager* __restrict self, s32 slot)
{
    s64 idx = slot;
    u8* entry = reinterpret_cast<u8*>(self) + (idx + 0x1C) * 12;
    if (entry)
    {
        *reinterpret_cast<u64*>(entry) = ~0ull;
        entry[8] = 0;
        u8* mgr = self->m_pManager;
        s64 stride = idx * 3;
        _ReadWriteBarrier();
        s64 subIdx = *reinterpret_cast<s32*>(mgr + stride * 8 + 0x1318);
        u8* sub = *reinterpret_cast<u8**>(mgr + stride * 8 + 0x1310);
        if (*reinterpret_cast<s32*>(sub + WideOps::ThroughSimd(subIdx) * 4 + 0x1508) != 9)
        {
            *reinterpret_cast<s32*>(sub + subIdx * 4 + 0x1508) = 9;
            sub_1407d7e40(*reinterpret_cast<void**>(mgr + static_cast<s64>(slot) * 24 + 0x1310), 0x10);
            mgr = self->m_pManager;
        }
        if (mgr[WideOps::ThroughSimd(idx) + 0x1424] != 0)
        {
            mgr[WideOps::ThroughSimd(idx) + 0x1424] = 0;
            if (mgr[0xEE8] == 0)
                sub_1407d7e40(mgr, 8);
        }
        ResetLayer_1407C0BE0(self->m_pManager, slot);
    }
    if (static_cast<u32>(slot) - 1u < 8)
    {
        u8* mgr = self->m_pManager;
        *reinterpret_cast<s32*>(mgr + idx * 4 + 0x2578) = 0;
        *reinterpret_cast<s32*>(mgr + idx * 4 + 0x2598) = 0;
    }
}
