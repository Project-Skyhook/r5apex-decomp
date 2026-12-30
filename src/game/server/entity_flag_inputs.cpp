// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFlagInputs
{
struct DirtyTable
{
    byte reserved[0x40];
    short flags[0x8000];
};

struct Globals
{
    byte reserved[0x78];
    DirtyTable* dirty;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity
{
    byte base[0x58];
    short index;

    FORCEINLINE void MarkDirty()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->dirty->flags[index], 0x200);
    }

    template <class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            MarkDirty();
            field = value;
        }
    }

    byte state[0xd8 - 0x5a];
    u32 flags;
    byte pad[0x5b4 - 0xdc];
    u32 pathFlags;
    byte reserved[0xb30 - 0x5b8];
    u32 stateFlags;
};
}
using namespace EntityFlagInputs;

// @decomp va=0x140cf95a0 size=77 symbol=SetNetworkFlag2_140CF95A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkFlag2_140CF95A0(Entity* self, bool enabled)
{
    if (enabled)
        self->Set(self->flags, self->flags | 4u);
    else
        self->Set(self->flags, self->flags & ~4u);
}

// @decomp va=0x140d76710 size=77 symbol=TogglePathFlag_140D76710 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TogglePathFlag_140D76710(Entity* self)
{
    if (self->pathFlags & 1u)
        self->Set(self->pathFlags, self->pathFlags & ~1u);
    else
        self->Set(self->pathFlags, self->pathFlags | 1u);
}

// @decomp va=0x140e3fde0 size=90 symbol=SetStateFlag_140E3FDE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetStateFlag_140E3FDE0(Entity* self, bool enabled)
{
    if (enabled == bool(self->stateFlags & 1u))
        return;
    if (!enabled)
        self->Set(self->stateFlags, self->stateFlags & ~1u);
    else
        self->Set(self->stateFlags, self->stateFlags | 1u);
}
