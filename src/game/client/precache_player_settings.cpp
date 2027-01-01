// @decomp-flags /GA
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct PlayerSettings
{
    void* header;
    byte* data;
};
extern "C" const char* InternAligned_14046CD60(const char*);
extern "C" const char* InternUnaligned_14046CD70(const char*);
extern "C" void* FindAsset_140442170(const char*);
extern "C" const char* g_Spectator_14D4D9678;
extern "C" byte g_Manager_1647BEF00[];
extern "C" void LoadSettings_1409EF2E0(void*, const char*, int, int);
extern "C" int g_Count_16859B500;
extern "C" PlayerSettings* g_Settings_16859ACF0[];
extern "C" u32 g_Offset_142387BD0, g_Offset_142386E88, g_Offset_142387438, g_Offset_142387708;
extern "C" void Precache_1405B9410(const char*);
extern "C" const char* g_Names_14144C750[5];
extern "C" void* g_Strings_16859D630[5];
extern "C" byte g_Pool_1647CCF48[];
extern "C" void* PoolString_14047BDA0(void*, const char*);

static FORCEINLINE void PrecacheField(byte* data, u32 offset)
{
    const char* name = *reinterpret_cast<const char**>(data + offset);
    if (*name)
        Precache_1405B9410(name);
}
}

static FORCEINLINE byte* SettingsData(PlayerSettings* settings) { return settings->data; }
// @decomp va=0x1407eca50 symbol=PrecachePlayerSettings_1407ECA50 status=cleaned name=PrecachePlayerSettings subsys=animation
extern "C" DECOMP_NOINLINE void PrecachePlayerSettings_1407ECA50()
{
    const char* name = "settings/player/mp/spectator.rpak";
    auto intern = (uintptr_t(name) & 3) ? InternUnaligned_14046CD70 : InternAligned_14046CD60;
    const char* key = intern(name);
    g_Spectator_14D4D9678 = key && FindAsset_140442170(key) ? intern(name) : nullptr;
    LoadSettings_1409EF2E0(g_Manager_1647BEF00, g_Spectator_14D4D9678, 0, 0);
    for (int i = 0; i < g_Count_16859B500; ++i)
    {
        auto* settings = g_Settings_16859ACF0[i];
        _ReadBarrier();
        u32 first = g_Offset_142387BD0;
        _ReadBarrier();
        union { byte* data; u64 addressBits; };
        data = SettingsData(settings);
        PrecacheField(data, first);
        PrecacheField(data, g_Offset_142386E88);
        PrecacheField(data, g_Offset_142387438);
        PrecacheField(data, g_Offset_142387708);
    }
    for (int i = 0; i < 5; ++i)
    {
        const char* text = g_Names_14144C750[i];
        g_Strings_16859D630[i] = text && *text ? PoolString_14047BDA0(g_Pool_1647CCF48, text) : nullptr;
    }
}
