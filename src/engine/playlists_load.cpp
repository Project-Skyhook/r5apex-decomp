// @decomp-ltcg
// Engine core: load playlist definitions from text buffer or disk and activate them.
#include "tier0/platform.h"
#include <string.h>

namespace EnginePlaylistsLoad
{
struct Allocator;
struct AllocatorVTable
{
    void* slot0;
    void* (*Alloc)(Allocator*, size_t);
    void* slot2;
    void* (*Realloc)(Allocator*, void*, size_t);
    void* slot4;
    void (*Free)(Allocator*, void*);
};

struct Allocator { AllocatorVTable* vtable; };

struct KeySystemVTable
{
    void* slot0;
    void* (*Allocate)(void*, size_t);
    void (*Free)(void*, void*);
    void* slots[7];
    int (*InternName)(void*, int*, const char*, bool);
};

struct KeySystem { KeySystemVTable* methods; };

extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName : 24;
    u32 nameLow : 8;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName = 0;
        nameLow = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        nameLow = static_cast<u8>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

extern "C"
{
extern Allocator* g_Allocator_14D40B538;
extern char* g_PlaylistText_16705BA30;
extern u32 g_PlaylistTextLen_16705B98C;
extern bool g_PlaylistDirty_1666ED405;
extern KeyValues* g_PlaylistKV_16705B980;
extern void* g_PlaylistBackupA_16705B8A0;
extern void* g_PlaylistBackupB_166EEDFB8;
extern void* g_PlaylistBackupC_16705B8A8;
extern u64 g_PlaylistHash_166EEDFB0;
extern u64 g_CrcTable_14130E9C0[];
extern char g_ActivePlaylist_14B37DE80[];
extern char g_ActivePlaylistFlag_14B37DEA3;
extern char g_PendingMode_14B3800B0[];

extern Allocator* GetAllocator_140462930();
extern bool KeyValues_LoadText_1404763C0(void*, const char*, const char*, void*, const char*, void*, int);
extern void DestroyKeyValues_140473210(KeyValues*);
extern void* CopyMemory_14119E100(void*, const void*, size_t);
extern bool LoadPlaylist_140277A20();
extern bool ParsePlaylistData_1402772A0();
extern void LogWarning_1401EAF50(int, const char*, ...);
extern bool SelectPlaylist_1402790C0(const char*);
extern void UpdatePlaylist_140279CF0(const char*);
extern const char* GetDefaultPlaylist_140473320(void*);
extern void SelectMode_140278C50(const char*);
}

static DECOMP_NOINLINE bool Load_1404763C0(void* root, const char* name, const char* text, void* fs, const char*, void*, int flags)
{
    return KeyValues_LoadText_1404763C0(root, name, text, fs, nullptr, nullptr, flags);
}

static FORCEINLINE u64 HashPlaylistString(const char* s)
{
    const u64* t = g_CrcTable_14130E9C0;
    u64 h = 0xe0525e8c9b98c0a6ULL ^ (static_cast<u64>(static_cast<u8>(*s)) << 56);
    if (*s)
    {
        do
        {
            u8 c = static_cast<u8>(*++s);
            h = t[0x700 + (h & 0xFF)] ^ (static_cast<u64>(c) << 56) ^ (h >> 8);
        } while (*s);
    }
    return t[0x600 + ((h >> 48) & 0xFF)] ^
           t[0x500 + ((h >> 40) & 0xFF)] ^
           t[0x400 + ((h >> 32) & 0xFF)] ^
           t[0x300 + ((h >> 24) & 0xFF)] ^
           t[0x200 + ((h >> 16) & 0xFF)] ^
           t[0x100 + ((h >> 8) & 0xFF)] ^
           t[0x700 + (h >> 56)] ^
           t[h & 0xFF];
}

static FORCEINLINE size_t LocalStrLen(const char* s)
{
    return strlen(s);
}
} // namespace EnginePlaylistsLoad

using namespace EnginePlaylistsLoad;

extern "C" __declspec(dllexport) bool Keep_Load_1404763C0_Ref(void* root, const char* name, const char* text, void* fs, int flags)
{
    return EnginePlaylistsLoad::Load_1404763C0(root, name, text, fs, nullptr, nullptr, flags);
}

// @decomp va=0x140277c50 symbol=Playlists_Load_140277C50 status=cleaned name=Playlists_Load subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool Playlists_Load_140277C50(const char* text)
{
    KeyValues* kv = nullptr;
    bool loaded = false;
    if (text)
    {
        kv = new KeyValues("playlists");
        reinterpret_cast<u8*>(kv)[0x29] = 1;
        loaded = Load_1404763C0(kv, "playlists", text, nullptr, nullptr, nullptr, 5);
        if (loaded)
        {
            if (g_PlaylistText_16705BA30)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, g_PlaylistText_16705BA30);
            }
            g_PlaylistTextLen_16705B98C = static_cast<u32>(LocalStrLen(text) + 1);
            size_t allocSize = g_PlaylistTextLen_16705B98C;
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_PlaylistText_16705BA30 = static_cast<char*>(g_Allocator_14D40B538->vtable->Alloc(g_Allocator_14D40B538, allocSize));
            CopyMemory_14119E100(g_PlaylistText_16705BA30, text, g_PlaylistTextLen_16705B98C);
        }
    }
    else if (g_PlaylistDirty_1666ED405)
    {
        g_PlaylistDirty_1666ED405 = false;
        kv = new KeyValues("playlists");
        reinterpret_cast<u8*>(kv)[0x29] = 1;
        if (LoadPlaylist_140277A20())
            loaded = Load_1404763C0(kv, "playlists", g_PlaylistText_16705BA30, nullptr, nullptr, nullptr, 5);
    }
    else
    {
        return false;
    }

    if (loaded)
    {
        KeyValues* oldKV = g_PlaylistKV_16705B980;
        void* oldA = g_PlaylistBackupA_16705B8A0;
        void* oldB = g_PlaylistBackupB_166EEDFB8;
        void* oldC = g_PlaylistBackupC_16705B8A8;
        g_PlaylistKV_16705B980 = kv;

        if (ParsePlaylistData_1402772A0())
        {
            g_PlaylistHash_166EEDFB0 = HashPlaylistString(g_PlaylistText_16705BA30);
            if (oldKV)
            {
                DestroyKeyValues_140473210(oldKV);
                delete oldKV;
            }
        }
        else
        {
            KeyValues* failed = g_PlaylistKV_16705B980;
            if (failed)
            {
                DestroyKeyValues_140473210(failed);
                delete failed;
            }
            g_PlaylistKV_16705B980 = oldKV;
            g_PlaylistBackupA_16705B8A0 = oldA;
            g_PlaylistBackupB_166EEDFB8 = oldB;
            g_PlaylistBackupC_16705B8A8 = oldC;
            if (!oldKV)
                LogWarning_1401EAF50(5, "Failed to load playlist data\n");
        }

        if (g_ActivePlaylist_14B37DE80[0])
        {
            if (strlen(g_ActivePlaylist_14B37DE80) >= 1 && SelectPlaylist_1402790C0(g_ActivePlaylist_14B37DE80))
            {
                if (g_ActivePlaylistFlag_14B37DEA3)
                    UpdatePlaylist_140279CF0(g_ActivePlaylist_14B37DE80);
            }
            else if (g_PlaylistBackupC_16705B8A8)
            {
                const char* defaultName = GetDefaultPlaylist_140473320(g_PlaylistBackupC_16705B8A8);
                if (LocalStrLen(defaultName) >= 1)
                    SelectPlaylist_1402790C0(defaultName);
            }
        }

        if (g_PendingMode_14B3800B0[0])
            SelectMode_140278C50(g_PendingMode_14B3800B0);

        return true;
    }

    DestroyKeyValues_140473210(kv);
    delete kv;
    return false;
}
