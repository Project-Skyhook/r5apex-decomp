// Source Engine: Count the map entries in the active playlist.

#include "tier0/platform.h"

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

// @decomp va=0x1402796d0 symbol=Playlist_CountCurrentMaps status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u8 Playlist_CountCurrentMaps()
{
    auto* maps = KV_FindCurrentMaps();
    if (!maps)
        return 0;
    u8 count = 0;
    for (auto* p = KeyValues::first(maps); p; p = KeyValues::after(p))
        ++count;
    return count;
}
