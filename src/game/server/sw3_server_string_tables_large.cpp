// Server CServerGameDLL helper: create server network string tables.
#include "tier0/platform.h"
#include <windows.h>

namespace ServerStringTables
{
struct Table
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual int AddString(bool server, const char* name, int size = -1, const void* data = nullptr) = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Configure(bool, void*, void*) = 0;
};
struct Container
{
    virtual void Slot0() = 0;
    virtual Table* CreateStringTable(bool, const char*, int, int, int, int) = 0;
};
struct SettingsAsset { const char* name; };
struct SettingsList
{
    CRITICAL_SECTION lock;
    SettingsAsset** items;
    s64 capacity;
    s64 growSize;
    int count;
};

extern "C" Container* g_Container_14D4ECBA0;
extern "C" SettingsList g_Settings_165E4A5C8;
extern "C" Table* g_ScreenTable_1423DCC98;
extern "C" Table* g_ExtraParticleFilesTable_14D4ECC00;
extern "C" Table* g_ParticleEffectNames_14D4EC378;
extern "C" Table* g_ImpactEffectTableNames_14D4EC398;
extern "C" Table* g_EffectDispatch_14D4ECBF8;
extern "C" Table* g_VguiScreen_14D4ECC10;
extern "C" Table* g_Materials_14D4EC4B8;
extern "C" Table* g_InfoPanel_14D4EC4D8;
extern "C" Table* g_Scenes_14D4ECAE0;
extern "C" Table* g_Movies_14D4ECAF8;
extern "C" Table* g_WeaponNames_14D4EC3A0;
extern "C" Table* g_ScriptNames_14D4EC370;
extern "C" Table* g_SettingsAssets_14D4EC4C8;
static Table* g_SoundIDs_14D4ECC20;

// @decomp va=0x140d58790 symbol=CreateServerNetworkStringTables status=cleaned name=CServerGameDLL::vfunc_16 subsys=server_and_world
extern "C" void CreateServerNetworkStringTables()
{
    g_ExtraParticleFilesTable_14D4ECC00 = g_Container_14D4ECBA0->CreateStringTable(true, "ExtraParticleFilesTable", 2048, 0, 0, 1);
    g_ParticleEffectNames_14D4EC378 = g_Container_14D4ECBA0->CreateStringTable(true, "ParticleEffectNames", 2048, 0, 0, 1);
    g_ImpactEffectTableNames_14D4EC398 = g_Container_14D4ECBA0->CreateStringTable(true, "ImpactEffectTableNames", 256, 0, 0, 1);
    g_EffectDispatch_14D4ECBF8 = g_Container_14D4ECBA0->CreateStringTable(true, "EffectDispatch", 1024, 0, 0, 0);
    g_VguiScreen_14D4ECC10 = g_Container_14D4ECBA0->CreateStringTable(true, "VguiScreen", 256, 0, 0, 0);
    g_Materials_14D4EC4B8 = g_Container_14D4ECBA0->CreateStringTable(true, "Materials", 1024, 0, 0, 1);
    g_InfoPanel_14D4EC4D8 = g_Container_14D4ECBA0->CreateStringTable(true, "InfoPanel", 128, 0, 0, 0);
    g_Scenes_14D4ECAE0 = g_Container_14D4ECBA0->CreateStringTable(true, "Scenes", 8192, 0, 0, 1);
    g_Movies_14D4ECAF8 = g_Container_14D4ECBA0->CreateStringTable(true, "Movies", 16, 0, 0, 1);
    g_WeaponNames_14D4EC3A0 = g_Container_14D4ECBA0->CreateStringTable(true, "WeaponNames", 256, 0, 0, 1);
    g_ScriptNames_14D4EC370 = g_Container_14D4ECBA0->CreateStringTable(true, "ScriptNames", 4096, 0, 0, 1);
    g_SettingsAssets_14D4EC4C8 = g_Container_14D4ECBA0->CreateStringTable(true, "SettingsAssets", 8192, 0, 0, 1);
    g_SoundIDs_14D4ECC20 = g_Container_14D4ECBA0->CreateStringTable(true, "SoundIDs", 1023, 0, 0, 2);

    g_SoundIDs_14D4ECC20->Configure(true, nullptr, nullptr);
    g_Materials_14D4EC4B8->AddString(true, "error");
    g_ParticleEffectNames_14D4EC378->AddString(true, "error");
    g_EffectDispatch_14D4ECBF8->AddString(true, "error");
    g_ImpactEffectTableNames_14D4EC398->AddString(true, "default");

    EnterCriticalSection(&g_Settings_165E4A5C8.lock);
    for (int i = 0; i < g_Settings_165E4A5C8.count; ++i)
        g_SettingsAssets_14D4EC4C8->AddString(true, g_Settings_165E4A5C8.items[i]->name);
    LeaveCriticalSection(&g_Settings_165E4A5C8.lock);
    g_ScreenTable_1423DCC98 = g_VguiScreen_14D4ECC10;
}
}
