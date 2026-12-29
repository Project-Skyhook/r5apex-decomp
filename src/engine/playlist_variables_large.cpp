// Source Engine: Playlist KeyValues queries for base mode, visibility, max_players, and max_teams.

#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>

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
extern "C" KeyValues* g_currentMode_1666EDE98;
extern "C" bool g_hasMode_14B3800B0;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

static FORCEINLINE const char* FindVariable(KeyValues* playlist, KeyValues* mode, const char* name)
{
    KeyValues* vars = FindKey_1404744E0(playlist, "vars", false);
    KeyValues* value = vars;
    if (value)
        value = FindKey_1404744E0(value, name, false);
    if (!value)
    {
        if (mode)
        {
            vars = FindKey_1404744E0(mode, "vars", false);
            if (!vars)
                return nullptr;
            value = FindKey_1404744E0(vars, name, false);
        }
        if (!value)
            return nullptr;
    }
    return GetString_140474AE0(value, nullptr, "");
}

static FORCEINLINE const char* PlaylistVariable(const char* playlistName, const char* name)
{
    auto* playlist = FindKey_1404744E0(g_playlists_166EEDFB8, playlistName, false);
    if (!playlist)
        return nullptr;
    return FindVariable(playlist, g_currentMode_1666EDE98, name);
}

// @decomp va=0x140278f60 symbol=BaseMode_140278F60 status=cleaned name=BaseMode_140278F60 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* BaseMode_140278F60()
{
    if (!g_hasMode_14B3800B0)
        return "";
    auto* mode = g_currentMode_1666EDE98;
    const char* inherit = GetString_140474AE0(mode, "inherit", "defaults");
    while (_stricmp(inherit, "defaults"))
    {
        mode = FindKey_1404744E0(g_modes_16705B8A0, inherit, false);
        inherit = GetString_140474AE0(mode, "inherit", "defaults");
    }
    if (mode)
    {
        auto& system = g_keyValues_141F105C0;
        int symbol = (mode->nameHigh << 8) | mode->nameLow;
        return system.methods->getName(&system, symbol);
    }
    return "";
}


// @decomp va=0x140279960 symbol=IsPlaylistVisible_140279960 status=cleaned name=IsPlaylistVisible_140279960 subsys=engine_core
extern "C" DECOMP_NOINLINE bool IsPlaylistVisible_140279960(const char* playlistName)
{
    const char* text = PlaylistVariable(playlistName, "visible");
    return text && atoi(text) >= 1;
}


// @decomp va=0x140279b60 symbol=MaxPlayers_140279B60 status=cleaned name=MaxPlayers_140279B60 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 MaxPlayers_140279B60(const char* playlistName)
{
    const char* text = PlaylistVariable(playlistName, "max_players");
    return text ? atoi(text) : 2;
}


// @decomp va=0x140279c20 symbol=MaxTeams_140279C20 status=cleaned name=MaxTeams_140279C20 subsys=engine_core
extern "C" DECOMP_NOINLINE s64 MaxTeams_140279C20(const char* playlistName)
{
    const char* text = PlaylistVariable(playlistName, "max_teams");
    return text ? s64(atoi(text)) : 2;
}
