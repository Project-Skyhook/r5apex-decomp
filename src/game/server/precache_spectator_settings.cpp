#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SettingsEntry { void* reserved; byte* fields; };
struct Assets
{
    struct Methods
    {
        void* reserved[8];
        void (*Precache)(Assets*, bool, const char*, int, void*);
    }* methods;
};
extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Lookup_140442170(void*);
extern "C" void SetSettings_140FB3BB0(void*, void*, unsigned, unsigned);
extern "C" const char* FindName_14047BDA0(void*, const char*);
extern "C" const char g_SpectatorSettings_141435A20[];
extern "C" void* g_SpectatorKey_14D4E6F48;
extern "C" byte g_SpectatorConfig_165789660[];
extern "C" int g_SettingsCount_1694FE660;
extern "C" SettingsEntry* g_Settings_1694FDE50[];
extern "C" unsigned g_FirstField_142387BD0;
extern "C" unsigned g_SecondField_142386E88;
extern "C" unsigned g_ThirdField_142387438;
extern "C" unsigned g_FourthField_142387708;
extern "C" Assets* g_Assets_14D4EC398;
extern "C" byte g_Names_1657893A8[];
extern "C" byte g_ImageBase_140000000[];

static FORCEINLINE void Precache(byte* fields, unsigned offset)
{
    const char* name = *reinterpret_cast<const char* const*>(fields + offset);
    if (*name)
        g_Assets_14D4EC398->methods->Precache(g_Assets_14D4EC398, true, name, -1, nullptr);
}
}

// @decomp va=0x140b70b20 symbol=LoadSpectatorSettings_140B70B20 status=cleaned name=LoadSpectatorSettings subsys=particles
extern "C" DECOMP_NOINLINE void LoadSpectatorSettings_140B70B20()
{
    const char* path = g_SpectatorSettings_141435A20;
    auto find = (reinterpret_cast<u64>(path) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
    void* key = find(path);
    if (key && Lookup_140442170(key))
        key = find(path);
    else
        key = nullptr;
    g_SpectatorKey_14D4E6F48 = key;
    SetSettings_140FB3BB0(g_SpectatorConfig_165789660, key, 0, 0);
    for (int i = 0; i < g_SettingsCount_1694FE660; ++i)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(g_Settings_1694FDE50[i]), 0, &address);
        auto* entry = reinterpret_cast<SettingsEntry*>(address);
        unsigned first = g_FirstField_142387BD0;
        _ReadBarrier();
        union { decltype(entry->fields) fields; u64 addressBits; };
        fields = entry->fields;
        Precache(fields, first);
        Precache(fields, g_SecondField_142386E88);
        Precache(fields, g_ThirdField_142387438);
        Precache(fields, g_FourthField_142387708);
    }
    // Resolve the five spectator names from the image-relative name table.
    u64 base = reinterpret_cast<u64>(g_ImageBase_140000000);
    s64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
    do
    {
        const char* name = *reinterpret_cast<const char* const*>(base + offset + 0x144c750);
        const char* resolved = name && *name ? FindName_14047BDA0(g_Names_1657893A8, name) : nullptr;
        *reinterpret_cast<const char**>(base + offset + 0x294fe790) = resolved && *resolved ? resolved : nullptr;
        offset += 8;
    } while (offset < 0x28);
}
