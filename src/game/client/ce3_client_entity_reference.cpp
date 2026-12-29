#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: AssignClientEntityReference.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    byte reserved0[0x7a0];
    byte flagsLow, flagsHigh;
    byte reserved1[0x8e4 - 0x7a2];
    int references;
};

extern "C" bool CanRelease_140B18CA0(Entity*);
}

// @decomp va=0x140709540 symbol=AssignClientEntityReference status=cleaned name=AssignClientEntityReference subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* AssignClientEntityReference(Entity** slot, Entity* replacement)
{
    Entity* current = *slot;
    if (replacement != current)
    {
        if (replacement)
        {
            ++replacement->references;
            current = *slot;
        }

        if (current && --current->references == 0 && (current->flagsHigh & 1) && CanRelease_140B18CA0(current))
            current->flagsLow |= 0x20;
        *slot = replacement;
    }
    return replacement;
}

