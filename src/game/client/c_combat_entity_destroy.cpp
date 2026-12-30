#include "game/shared/combat_entity_list.h"

namespace ClientCombat
{
struct Entity
{
    void** methods;
    u64 pad;
    void** interfaces[4];
    byte gap[0x2508 - 0x30];
    CUtlMemory<byte> storage;
    byte gap2[0x2568 - 0x2520];
    void* owner;
};
extern "C" void* g_Methods_1414ABAF8[];
extern "C" void* g_Secondary_1414B0DF0[];
extern "C" void* g_Tertiary_1414A9900[];
extern "C" void* g_Listener_1414AFF30[];
extern "C" void* g_Callback_1414B1938[];
extern "C" CUtlVector<Entity*> g_Entities_14233FEF8;
extern "C" void DestroyBase_1405EB920(Entity*);

// @decomp va=0x1409e3e40 size=337 symbol=DestroyCombatEntity_1409E3E40 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DestroyCombatEntity_1409E3E40(Entity* self)
{
    self->methods = g_Methods_1414ABAF8;
    self->interfaces[0] = g_Secondary_1414B0DF0;
    self->interfaces[1] = g_Tertiary_1414A9900;
    self->interfaces[2] = g_Listener_1414AFF30;
    self->interfaces[3] = g_Callback_1414B1938;

    auto& list = g_Entities_14233FEF8;
    for (int i = 0; i < list.Count(); ++i)
    {
        if (list[i] == self)
        {
            CombatEntityList::FastRemove(list, i);
            break;
        }
    }
    self->owner = nullptr;
    self->storage.Purge();
    self->storage.Purge();
    DestroyBase_1405EB920(self);
}
}
