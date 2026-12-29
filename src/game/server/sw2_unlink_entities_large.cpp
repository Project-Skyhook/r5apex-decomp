// Server unlink entities.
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
extern "C" bool Remove_140D0B180(unsigned*, Entity*);
}

// @decomp va=0x140d0a340 symbol=UnlinkEntities_140D0A340 status=cleaned name=UnlinkEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkEntities_140D0A340(Entity* self, Entity* other)
{
    if (IsLinked_140B61670(self, other))
    {
        auto* outgoing = &self->outgoing;
        self->Changed();
        Remove_140D0B180(outgoing, other);
        auto* incoming = &other->incoming;
        other->Changed();
        Remove_140D0B180(incoming, self);
    }
    else
    {
        Report_1408DDB70("Entity %d is trying to unlink from entity %d, but no link exists.\n", self->Id(), other->Id());
    }
}
