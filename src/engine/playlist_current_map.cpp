#include "tier0/pointer_bits.h"
// Source Engine: Playlist gamemode lookup by index, by name, and from the active playlist.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    u8 name[3];
    u8 nameLow;
    u8 reserved[0x24];
    u8 type, flags;
    u16 nameHigh;
    u32 pad;
    KeyValues* next;
    KeyValues* child;
    KeyValues* chain;

    static FORCEINLINE KeyValues* first(KeyValues* key)
    {
        KeyValues* p = key ? key->child : nullptr;
        while (p && !p->type) p = p->next;
        return p;
    }
    static FORCEINLINE KeyValues* after(KeyValues* key)
    {
        KeyValues* p = key ? key->next : nullptr;
        while (p && !p->type) p = p->next;
        return p;
    }
};
extern "C" KeyValues* KV_FindCurrentMaps();
}

// @decomp va=0x140279730 symbol=Playlist_CurrentMapAt status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* Playlist_CurrentMapAt(void*, int, u8 index)
{
    auto* maps = KV_FindCurrentMaps();
    if (!maps)
        return nullptr;
    u8 i = 0;
    auto* p = KeyValues::first(maps);
    for (; p && i != index; p = KeyValues::after(p)) ++i;
    if (p)
        return p;
    return nullptr;
}
