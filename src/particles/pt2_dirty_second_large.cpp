// Source Engine particles: UpdateSecondChannel_A and UpdateSecondChannel_B implementations.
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
    short index;
    byte reserved[0x200 - 0x5a];
    Pair values[3];

    FORCEINLINE Pair* Modify(int component)
    {
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[index], 0x200);
        return &values[component];
    }
};
extern "C" bool IsEnabled_140B5A1E0(Entity*);
extern "C" void Apply_140BC2800(float, float*, float*, float*);
extern "C" void Apply_140BC28B0(float, float*, float*, float*);
}

// @decomp va=0x140b5aa80 symbol=UpdateSecond_140B5AA80 status=cleaned name=UpdateSecondChannel_A subsys=particles
extern "C" DECOMP_NOINLINE void UpdateSecond_140B5AA80(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC2800(value, &self->Modify(0)->second, &self->Modify(1)->second, &self->Modify(2)->second);
}

// @decomp va=0x140b5abe0 symbol=UpdateSecond_140B5ABE0 status=cleaned name=UpdateSecondChannel_B subsys=particles
extern "C" DECOMP_NOINLINE void UpdateSecond_140B5ABE0(Entity* self, float value)
{
    if (IsEnabled_140B5A1E0(self))
        Apply_140BC28B0(value, &self->Modify(0)->second, &self->Modify(1)->second, &self->Modify(2)->second);
}
