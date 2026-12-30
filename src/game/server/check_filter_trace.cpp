#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x510 / sizeof(void*)];
        bool (*Trace)(Entity*, Entity*, u32, s32);
        void* gap[(0x9a0 - 0x518) / sizeof(void*)];
        bool (*CanTrace)(Entity*);
    }* methods;
};

struct Filter
{
    void* methods;
    Entity* entity;
};
}

// @decomp va=0x140ca1520 size=88 symbol=CheckFilterTrace_140CA1520 status=cleaned name=CheckFilterTrace subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckFilterTrace_140CA1520(Filter* self, Entity* targetInput)
{
    u64 targetBits;
    _addcarry_u64(0, reinterpret_cast<u64>(targetInput), 0, &targetBits);
    Entity* target = reinterpret_cast<Entity*>(targetBits);
    Entity* entity = self->entity;
    if (entity->methods->CanTrace(entity))
    {
        entity = self->entity;
        if (entity->methods->Trace(entity, target, 0x84081u, 0))
            return true;
    }
    return false;
}
