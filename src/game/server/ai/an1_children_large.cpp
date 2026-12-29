// Server AI has player child.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        Entity* entity = entry.serial == (value >> 16) ? entry.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x314 - 8];
    Handle child, sibling;
};
}

// @decomp va=0x140e9ed90 symbol=HasPlayerChild_140E9ED90 status=cleaned name=HasPlayerChild subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasPlayerChild_140E9ED90(Entity* entity)
{
    for (Entity* child = entity->child.Get(); child; child = child->sibling.Get())
    {
        if (child->methods->IsPlayer(child) || HasPlayerChild_140E9ED90(child))
            return true;
    }
    return false;
}
