// @decomp-ltcg
// Source Engine vphysics: CHLClient::InstallStringTableCallback implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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


struct StringTable;
using ChangeCallback = void (*)(void*, StringTable*, int, const char*, const void*);
struct StringTable
{
    struct Methods
    {
        void* reserved[28];
        void (*SetStringChangedCallback)(StringTable*, void*, ChangeCallback);
    }* methods;
};
struct TableContainer
{
    struct Methods
    {
        void* reserved[3];
        StringTable* (*FindTable)(TableContainer*, const char*);
        void* pad[2];
        void (*SetAllowClientSideAddString)(TableContainer*, StringTable*, bool);
    }* methods;
};
extern "C" TableContainer* g_Tables_14D413E78;
extern "C" StringTable* g_VguiScreen_14D413E70;
extern "C" void OnVguiScreen_1405BD7E0(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_Materials_14D413E38;
extern "C" void OnMaterials_1405BD4C0(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_EffectDispatch_14D414750;
extern "C" void OnEffectDispatch_1405BD530(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_Scenes_14D413910;
extern "C" void OnScenes_1401B3280(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_ParticleEffectNames_14D414768;
extern "C" void OnParticleEffectNames_1405BD560(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_ImpactEffectTableNames_14D415030;
extern "C" void OnImpactEffectTableNames_1405BD6A0(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_ExtraParticleFilesTable_14D413E68;
extern "C" void OnExtraParticleFilesTable_1405BD700(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_Movies_14D415028;
extern "C" void OnMovies_1405BD520(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_WeaponNames_14D415010;
extern "C" void OnWeaponNames_1405BD4E0(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_ScriptNames_14D413E18;
extern "C" StringTable* g_SettingsAssets_14D413E08;
extern "C" void OnSettingsAssets_1405BD840(void*, StringTable*, int, const char*, const void*);
extern "C" StringTable* g_SoundIDs_14D415038;
}

// @decomp va=0x1405bd8a0 symbol=InstallCallbacks_1405BD8A0 status=cleaned name=CHLClient::InstallStringTableCallback subsys=physics
extern "C" DECOMP_NOINLINE void InstallCallbacks_1405BD8A0(void*, const char* name)
{
    if (!Compare_140466D30(name, "VguiScreen"))
    {
        g_VguiScreen_14D413E70 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_VguiScreen_14D413E70->methods->SetStringChangedCallback(g_VguiScreen_14D413E70, nullptr, OnVguiScreen_1405BD7E0);
    }
    else if (!Compare_140466D30(name, "Materials"))
    {
        g_Materials_14D413E38 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_Materials_14D413E38->methods->SetStringChangedCallback(g_Materials_14D413E38, nullptr, OnMaterials_1405BD4C0);
    }
    else if (!Compare_140466D30(name, "EffectDispatch"))
    {
        g_EffectDispatch_14D414750 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_EffectDispatch_14D414750->methods->SetStringChangedCallback(g_EffectDispatch_14D414750, nullptr, OnEffectDispatch_1405BD530);
    }
    else if (!Compare_140466D30(name, "InfoPanel"))
    {
        g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
    }
    else if (!Compare_140466D30(name, "Scenes"))
    {
        g_Scenes_14D413910 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_Tables_14D413E78->methods->SetAllowClientSideAddString(g_Tables_14D413E78, g_Scenes_14D413910, true);
        g_Scenes_14D413910->methods->SetStringChangedCallback(g_Scenes_14D413910, nullptr, OnScenes_1401B3280);
    }
    else if (!Compare_140466D30(name, "ParticleEffectNames"))
    {
        g_ParticleEffectNames_14D414768 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_Tables_14D413E78->methods->SetAllowClientSideAddString(g_Tables_14D413E78, g_ParticleEffectNames_14D414768, true);
        g_ParticleEffectNames_14D414768->methods->SetStringChangedCallback(g_ParticleEffectNames_14D414768, nullptr, OnParticleEffectNames_1405BD560);
    }
    else if (!Compare_140466D30(name, "ImpactEffectTableNames"))
    {
        g_ImpactEffectTableNames_14D415030 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_ImpactEffectTableNames_14D415030->methods->SetStringChangedCallback(g_ImpactEffectTableNames_14D415030, nullptr, OnImpactEffectTableNames_1405BD6A0);
    }
    else if (!Compare_140466D30(name, "ExtraParticleFilesTable"))
    {
        g_ExtraParticleFilesTable_14D413E68 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_Tables_14D413E78->methods->SetAllowClientSideAddString(g_Tables_14D413E78, g_ExtraParticleFilesTable_14D413E68, true);
        g_ExtraParticleFilesTable_14D413E68->methods->SetStringChangedCallback(g_ExtraParticleFilesTable_14D413E68, nullptr, OnExtraParticleFilesTable_1405BD700);
    }
    else if (!Compare_140466D30(name, "Movies"))
    {
        g_Movies_14D415028 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_Movies_14D415028->methods->SetStringChangedCallback(g_Movies_14D415028, nullptr, OnMovies_1405BD520);
    }
    else if (!Compare_140466D30(name, "WeaponNames"))
    {
        g_WeaponNames_14D415010 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_WeaponNames_14D415010->methods->SetStringChangedCallback(g_WeaponNames_14D415010, nullptr, OnWeaponNames_1405BD4E0);
    }
    else if (!Compare_140466D30(name, "ScriptNames"))
    {
        g_ScriptNames_14D413E18 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
    }
    else if (!Compare_140466D30(name, "SettingsAssets"))
    {
        g_SettingsAssets_14D413E08 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
        g_SettingsAssets_14D413E08->methods->SetStringChangedCallback(g_SettingsAssets_14D413E08, nullptr, OnSettingsAssets_1405BD840);
    }
    else if (!Compare_140466D30(name, "SoundIDs"))
    {
        g_SoundIDs_14D415038 = g_Tables_14D413E78->methods->FindTable(g_Tables_14D413E78, name);
    }
}
