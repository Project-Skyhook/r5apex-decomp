#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    u32 name : 24;
    u32 nameLow : 8;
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
        void* reserved[3];
        int (*getSymbol)(KeyValuesSystem*, const char*, bool);
        const char* (*getName)(KeyValuesSystem*, int);
    }* methods;
};
}
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" KeyValuesSystem g_keyValues_141F105C0;
extern "C" KeyValues* g_playlists_166EEDFB8;
extern "C" KeyValues* g_modes_16705B8A0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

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

template<size_t N>
static FORCEINLINE KeyValues* FindSection(KeyValues* root, const char (&name)[N])
{
    static_assert(N <= 256, "Section name exceeds the path buffer");
    if (!root)
        return nullptr;
    char section[256];
    const char* slash = FindChar_14119E744(name, '/');
    const char* part = name;
    if (slash)
    {
        size_t length = slash - name;
        memmove(section, name, length);
        section[length] = 0;
        part = section;
    }
    auto& system = g_keyValues_141F105C0;
    int symbol = system.methods->getSymbol(&system, part, false);
    if (symbol == -1)
        return nullptr;
    auto* key = root->child;
    while (key && key->name != symbol)
        key = key->next;
    if (!key && root->chain)
        key = FindKey_1404744E0(root->chain, name, false);
    if (key && slash)
        key = FindKey_1404744E0(key, slash + 1, false);
    return key;
}

// MapPlaylist supplies two 32-byte name buffers.
using PlaylistName = char[32];

// @decomp va=0x14027a030 symbol=PlaylistForMap_14027A030 status=cleaned name=PlaylistForMap subsys=engine_core
extern "C" DECOMP_NOINLINE bool PlaylistForMap_14027A030(
    const char* map, PlaylistName& playlistName, int, PlaylistName& modeName, int)
{
    for (auto* playlist = KeyValues::first(g_playlists_166EEDFB8); playlist; playlist = KeyValues::after(playlist))
    {
        const char* name = ModeName(playlist);
        auto* modes = FindKey_1404744E0(playlist, "gamemodes", false);
        if (!modes)
            continue;
        for (auto* mode = KeyValues::first(modes); mode; mode = KeyValues::after(mode))
        {
            const char* game = ModeName(mode);
            // A playlist may override the map list supplied by the mode.
            auto* maps = FindSection(mode, "maps");
            if (!maps)
                maps = FindSection(FindKey_1404744E0(g_modes_16705B8A0, game, false), "maps");
            for (auto* item = KeyValues::firstValue(maps); item; item = KeyValues::afterValue(item))
            {
                if (!strcmp(ModeName(item), map))
                {
                    strncpy(playlistName, name, 32);
                    playlistName[31] = 0;
                    strncpy(modeName, game, 32);
                    modeName[31] = 0;
                    return true;
                }
            }
        }
    }
    return false;
}
