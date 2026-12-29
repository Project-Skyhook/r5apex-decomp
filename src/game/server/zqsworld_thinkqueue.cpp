// @decomp-ltcg
// @decomp-flags /fp:precise
// Update an entity and its entry in the next-think heap.
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityThinkQueue
{
struct Entity
{
    byte pad[0x58];
    short slot;
    byte gap[0xf0 - 0x5a];
    unsigned requested;
    unsigned current;
    int queueIndex;
};
struct Globals
{
    byte pad[0x3c];
    unsigned mode;
    byte gap[0x78 - 0x40];
    struct Slots { byte pad[0x40]; unsigned short flags[0x4000]; }* slots;
};
struct Setting { byte pad[0x6c]; int enabled; };
struct Entry { Entity* entity; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" Setting* queueSetting_1423A81A8;
extern "C" int queueSize_141728110;
extern "C" Entry queue_16953AED0[];
extern "C" void EnableThink_140D641B0(Entity*);
extern "C" void DisableThink_140D64230(Entity*);
extern "C" void SiftDown_140D63D30(int, Entity*, float);
extern "C" void SiftUp_140D63CC0(int, Entity*, float);
extern "C" float NextThinkTime_140D64490(Entity*);
}
using namespace EntityThinkQueue;

// @decomp va=0x140d646b0 symbol=UpdateThinkQueue_140D646B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateThinkQueue_140D646B0(Entity* entity)
{
    auto* globals = globals_14D4EC368;
    unsigned mode = *static_cast<volatile unsigned*>(&entity->requested);
    if (globals->mode - 1 <= 1 || !queueSetting_1423A81A8->enabled)
        goto forceMode;
    if (mode & ~4u)
    {
        short slot = entity->slot;
        if (slot == -1)
            goto forceMode;
        const auto flags = globals->slots->flags[slot];
        if (static_cast<byte>(flags) & 4)
            goto update;
        if (static_cast<byte>(flags) & 8)
            goto disable;
        // Keep the two slot flag tests as separate branches.
        unsigned checkedFlags;
        _addcarry_u32(0, 0, static_cast<byte>(flags), &checkedFlags);
        if (static_cast<byte>(checkedFlags & 0x50) == 0x50)
            goto disable;
        if (static_cast<byte>(flags & 0xa0) != 0x20)
            goto update;
    disable:
        mode = 0;
    }
    goto update;
forceMode:
    mode = 4;
update:
    if (mode == entity->current)
        return;
    entity->current = mode;
    if (mode & ~4u)
    {
        float time = NextThinkTime_140D64490(entity);
        int index = entity->queueIndex;
        if (index >= 0)
        {
            if (index <= 1 || !(queue_16953AED0[index / 2].time > time))
                return SiftDown_140D63D30(index, entity, time);
        }
        else
        {
            index = queueSize_141728110++;
        }
        return SiftUp_140D63CC0(index, entity, time);
    }
    int index = entity->queueIndex;
    if (index >= 0)
    {
        int last = --queueSize_141728110;
        Entry* tail = &queue_16953AED0[last];
        if (index < last)
        {
            float time = tail->time;
            Entity* moved = tail->entity;
            if (index > 1 && (queue_16953AED0[index / 2].time > time))
                SiftUp_140D63CC0(index, moved, time);
            else
                SiftDown_140D63D30(index, moved, time);
        }
        tail->entity = nullptr;
        tail->time = -1.0f;
        entity->queueIndex = -1;
    }
    if (entity->current == 0)
        return EnableThink_140D641B0(entity);
    return DisableThink_140D64230(entity);
}









