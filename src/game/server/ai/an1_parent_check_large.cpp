// Server AI check unreachable.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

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
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Entity
{
    byte pad[0x310];
    Handle parent;
};
extern "C" bool IsUnreachable_140E9A340(Entity*, Entity*);

}

// @decomp va=0x140e9a2e0 symbol=CheckUnreachable_140E9A2E0 status=cleaned name=CheckUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckUnreachable_140E9A2E0(Entity* npc, Entity* target)
{
    if (IsUnreachable_140E9A340(npc, target))
        return true;
    if (target && target->parent.Get())
        return true;
    return false;
}
