#include "tier0/platform.h"

namespace
{
struct WeaponState
{
    byte pad[0x44];
    unsigned target;
};
struct Actor
{
    struct Methods
    {
        void* reserved[0xa58 / sizeof(void*)];
        WeaponState* (*GetWeaponState)(Actor*);
    }* methods;
    byte pad[0x5b40 - 8];
    int slot;
};
struct ActorRecord
{
    byte pad[0x1a4e];
    bool allowActivity;
    byte tail[0x1e10 - 0x1a4f];
};
struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct Path
{
    byte pad[0x5c];
    int activity;
    int sequence;
    int forcedSequence;
    byte tail[8];
    bool hasTarget;
};
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[0x40 - 0x10];
    Path* path;
};
extern "C" ActorRecord* g_actorRecords_165E4B850;
extern "C" EntityEntry g_entities_14241F1A8[];
extern "C" void SetPathActivity_140C967F0(Path*, int);
}

// @decomp va=0x140f0f660 symbol=UpdatePathActivity_140F0F660 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int UpdatePathActivity_140F0F660(Navigator* navigator, int requested)
{
    s32 activity = requested;
    if (activity == 11)
    {
        if (g_actorRecords_165E4B850[navigator->actor->slot].allowActivity)
            goto apply;
        activity = 20;
    }
    else if (activity == 37)
    {
        Actor* actor = navigator->actor;
        unsigned target = actor->methods->GetWeaponState(actor)->target;
        if (target == ~0u)
            activity = 36;
        else
        {
            const EntityEntry& entry = g_entities_14241F1A8[static_cast<unsigned short>(target)];
            if (entry.serial != target >> 16 || !entry.entity)
                activity = 36;
        }
    }

apply:
    Path* path = navigator->path;
    if (path->forcedSequence != -1)
    {
        path->hasTarget = false;
        path->activity = 43;
        return 43;
    }

    path->sequence = -1;
    if (path->activity != activity)
    {
        SetPathActivity_140C967F0(path, activity);
        path->activity = activity;
    }
    return activity;
}
