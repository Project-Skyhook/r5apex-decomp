#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct VectorEntity
{
    struct Methods
    {
        void* slots[0x518 / 8];
        bool (*HasVectors)(VectorEntity*);
    }* methods;
    byte reserved[0xA28 - 8];
    Vector vectors[8];
};
}

// @decomp va=0x14087f830 status=cleaned symbol=GetEntityVector_14087F830 name=GetEntityVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector GetEntityVector_14087F830(VectorEntity* entity, int index)
{
    if (entity->methods->HasVectors(entity) && index >= 0 && index < 8)
    {
        _ReadBarrier();
        return entity->vectors[index];
    }
    return Vector{0.0f, 0.0f, 0.0f};
}
