// Source Engine: Active playlist mode selection and gamemode map count queries from KeyValues.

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
    static FORCEINLINE KeyValues* firstValue(KeyValues* key)
    {
        KeyValues* p = key ? key->child : nullptr;
        while (p && !p->type) p = p->next;
        return p;
    }
    static FORCEINLINE KeyValues* afterValue(KeyValues* key)
    {
        KeyValues* p = key ? key->next : nullptr;
        while (p && !p->type) p = p->next;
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
extern "C" KeyValues* PlaylistModeAt_140279430(KeyValues*, u8);
extern "C" bool SelectPlaylist_1402790C0(const char*);
extern "C" void SelectMode_140278C50(const char*);
extern "C" char g_name_14B383100[];
extern "C" void* g_active_141732048;
struct ModeListener
{
    struct Methods
    {
        void* pad[14];
        void (*setMode)(ModeListener*, const char*);
    }* methods;
};
extern "C" ModeListener* g_listener_14231FAF8;

static FORCEINLINE const char* ModeName(KeyValues* key)
{
    if (key)
    {
        auto& system = g_keyValues_141F105C0;
        int symbol = (key->nameHigh << 8) | key->nameLow;
        return system.methods->getName(&system, symbol);
    }
    return "";
}

// @decomp va=0x1402792b0 symbol=SelectPlaylistMode_1402792B0 status=cleaned name=SelectPlaylistMode_1402792B0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool SelectPlaylistMode_1402792B0()
{
    if (!g_name_14B383100[0] || strlen(g_name_14B383100) < 1 || !SelectPlaylist_1402790C0(g_name_14B383100))
        return false;
    auto* entry = PlaylistModeAt_140279430(g_current_16705B9F0, 0);
    g_listener_14231FAF8->methods->setMode(g_listener_14231FAF8, ModeName(entry));
    if (!g_active_141732048)
        SelectMode_140278C50(ModeName(entry));
    return true;
}

// @decomp va=0x140279800 symbol=PlaylistMapCount_140279800 status=cleaned name=PlaylistMapCount_140279800 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 PlaylistMapCount_140279800(KeyValues* playlist)
{
    auto* modes = FindKey_1404744E0(playlist, "gamemodesWithAncestor", false);
    if (!modes)
        modes = FindKey_1404744E0(playlist, "gamemodes", false);
    if (!modes)
        return 0;
    u8 count = 0;
    for (auto* mode = KeyValues::first(modes); mode; mode = KeyValues::after(mode))
    {
        auto* maps = FindKey_1404744E0(mode, "maps", false);
        if (!maps)
        {
            maps = FindKey_1404744E0(FindKey_1404744E0(g_modes_16705B8A0, ModeName(mode), false), "maps", false);
        }
        if (!maps) continue;
        for (auto* item = KeyValues::firstValue(maps); item; item = KeyValues::afterValue(item))
            ++count;
    }
    return count;
}
