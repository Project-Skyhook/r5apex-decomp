// @decomp-ltcg
// Server record reset helper.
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

static DECOMP_NOINLINE void ResetServerRecord_140C73860(u8* object)
{
    Field<u8>(object, 0x6f8) = 0;
    Field<u64>(object, 0x4550) = 0;
    Field<volatile u16>(object, 2) = 0;
    Field<u8>(object, 4) = 0;
    Field<u8>(object, 6) = 0;
    Field<u16>(object, 0x258) = 0;
    Field<u32>(object, 0x270) = 0;
    Field<u16>(object, 0x27f) = 0;
    Field<u8>(object, 0x281) = 0;
    Field<u32>(object, 0x288) = 0;
    Field<u64>(object, 0x294) = 0;
    Field<u64>(object, 0x29c) = 0;
    Field<u32>(object, 0x2a4) = 0;
    Field<int>(object, 0x12f8) = 1;
    Field<int>(object, 0x25c) = -1;
    Field<float>(object, 0x260) = 1.0f;
    Field<u8>(object, 0x279) = 1;
    Field<u8>(object, 0x27a) = 0;
    Field<u8>(object, 0x27c) = 1;
    Field<u8>(object, 0x2a8) = 1;
    Field<u8>(object, 0x2a9) = 0;
    Field<float>(object, 0x2ac) = 2.0f;
    const char** names = reinterpret_cast<const char**>(object + 0x2b0);
    names[13] = names[12] = names[11] = names[10] = names[9] = names[8] = names[7] =
        names[6] = names[5] = names[4] = names[3] = names[2] = names[1] = names[0] = "";
    Field<int>(object, 0x320) = 0;
    Field<int>(object, 0x688) = 0;
    Field<int>(object, 0x4580) = 0;
    Field<u64>(object, 0x4588) = 0;
    Field<u64>(object, 0x4590) = 0;
    Field<u64>(object, 0x4598) = 0;
    Field<u64>(object, 0x6a6) = 0;
    Field<u64>(object, 0x6ae) = 0;
    Field<u64>(object, 0x6b6) = 0;
    Field<u64>(object, 0x6be) = 0;
    Field<u64>(object, 0x6c6) = 0;
    Field<u64>(object, 0x6ce) = 0;
    Field<u64>(object, 0x6d6) = 0;
    Field<u64>(object, 0x6de) = 0;
    Field<u32>(object, 0x6e6) = 0;
    Field<u64>(object, 0x4578) = 0;
}


namespace WeaponDefinitions
{
struct Slot { u64 links[2]; byte* record; };
struct Pool { void (**methods)(Pool*, void*); };
extern "C" Slot* g_Slots_142391238;
extern "C" u16 g_Count_142391252;
extern "C" Pool g_Pool_141F105C0;
extern "C" void* g_Data_14D4ECC48;
extern "C" int g_A_14D4E6FBC, g_B_14D4E9D54, g_C_14D4E6F5C, g_D_14D4E738C, g_E_14D4EB6B8;
extern "C" bool g_LoadedA_14D4E6F5A, g_LoadedB_14D4E6F59, g_LoadedC_14D4E6F58, g_LoadedD_14D4E6FB9, g_LoadedE_14D4E6F5B;
extern "C" bool g_Ready_168590DFA;
extern "C" void ReloadA_1408DFFC0();
extern "C" void ReloadB_140C71700();
extern "C" void ReloadC_1408E09B0();
extern "C" void ReloadD_1408E0E30();
extern "C" void ReloadE_140C71A10();
extern "C" bool Initialize_140C710A0();
extern "C" void* Lookup_140C73480(void*, const char*);
extern "C" void Destroy_140473210(void*);
extern "C" void ReadDefinition_140C77EA0(byte*, void*, const char*);
extern "C" void Activate_140C79DF0(byte*);
extern "C" void UpdateSlot_140C73500(u16);
extern "C" void Finish_140C79730();

// @decomp va=0x140c79a30 symbol=ReloadDefinitions_140C79A30 status=cleaned name=ReloadDefinitions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReloadDefinitions_140C79A30(bool full)
{
    if (full)
    {
        g_A_14D4E6FBC = 0;
        g_LoadedA_14D4E6F5A = false;
        ReloadA_1408DFFC0();
        g_LoadedB_14D4E6F59 = false;
        g_B_14D4E9D54 = 0;
        ReloadB_140C71700();
        g_LoadedC_14D4E6F58 = false;
        g_C_14D4E6F5C = 0;
        ReloadC_1408E09B0();
        g_LoadedD_14D4E6FB9 = false;
        g_D_14D4E738C = 0;
        ReloadD_1408E0E30();
        if (!g_Ready_168590DFA && Initialize_140C710A0())
            g_Ready_168590DFA = true;
        g_LoadedE_14D4E6F5B = false;
        g_E_14D4EB6B8 = 0;
        ReloadE_140C71A10();
    }
    s64 count = g_Count_142391252;
    for (s64 i = 0; i < count; ++i)
    {
        u64 index;
        _addcarry_u64(0, u16(i), 0, &index);
        byte* record = g_Slots_142391238[index].record;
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
            void* object = Field<void*>(record, 0x4578);
            if (object)
            {
                Destroy_140473210(object);
                g_Pool_141F105C0.methods[2](&g_Pool_141F105C0, object);
            }
            ResetServerRecord_140C73860(record);
            ReadDefinition_140C77EA0(record, data, saved);
            record[4] = 0;
            if (active)
                Activate_140C79DF0(record);
        }
        if (update)
            UpdateSlot_140C73500(u16(index));
    }
    Finish_140C79730();
}
}


