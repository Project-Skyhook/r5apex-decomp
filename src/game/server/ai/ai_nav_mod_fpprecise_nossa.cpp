// Server AI: checks whether a navigation hint node is unavailable.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct Hint
{
    byte pad[0xb68];
    unsigned user;
    float delay;
    byte tail[0xb8c - 0xb70];
    bool disabled;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
extern "C" EntityEntry g_entities_14241F1A8[];
extern "C" Globals* g_globals_14D4EC368;

FORCEINLINE void* ResolveHintUser(unsigned user)
{
    if (user != ~0u)
    {
        unsigned index = static_cast<unsigned short>(user);
        const EntityEntry* entries = g_entities_14241F1A8;
        const unsigned serial = user >> 16;
        if (entries[index].serial == serial)
            return entries[index].entity;
    }
    return nullptr;
}
}

// @decomp va=0x140efd860 symbol=IsHintUnavailable_140EFD860 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsHintUnavailable_140EFD860(const Hint* hint)
{
    if (hint->disabled)
        return true;
    if (hint->delay > g_globals_14D4EC368->time)
        return true;
    return ResolveHintUser(hint->user) != nullptr;
}
