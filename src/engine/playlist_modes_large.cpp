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
        while (p && p->type) p = p->next;
        return p;
    }
    static FORCEINLINE KeyValues* after(KeyValues* key)
    {
        KeyValues* p = key ? key->next : nullptr;
        while (p && p->type) p = p->next;
        return p;
    }
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* reserved[4];
        const char* (*getName)(KeyValuesSystem*, int);
    }* methods;
};
}
extern "C" KeyValuesSystem g_keyValues_141F105C0;
extern "C" KeyValues* g_playlists_166EEDFB8;
extern "C" KeyValues* g_modes_16705B8A0;
extern "C" KeyValues* g_current_16705B9F0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* KeyName_140473320(KeyValues*);
extern "C" KeyValues* ResolveMode_140278190(KeyValues*, KeyValues*, void*, bool);

// @decomp va=0x140279430 symbol=PlaylistModeAt_140279430 status=cleaned name=PlaylistModeAt_140279430 subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* PlaylistModeAt_140279430(KeyValues* playlist, u8 index)
{
    auto* modes = FindKey_1404744E0(playlist, "gamemodesWithAncestor", false);
    if (!modes)
        modes = FindKey_1404744E0(playlist, "gamemodes", false);
    u8 i = 0;
    for (auto* p = KeyValues::first(modes); p; p = KeyValues::after(p))
    {
        if (i == index)
            return p;
        ++i;
    }
    return nullptr;
}


// @decomp va=0x1402794d0 symbol=PlaylistModeByName_1402794D0 status=cleaned name=PlaylistModeByName_1402794D0 subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* PlaylistModeByName_1402794D0(const char* name, u8 index, void* context)
{
    if (!name || !*name)
        return nullptr;
    auto* playlist = FindKey_1404744E0(g_playlists_166EEDFB8, name, false);
    if (!playlist)
        return nullptr;
    auto* entry = PlaylistModeAt_140279430(playlist, index);
    if (!entry)
        return nullptr;
    const char* modeName = KeyName_140473320(entry);
    if (strlen(modeName) < 1)
        return nullptr;
    auto* mode = FindKey_1404744E0(g_modes_16705B8A0, modeName, false);
    if (mode)
        return ResolveMode_140278190(playlist, mode, context, false);
    return nullptr;
}


// @decomp va=0x1402795a0 symbol=CurrentPlaylistMode_1402795A0 status=cleaned name=CurrentPlaylistMode_1402795A0 subsys=engine_core
extern "C" DECOMP_NOINLINE KeyValues* CurrentPlaylistMode_1402795A0(u8 index, void* context, bool useDefault)
{
    if (!g_current_16705B9F0)
        return nullptr;
    auto* entry = PlaylistModeAt_140279430(g_current_16705B9F0, index);
    if (!entry)
        return nullptr;
    auto& system = g_keyValues_141F105C0;
    int symbol = (entry->nameHigh << 8) | entry->nameLow;
    const char* modeName = system.methods->getName(&system, symbol);
    if (strlen(modeName) < 1)
        return nullptr;
    auto* mode = FindKey_1404744E0(g_modes_16705B8A0, modeName, false);
    if (mode)
        return ResolveMode_140278190(g_current_16705B9F0, mode, context, useDefault);
    return nullptr;
}
