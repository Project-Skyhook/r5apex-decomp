// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

// @decomp-sym g_EntityList_14241f1a8 = 0x14241f1a8
extern "C" EntHandleEntry g_EntityList_14241f1a8[];

struct EHandle
{
    u32 index;
    void* Get() const
    {
        if (index == 0xFFFFFFFFu)
            return nullptr;
        EntHandleEntry* entry = &g_EntityList_14241f1a8[index & 0xFFFFu];
        if (entry->serial != (index >> 16))
            return nullptr;
        return entry->ent;
    }
};

extern "C" void Entity_ComputeOffset_140b45dd0(
    void* self, s32 mode, float delay, void* outPos, void* outAng, void* extra);

struct ParentedEntity
{
    u8         pad00[0x310];
    EHandle hParent;  // 0x310
    u8         pad314[0xBA0];
    s32        state; // 0xEB4
    u8         padEB8[0x128];
    s32        mode;  // 0xFE0
    float      delay; // 0xFE4
};

}

// @decomp va=0x140b46170 symbol=Entity_ForwardOffset_140B46170 status=cleaned name=sub_140b46170 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_ForwardOffset_140B46170(
    ParentedEntity* self, void* outPos, void* outAng)
{
    float delay = 0.0f;
    if (self->state == 1 && self->hParent.Get())
        delay = self->delay;
    Entity_ComputeOffset_140b45dd0(self, self->mode, delay, outPos, outAng, nullptr);
}
