// Player state and linked entity checks.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Status
{
    byte pad[0xdc0];
    bool active;
};
struct Entity
{
    byte pad[0x308];
    byte moveType;
    byte pad2[0x16c0 - 0x309];
    u32 owner;
    byte pad3[8];
    u32 observer;
    u32 target;
    byte pad4[0x5c90 - 0x16d4];
    bool forced;
    byte pad5[0x5f08 - 0x5c91];
    byte* state;
    byte pad6[0x6338 - 0x5f10];
    u32 firstStatus, secondStatus;
    byte pad7[0x6640 - 0x6340];
    float progress;
    byte pad8[0x6699 - 0x6644];
    bool blocked;
    byte pad9[0x67b8 - 0x669a];
    bool occupied;
};
struct HandleEntry
{
    void* object;
    u32 serial;
    byte pad[36];
};
struct Setting
{
    byte pad[0x6c];
    int value;
};

extern "C" HandleEntry g_Entities_14241F1A8[];
extern "C" Setting* g_Setting_1422E9E28;
extern "C" u32 g_StateFlagA_142387020;
extern "C" u32 g_StateFlagB_142386430;
extern "C" bool IsBlocked_140BF5480(Entity*);

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == (handle >> 16) ? entry.object : nullptr;
}
}

// @decomp va=0x140bf6880 symbol=CheckPlayerStatus_140BF6880 status=cleaned name=CheckPlayerStatus subsys=particles
extern "C" DECOMP_NOINLINE bool CheckPlayerStatus_140BF6880(Entity* self)
{
    if (self->forced)
        return true;
    void* target = ResolveHandle(self->target);
    void* owner = ResolveHandle(self->owner);
    if (ResolveHandle(self->observer) && target && target != owner)
        return true;
    if (g_Setting_1422E9E28->value && self->state[g_StateFlagA_142387020] && self->state[g_StateFlagB_142386430])
    {
        if (self->progress < 1.0f)
            return true;
    }
    if (self->blocked)
        return true;
    if (self->moveType == 12)
        return true;
    if (IsBlocked_140BF5480(self))
        return true;
    if (self->occupied)
        return true;
    const auto* first = static_cast<Status*>(ResolveHandle(self->firstStatus));
    if (first && first->active)
        return true;
    const auto handle = self->secondStatus;
    const u32 copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (copy == ~0u)
        return false;
    const auto& entry = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (entry.serial != handle >> 16)
        return false;
    const auto* second = static_cast<const Status*>(entry.object);
    if (!second || !second->active)
        return false;
    return true;
}
