// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

struct ThinkEngine { void** vtbl; };
extern "C" ThinkEngine* g_pEngine_14d4ec388;
// The engine reads the entity from RDX. Its optimized notification ignores RCX.
extern "C" void NotifyThinkList_140D36A30(bool, u8*);

// @decomp va=0x140b5d130 symbol=Ent_UpdateBit23_140B5D130 status=cleaned name=Ent_UpdateBit23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_UpdateBit23_140B5D130(u8* self)
{
    // This entity method requires a valid receiver.
    bool setBit;
    if (self && reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(self))[0x2e8 / 8])(self))
    {
        s32 idx = *reinterpret_cast<s16*>(self + 0x58) - 1;
        if (idx >= 0 && idx < reinterpret_cast<s32 (*)(void*)>(g_pEngine_14d4ec388->vtbl[0x160 / 8])(g_pEngine_14d4ec388) &&
            reinterpret_cast<bool (*)(void*, s32)>(g_pEngine_14d4ec388->vtbl[0x1f0 / 8])(
                g_pEngine_14d4ec388, *reinterpret_cast<s16*>(self + 0x58) - 1))
        {
            setBit = false;
            goto apply;
        }
    }
    if (!reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(self))[0x2e8 / 8])(self))
    {
        u8 mt = self[0x308];
        if (mt == 0 || mt == 7)
        {
            setBit = false;
            goto apply;
        }
        if (mt == 8)
        {
            float d = *reinterpret_cast<float*>(self + 0x43c);
            if (d >= 0.0f && !((d - *reinterpret_cast<float*>(self + 0x434)) <= 0.0f))
                goto enable;
            setBit = false;
            goto apply;
        }
    }
enable:
    setBit = true;
apply:
    u32 flags = *reinterpret_cast<u32*>(self + 0x230);
    if (setBit == u8((flags >> 23) & 1))
    {
        if (setBit)
            flags &= ~(1u << 23);
        else
            flags |= (1u << 23);
        *reinterpret_cast<u32*>(self + 0x230) = flags;
        NotifyThinkList_140D36A30(setBit, self);
    }
}
