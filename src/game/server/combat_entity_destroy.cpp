#include "game/shared/combat_entity_list.h"

namespace ServerCombat
{
struct Entity
{
    void** methods;
    byte pad[0x23e6 - 8];
    bool tracked;
    byte gap[0x2408 - 0x23e7];
    CUtlMemory<byte> storage;
    byte gap2[0x2468 - 0x2420];
    void* owner;
};
extern "C" void* g_Methods_1415A2BA0[];
extern "C" CUtlVector<Entity*> g_Entities_1427D1440;
extern "C" CUtlVector<Entity*> g_Tracked_1427C9ED0;
extern "C" void DestroyBase_140CC5120(Entity*);

// @decomp va=0x140faa1a0 size=385 symbol=DestroyCombatEntity_140FAA1A0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DestroyCombatEntity_140FAA1A0(Entity* self)
{
    self->methods = g_Methods_1415A2BA0;
    {
        auto& list = g_Entities_1427D1440;
        for (int i = 0; i < list.Count(); ++i)
        {
            if (list[i] == self)
            {
                CombatEntityList::FastRemove(list, i);
                break;
            }
        }
    }
    if (self->tracked)
    {
        auto& list = g_Tracked_1427C9ED0;
        for (int i = 0; i < list.Count(); ++i)
        {
            if (list[i] == self)
            {
                CombatEntityList::FastRemove(list, i);
                break;
            }
        }
    }
    self->owner = nullptr;
    self->storage.Purge();
    self->storage.Purge();
    DestroyBase_140CC5120(self);
}
}
