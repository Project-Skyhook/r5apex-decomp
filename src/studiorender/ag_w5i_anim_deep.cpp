// Animation entity cached attachment index update.
#include "tier0/platform.h"

namespace
{
struct AISettingsEntry
{
    u8  pad_00[0x178c];
    s32 lockAttachValid; // +0x178c
    s32 lockAttach;      // +0x1790
    u8  pad_1794[0x1ac8 - 0x1794];
};
static_assert(sizeof(AISettingsEntry) == 0x1ac8, "AISettingsEntry size");

struct AnimBaseEnt
{
    void** vtbl;
    u8     pad_08[0x08];
    void** modelVtbl;    // +0x10
    u8     pad_18[0x90];
    s16    modelIdx;     // +0xa8
    u8     pad_aa[0x10f8 - 0xaa];
    s32    attLock;      // +0x10f8
    s32    attChest;     // +0x10fc
    s32    cachedModel;  // +0x1100
    u8     pad_1104[0x1a34 - 0x1104];
    s32    aiClassIdx;   // +0x1a34
};

extern "C" AISettingsEntry* g_aiSettingsTable_16570C5C0;

static FORCEINLINE bool IsNPC(AnimBaseEnt* e)
{
    return reinterpret_cast<bool (*)(AnimBaseEnt*)>(e->vtbl[0x598 / 8])(e);
}

static FORCEINLINE bool IsPlayer(AnimBaseEnt* e)
{
    return reinterpret_cast<bool (*)(AnimBaseEnt*)>(e->vtbl[0x4b8 / 8])(e);
}
} // namespace

// @decomp va=0x1407c89f0 size=278 symbol=AnimEnt_UpdateAttachments_1407C89F0 status=cleaned name=sub_1407c89f0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimEnt_UpdateAttachments_1407C89F0(AnimBaseEnt* self)
{
    s32 modelIdx = self->modelIdx;
    if (modelIdx == self->cachedModel)
        return;
    typedef s32  (*LookupAttFn)(void*, const char*);
    typedef bool (*BoolFn)(AnimBaseEnt*);
    s32 chest = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "CHESTFOCUS");
    s32 lock = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "SMART_AMMO_LOCK");
    if (lock <= 0)
    {
        if (IsNPC(self))
        {
            AnimBaseEnt* npc = IsNPC(self) ? self : nullptr;
            s32 idx = npc->aiClassIdx;
            if (g_aiSettingsTable_16570C5C0[idx].lockAttachValid > 0)
                lock = g_aiSettingsTable_16570C5C0[idx].lockAttach;
        }
        else if (IsPlayer(self))
        {
            lock = chest;
        }
        else if (reinterpret_cast<BoolFn>(self->vtbl[0x620 / 8])(self))
        {
            lock = reinterpret_cast<LookupAttFn>(self->modelVtbl[0xd0 / 8])(&self->modelVtbl, "LIGHT");
        }
    }
    self->attLock = lock;
    self->attChest = chest;
    self->cachedModel = modelIdx;
}
