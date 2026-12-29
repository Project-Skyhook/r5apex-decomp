// Source Engine particles: UpdateFirstChannel_A and UpdateFirstChannel_B implementations.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DirtyList
{
    byte reserved[0x40];
    volatile short flags[65536];
};
struct Server
{
    byte reserved[0x78];
    DirtyList* dirty;
};
extern "C" Server* g_Server_14D4EC368;
struct Pair
{
    float first, second;
};
struct Entity
{
    byte pad[0x58];
    volatile short index;
    byte reserved[0x200 - 0x5a];
    Pair values[3];

    FORCEINLINE Pair* Modify(int component)
    {
        Pair* result = &values[component];
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[id], 0x200);
        return result;
    }
};
extern "C" bool IsEnabled_140B5A1E0(Entity*);
extern "C" void Apply_140BC2800(float, float*, float*, float*);
extern "C" void Apply_140BC28B0(float, float*, float*, float*);
}

// @decomp va=0x140b5a9d0 symbol=UpdateFirst_140B5A9D0 status=cleaned name=UpdateFirstChannel_A subsys=particles
extern "C" DECOMP_NOINLINE void UpdateFirst_140B5A9D0(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC2800(value, reinterpret_cast<float*>(self->Modify(0)), reinterpret_cast<float*>(self->Modify(1)), reinterpret_cast<float*>(self->Modify(2)));
}

// @decomp va=0x140b5ab30 symbol=UpdateFirst_140B5AB30 status=cleaned name=UpdateFirstChannel_B subsys=particles
extern "C" DECOMP_NOINLINE void UpdateFirst_140B5AB30(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC28B0(value, reinterpret_cast<float*>(self->Modify(0)), reinterpret_cast<float*>(self->Modify(1)), reinterpret_cast<float*>(self->Modify(2)));
}

