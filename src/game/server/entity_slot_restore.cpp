// @decomp-ltcg
#include "tier0/platform.h"

namespace RestoreEntitySlots
{
struct Entity { byte pad[0x320]; s64 slot; };
struct Remap { Entity* oldEntity; void* context; Entity* newEntity; void* reserved; };
struct RemapTable { byte pad[0x1000]; Remap map[1 << 18]; };
struct Restorer { void** methods; };
extern "C" Entity* entities_14D4EBF50[128];
extern "C" byte entityStates_14D4EB700[128];
extern "C" int entityCount_14D4EBF1C;
extern "C" RemapTable remaps_16723FB30;

static FORCEINLINE Entity* ResolveEntity(Entity* original)
{
    constexpr unsigned mask = (1u << 18) - 1;
    unsigned slot = reinterpret_cast<uintptr_t>(original) & mask;
    while (remaps_16723FB30.map[slot].oldEntity != original)
    {
        if (!remaps_16723FB30.map[slot].oldEntity)
            return nullptr;
        slot = (slot + 1) & mask;
    }
    return remaps_16723FB30.map[slot].newEntity;
}
}
using namespace RestoreEntitySlots;

// @decomp va=0x140cbf190 size=1012 symbol=RestoreEntitySlots_140CBF190 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreEntitySlots_140CBF190(Restorer* restorer)
{
    reinterpret_cast<void (*)(Restorer*, Entity**, int, int)>(restorer->methods[0x90 / 8])(restorer, entities_14D4EBF50, sizeof(entities_14D4EBF50), 0);
    reinterpret_cast<void (*)(Restorer*, byte*, int)>(restorer->methods[0x150 / 8])(restorer, entityStates_14D4EB700, sizeof(entityStates_14D4EB700));
    reinterpret_cast<void (*)(Restorer*, int*, int, int)>(restorer->methods[0x78 / 8])(restorer, &entityCount_14D4EBF1C, 1, 0);
    for (int index = 0; index < 128; ++index)
    {
        if (Entity* original = entities_14D4EBF50[index])
        {
            Entity* restored = ResolveEntity(original);
            restored->slot = index;
            entities_14D4EBF50[index] = restored;
        }
    }
}
