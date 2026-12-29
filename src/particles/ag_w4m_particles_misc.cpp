// Particle entity helpers: weapon switch check, name table lookup, playlist float var, and active sub-object lookup.
#include "tier0/platform.h"

namespace
{
struct EntInfo48
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct NameRecord
{
    char name[0x100];
};

struct ConVarInt
{
    u8 pad_00[0x6c];
    s32 value;
};

struct IPlaylistMgr
{
    void** vtbl;
};

struct SubObjVtbl38
{
    u8 pad[0x38];
    bool (*Check38)(void* self);
};

static FORCEINLINE int CompareNoCase(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
} // namespace

extern "C" EntInfo48 g_EntInfos_14241F1A8[];
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" NameRecord g_ParticleNames_1694FE7C0[];
extern "C" int g_ParticleNameCount_14D4E6F40;
extern "C" ConVarInt* g_PlaylistWarnCvar_14236eb08;
extern "C" IPlaylistMgr* g_pPlaylistMgr_14d4ec388;
extern "C" float ParseFloat_1411b2850(const char* str, const char** endPtr);

static FORCEINLINE void* ResolveEnt48(u32 handle)
{
    if (handle != ~0u)
    {
        EntInfo48& entry = g_EntInfos_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x140b52400 symbol=ParticleEnt_IsSwitchingWeapon_140B52400 status=cleaned name=IsSwitchingWeapon subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_IsSwitchingWeapon_140B52400(u8* self, s32 slot)
{
    if (static_cast<u32>(slot) >= 3u)
    {
        Warning_1408DDB70("IsSwitching: Invalid weapon slot specified: %d", slot);
        return false;
    }
    return static_cast<u32>(slot) < 2u && self[0x16d8 + slot] != 0xffu;
}

// @decomp va=0x140bb4e40 symbol=FindParticleName_140BB4E40 status=cleaned name=FindParticleName subsys=particles
extern "C" DECOMP_NOINLINE int FindParticleName_140BB4E40(void*, const char* name)
{
    if (name && *name)
    {
        for (int i = 0; i < g_ParticleNameCount_14D4E6F40; ++i)
        {
            if (!CompareNoCase(g_ParticleNames_1694FE7C0[i].name, name))
                return i;
        }
    }
    return -1;
}

// @decomp va=0x140bb5f90 symbol=GetCurrentPlaylistVarFloat_140BB5F90 status=cleaned name=GetCurrentPlaylistVarFloat subsys=particles
extern "C" DECOMP_NOINLINE float GetCurrentPlaylistVarFloat_140BB5F90(const char* varName, float defaultVal)
{
    using GetVarFn = const char* (*)(void*, const char*);
    using GetCurFn = const char* (*)(void*);
    IPlaylistMgr* mgr = g_pPlaylistMgr_14d4ec388;
    const char* str = reinterpret_cast<GetVarFn>(mgr->vtbl[0x2e0 / 8])(mgr, varName);
    mgr = g_pPlaylistMgr_14d4ec388;
    const char* cur = reinterpret_cast<GetCurFn>(mgr->vtbl[0x2d8 / 8])(mgr);
    (void)cur;
    if (str)
    {
        const char* endPtr;
        float result = ParseFloat_1411b2850(str, &endPtr);
        if (!g_PlaylistWarnCvar_14236eb08->value || *endPtr == '\0')
            return result;
        Warning_1408DDB70(
            "%s( %s, %f ) - Playlist value is not a float - Received (%s)",
            "GetCurrentPlaylistVarFloat",
            varName,
            static_cast<double>(defaultVal),
            str);
    }
    return defaultVal;
}

// @decomp va=0x140bf0530 symbol=ParticleEnt_GetActiveSub3B8_140BF0530 status=cleaned name=sub_140bf0530 subsys=particles
extern "C" DECOMP_NOINLINE void* ParticleEnt_GetActiveSub3B8_140BF0530(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveEnt48(*reinterpret_cast<u32*>(self + 0x3c4)));
    if (ent && ent[0x308] == 7)
    {
        void* sub = *reinterpret_cast<void**>(ent + 0x3b8);
        if (sub && (*reinterpret_cast<SubObjVtbl38**>(sub))->Check38(sub))
            return sub;
    }
    return nullptr;
}
