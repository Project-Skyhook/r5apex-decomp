// Server link entities.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0xac0 - 0x5a];
    unsigned outgoing, incoming;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
    }
    FORCEINLINE int Id() const { return index != -1 ? index : 0; }
};
extern "C" bool IsLinked_140B61670(Entity*, Entity*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" unsigned AllocateLink_140D0AD70();
extern "C" void SetNext_140D0B070(unsigned, unsigned);
extern "C" void SetTarget_140D0B0F0(unsigned, Entity*);

static FORCEINLINE void Append(unsigned& first, Entity* target)
{
    unsigned handle = AllocateLink_140D0AD70();
    SetNext_140D0B070(handle, first);
    SetTarget_140D0B0F0(handle, target);
    first = handle;
}
}

// @decomp va=0x140d0a240 symbol=LinkEntities_140D0A240 status=cleaned name=LinkEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkEntities_140D0A240(Entity* self, Entity* other)
{
    if (IsLinked_140B61670(self, other))
    {
        Report_1408DDB70("Entity %d is trying to link to an entity %d, which it is already linked to.\n", self->Id(), other->Id());
        return;
    }
    self->Changed();
    Append(self->outgoing, other);
    other->Changed();
    Append(other->incoming, self);
}
