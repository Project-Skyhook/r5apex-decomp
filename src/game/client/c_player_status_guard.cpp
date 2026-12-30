#include "game/shared/entity_handle.h"

namespace
{
struct Status
{
    byte pad[0xa2e];
    bool active;
};
struct Entity
{
    byte pad[0x452];
    byte moveType;
    byte pad2[0x16e8 - 0x453];
    u32 owner;
    byte pad3[8];
    u32 observer;
    u32 target;
    byte pad4[0x1bf0 - 0x16fc];
    bool forced;
    byte pad5[0x2240 - 0x1bf1];
    byte* state;
    byte pad6[0x2680 - 0x2248];
    float progress;
    byte pad7[0x276d - 0x2684];
    bool blocked;
    byte pad8[0x2800 - 0x276e];
    bool occupied;
    byte pad9[0x3138 - 0x2801];
    u32 firstStatus, secondStatus;
};
struct HandleEntry
{
    void* object;
    u32 serial;
    byte pad[20];
};
struct Setting
{
    byte pad[0x6c];
    int value;
};

extern "C" HandleEntry g_Entities_141F33F58[];
extern "C" Setting* g_Setting_1422E9E28;
extern "C" u32 g_StateFlagA_142387020;
extern "C" u32 g_StateFlagB_142386430;
extern "C" bool IsBlocked_140869D50(Entity*);

static FORCEINLINE void* ResolveLinkedStatus(u32 h)
{
    if (!EntityHandles::IsAssigned(h))
        return nullptr;
    HandleEntry& slot = g_Entities_141F33F58[u16(h)];
    return slot.serial == h >> 16 ? slot.object : nullptr;
}

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = g_Entities_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.object : nullptr;
}
}

// @decomp va=0x14086b040 symbol=CheckPlayerStatus_14086B040 status=cleaned name=CheckPlayerStatus subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckPlayerStatus_14086B040(Entity* self)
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
    if (IsBlocked_140869D50(self))
        return true;
    if (self->occupied)
        return true;
    const auto* first = static_cast<Status*>(ResolveHandle(self->firstStatus));
    if (first && first->active)
        return true;
    const auto* second = static_cast<Status*>(ResolveLinkedStatus(self->secondStatus));
    return second && second->active;
}
