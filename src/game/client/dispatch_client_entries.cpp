#include "tier0/pointer_bits.h"
#include <cassert>
// @decomp-flags /Os
#include "tier0/platform.h"

extern "C" u8 g_Below_14D44BB88;
extern "C" u8 g_Above_14D415278;

namespace
{
    struct Entry;
    using Dispatch = void (*)(void*, Entry*, u8*);
    struct Obj { Dispatch* vt; };
    struct List { byte pad[0x228]; Obj** objects; };
    struct Owner { byte pad[0x98]; List* list; };
    struct Entry { Owner* owner; byte pad[8]; u16 index; s16 side; };
}

// @decomp va=0x14075fa50 symbol=DispatchClientEntries_14075FA50 status=cleaned name=DispatchClientEntries subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchClientEntries_14075FA50(void*, Entry** entries, size_t count)
{
    // This dispatch loop takes a nonempty batch of live entries.
    assert(entries && count > 0);
    do
    {
        auto* entry = *entries;
        auto index = *PointerOps::ThroughSimd(&entry->index);
        auto* owner = entry->owner;
        auto* table = PointerOps::ThroughSimd(owner->list);
        auto** objects = table->objects;
        auto* object = objects[index];
        auto* vt = object->vt;
        u8* target = entry->side < 0 ? PointerOps::ThroughSimd(&g_Below_14D44BB88) : &g_Above_14D415278;
        vt[51](object, entry, target);
        ++entries;
    } while (--count);
}
