// @decomp-ltcg
// Client weapon definitions and rumble setup.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<typename T>
FORCEINLINE T& Field(u8* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}
}

namespace ClientWeaponDefinitions
{
struct Slot { u64 links[2]; byte* record; };
struct Pool { void (**methods)(Pool*, void*); };
extern "C" Slot* g_Slots_142327DE8;
extern "C" u16 g_Count_142327E02;
extern "C" Pool g_Pool_141F105C0;
extern "C" void* g_Data_14D4ECC48;
extern "C" int g_A_14D4E6FBC, g_B_14D4E9D54, g_C_14D4E6F5C, g_D_14D4E738C, g_E_14D4EB6B8;
extern "C" bool g_LoadedA_14D4E6F5A, g_LoadedB_14D4E6F59, g_LoadedC_14D4E6F58, g_LoadedD_14D4E6FB9, g_LoadedE_14D4E6F5B;
extern "C" bool g_Ready_168590B3B;
extern "C" void ReloadA_1408DFFC0();
extern "C" void ReloadB_1408E06A0();
extern "C" void ReloadC_1408E09B0();
extern "C" void ReloadD_1408E0E30();
extern "C" void ReloadE_1408E1150();
extern "C" bool Initialize_1408DF7B0();
extern "C" void* Lookup_140C73480(void*, const char*);
extern "C" void Destroy_140473210(void*);
extern "C" void ReadDefinition_1408E81E0(byte*, void*, const char*);
extern "C" void Activate_1408EA130(byte*);
extern "C" void UpdateSlot_1408E3D40(u16);
extern "C" void Finish_1408E9940();

extern "C" void ResetClientRecord_1408E40A0(byte*);
extern "C" void* g_VM_14D4D9700;
extern "C" byte g_Effects_1423376C0[], g_Effects_142336A00[], g_Effects_142336630[];
extern "C" byte g_Rumble_142336AB0[], g_Rumble_142337370[], g_Rumble_142336AE0[];
extern "C" void ClearEffects_1409B4CA0(void*);
extern "C" void ClearRumble_1409B4D80(void*);
extern "C" void InitRumble_1409A60A0();
extern "C" void ScriptCall_1410559F0(void*, const char*);

// @decomp va=0x1408e9c40 symbol=ReloadDefinitions_1408E9C40 status=cleaned name=ReloadDefinitions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReloadDefinitions_1408E9C40(bool full, bool rumble)
{
    if (full)
    {
        g_A_14D4E6FBC = 0;
        g_LoadedA_14D4E6F5A = false;
        ReloadA_1408DFFC0();
        g_LoadedB_14D4E6F59 = false;
        g_B_14D4E9D54 = 0;
        ReloadB_1408E06A0();
        g_LoadedC_14D4E6F58 = false;
        g_C_14D4E6F5C = 0;
        ReloadC_1408E09B0();
        g_LoadedD_14D4E6FB9 = false;
        g_D_14D4E738C = 0;
        ReloadD_1408E0E30();
        if (!g_Ready_168590B3B && Initialize_1408DF7B0())
            g_Ready_168590B3B = true;
        g_LoadedE_14D4E6F5B = false;
        g_E_14D4EB6B8 = 0;
        ReloadE_1408E1150();
    }
    s64 count = g_Count_142327E02;
    for (s64 i = 0; i < count; ++i)
    {
        u64 index;
        _addcarry_u64(0, u16(i), 0, &index);
        byte* record = g_Slots_142327DE8[index].record;
        const char* name = (const char*)record + 6;
        if (!*name)
            continue;
        bool update = record[5];
        void* data = Lookup_140C73480(g_Data_14D4ECC48, name);
        if (data)
        {
            bool active = record[4];
            struct ReloadScratch
            {
                byte reserved[0x30];
                char name[80];
            } copy;
            char* saved = copy.name;
            char* dst = saved;
            while ((*dst++ = *name++) != 0)
            {
            }
            void* object = Field<void*>(record, 0x4560);
            if (object)
            {
                Destroy_140473210(object);
                g_Pool_141F105C0.methods[2](&g_Pool_141F105C0, object);
            }
            ResetClientRecord_1408E40A0(record);
            ReadDefinition_1408E81E0(record, data, saved);
            record[4] = 0;
            if (active)
                Activate_1408EA130(record);
        }
        if (update)
            UpdateSlot_1408E3D40(u16(index));
    }
    Finish_1408E9940();
    if (rumble && g_VM_14D4D9700)
    {
        ClearEffects_1409B4CA0(g_Effects_1423376C0);
        ClearEffects_1409B4CA0(g_Effects_142336A00);
        ClearEffects_1409B4CA0(g_Effects_142336630);
        ClearRumble_1409B4D80(g_Rumble_142336AB0);
        ClearRumble_1409B4D80(g_Rumble_142337370);
        ClearRumble_1409B4D80(g_Rumble_142336AE0);
        InitRumble_1409A60A0();
        ScriptCall_1410559F0(g_VM_14D4D9700, "ClientCodeCallback_SetupRumble");
    }
}
}


