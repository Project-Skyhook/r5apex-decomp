// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <emmintrin.h>
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_client_charm.cpp ---
namespace src_m0 {
// Validates a charm model asset and viewmodel attachment before updating a client weapon charm.

namespace ClientWeaponCharm
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    int (*Index)(Models*, const char*);
    void* pad2;
    const char* (*Name)(Models*, int);
    void* gap[26];
    void* (*Studio)(Models*, void*);
    void* gap3[4];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D413E20;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            ((CacheMethods*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)cache->methods)))->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindAttachment_1401D7070(Context*, const char*);


extern "C" const char* WeaponName_1407DC230(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);

static DECOMP_NOINLINE const char* ViewName_140A50E50(byte* self)
{
    int index = *reinterpret_cast<int*>(self + 0x1434);
    const char* info = *reinterpret_cast<const char**>(self + 0x16b8);
    if (index >= 0)
    {
        const char* name = info + ((s64)index << 8) + 0x579d8;
        if (*name)
            return name;
    }
    return info + *reinterpret_cast<u16*>(self + 0x2804) + 0x6e4;
}

extern "C" void Refresh_140A3D190(byte*);

// @decomp va=0x140a3d580 symbol=SetClientWeaponCharm_140A3D580 status=cleaned name=SetClientWeaponCharm subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetClientWeaponCharm_140A3D580(byte* self, const char* model, const char* attachment)
{
    if (!model || !*model)
    {
        Warning_1408DDB70("\nInvalid model asset. Trying to set weapon charm for weapon %s\n", WeaponName_1407DC230(self));
        return;
    }
    int index = g_models_14D413E20->methods->Index(g_models_14D413E20, model);
    if (index < 0)
    {
        Warning_1408DDB70("\nCould not find model index for weapon charm model %s. Model should be precached.\n", model);
        return;
    }
    int view = g_models_14D413E20->methods->Index(g_models_14D413E20, ViewName_140A50E50(self));
    if (view < 0)
    {
        Warning_1408DDB70("\nCould not find viewmodel index for weapon %s; trying to set weapon charm %s. Model should be precached.\n", WeaponName_1407DC230(self), model);
        return;
    }
    int slot = 0;
    bool found = false;
    void* asset = g_models_14D413E20->methods->Find(g_models_14D413E20, view);
    if (asset)
    {
        Cache* cache = g_cache_14D40B328;
        void* header = g_models_14D413E20->methods->Studio(g_models_14D413E20, asset);
        Context context;
        Init_14033D8B0(&context, 0, header, cache);
        if (context.header)
        {
            slot = FindAttachment_1401D7070(&context, attachment) + 1;
            found = true;
        }
    }
    if (!found)
    {
        Warning_1408DDB70("\nCould not find viewmodel for weapon. Setting weapon charm for %s\n", WeaponName_1407DC230(self));
        return;
    }
    if (slot <= 0)
    {
        Warning_1408DDB70("\nCould not find attachment %s for weapon %s.\n", attachment, WeaponName_1407DC230(self));
        return;
    }
    *reinterpret_cast<int*>(self + 0x1438) = index;
    *reinterpret_cast<int*>(self + 0x143c) = slot;
    Refresh_140A3D190(self);
}
}
} // namespace src_m0

// --- Merged from zqwc_client_class_event.cpp ---
namespace src_m1 {
namespace ClientWeaponClassEvent
{
struct TeamList
{
    byte** teams;
    byte gap[16];
    int count;
};
extern "C" TeamList g_Teams_16447CB18;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

template<bool Identity> static FORCEINLINE byte* Team(byte* entity)
{
    for (int i = 0; i < g_Teams_16447CB18.count; ++i)
        if (Field<int>(g_Teams_16447CB18.teams[i], 0xa14) == Field<int>(entity, 0x3f0))
            return Identity ? (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Teams_16447CB18.teams[i])) : g_Teams_16447CB18.teams[i];
    return nullptr;
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
union Handle { unsigned value; struct { u16 index,serial; }; };
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void* g_Event_141721CC8;
extern "C" byte* g_Classes_14D415010;
extern "C" void* volatile g_VM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(byte*);
extern "C" void Warning_1408DDB70(const char*,...);

struct ScriptArg
{
    const void* value;
    int length, type;
};
extern "C" void Call_141055BF0(void*,void*,ScriptArg*,int,void*,void*);
static DECOMP_NOINLINE void Dispatch_1407A6080(void* vm, void* cb, int, int, int, void* entity, const char* name)
{
    ScriptArg args[2];
    args[0].value = entity;
    args[0].type = 0x230000;
    args[1].value = name;
    args[1].type = 0x220000;
    Call_141055BF0(vm,cb,args,2,nullptr,nullptr);
}

static FORCEINLINE byte* Local()
{
    unsigned handle = g_Player_14172E9CC.value;
    if (handle != ~0u)
    {
        const Entry& e = g_ClientEntries_141F33F58[u16(handle)];
        if (e.serial == g_Player_14172E9CC.serial)
            return e.entity;
    }
    return nullptr;
}

static FORCEINLINE byte* Owner(const unsigned& other)
{
    if (other != ~0u)
    {
        const Entry& e = g_ClientEntries_141F33F58[int(other & 65535)];
        if (e.serial == (other >> 16))
            return e.entity;
    }
    return nullptr;
}

// @decomp va=0x140a5c540 symbol=WeaponClassEvent_140A5C540 status=cleaned name=WeaponClassEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponClassEvent_140A5C540(byte* self, int index)
{
    void* cb = g_Event_141721CC8;
    if (!cb)
        return;
    byte* data = Field<byte*>(self,0x1330);
    if (!data[0x68f])
        return;
    byte* player = Local();
    byte* owner = Owner(Field<unsigned>(self,0x43c));
    if (owner == player)
    {
        if (!data[0x690])
            return;
    }
    else
    {
        byte* team = Team<true>(self);
        if (team == Team<false>(player))
            return;
    }
    const char* name;
    if (index == 65535 || index == 255)
        name = "";
    else
    {
        using Lookup = const char* (*)(byte*,int);
        name = Field<Lookup*>(g_Classes_14D415010,0)[0x50/8](g_Classes_14D415010,index);
    }
    if (!name || !*name)
        Warning_1408DDB70("Invalid weapon class index");
    Dispatch_1407A6080(g_VM_14D4D9700,cb,0,0,0,ScriptHandle_1407D9330(self),name);
}
}
} // namespace src_m1

// --- Merged from zqwc_client_discharge.cpp ---
namespace src_m2 {
// Invokes SustainedDischargeBegin on the client weapon and consumes ammo pool if positive.

namespace ClientDischargeCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[14];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141723FDC;
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);


extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void ConsumePool_140A5A790(Weapon*, int, int);

static FORCEINLINE int Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723FDC, 0);
        table[0](random, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_1407D9330(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[13], &arg, 1, &result, nullptr);
    int answer = 0;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = 0; break;
    case 1: answer = int(result.number); break;
    case 5: answer = result.integer; break;
    case 6: answer = result.value; break;
    }
    void* data = result.object;
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4D9700->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

// @decomp va=0x140a468f0 symbol=BeginClientDischarge_140A468F0 status=cleaned name=BeginClientDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginClientDischarge_140A468F0(Weapon* self)
{
    if (!self->callbacks[13])
        return false;
    int amount = Invoke(self);
    if (amount < 0)
    {
        Warning_1408DDB70("SustainedDischargeBegin callback returned a negative value %i.\n", amount);
        return false;
    }
    if (!amount)
    {
        if (self->Field<byte>(0x19f1))
            self->Field<byte>(0x13a4) = 1;
        return false;
    }
    if (amount > 0)
    {
        if (self->Field<int>(0x1b58) > 0)
        {
            if (!self->Field<byte>(0x1b84))
            {
                unsigned& cur = self->Field<unsigned>(0x1334);
                if (unsigned(amount) > cur)
                    cur = 0;
                else
                    cur -= amount;
            }
            if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4)
                ConsumePool_140A5A790(self, AmmoType_140A5A6A0(self), amount);
        }
        else
            ConsumePool_140A5A790(self, AmmoType_140A5A6A0(self), amount);
    }
    return true;
}
}
} // namespace src_m2

// --- Merged from zqwc_client_dump.cpp ---
namespace src_m3 {
namespace ClientWeaponDump
{
struct Group
{
    byte pad[8];
    const char** names;
    u16* ids;
    byte pad2[8];
    unsigned count;
};
struct Stats
{
    unsigned total, bytes;
    byte reserved[8];
};
struct Manager
{
    byte pad[0x40];
    void (*stats)(u16*, int, Stats*);
    byte pad2[0x18];
    void (*update)(u16*, float*, unsigned, u16);
    byte pad3[0x10];
    void (*dump)(u16, const char*, bool);
    Group* groups;
    byte pad4[0x2c];
    u16 mode;
};
struct ConVar
{
    struct Methods
    {
        void* unused[16];
        void (*set)(ConVar*, int);
    }* methods;
    byte padding[0x64];
    u16 id;
};
extern "C" ConVar* g_Dump_1423479E8;
extern "C" ConVar* g_Once_142347B28;
extern "C" int g_NumDumps_14D4E6D48;
extern "C" int Format_1401DBD00(char*, const char*, ...);

// @decomp va=0x140aa78c0 symbol=DumpGroups_140AA78C0 status=cleaned name=DumpGroups subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DumpGroups_140AA78C0(Manager* self, const u16* groups, const float* times, unsigned count)
{
    u16 ids[2048];
    float values[2048];
    unsigned n = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        float time = times[i];
        unsigned index = groups[i];
        Group& group = self->groups[index];
        for (unsigned j = 0; j < group.count; ++j)
        {
            Group& current = self->groups[index];
            u16 id = current.ids[j];
            u16 requested = g_Dump_1423479E8->id;
            if (requested < 128)
            {
                if (requested == id)
                {
                    int previous = g_NumDumps_14D4E6D48++;
                    Stats stats;
                    self->stats(&id,1,&stats);
                    if (unsigned(g_NumDumps_14D4E6D48) >= 60 || g_NumDumps_14D4E6D48 * stats.bytes >= 100000)
                    {
                        g_Dump_1423479E8->methods->set(g_Dump_1423479E8, -1);
                        g_NumDumps_14D4E6D48 = 0;
                    }
                    char path[256];
                    Format_1401DBD00(path,"dump_%s.txt",current.names[j]);
                    self->dump(id,path,previous>0);
                }
            }
            else
            {
                g_NumDumps_14D4E6D48 = 0;
                if (g_Once_142347B28->id == id)
                {
                    g_Once_142347B28->methods->set(g_Once_142347B28, -1);
                    self->dump(id,nullptr,false);
                }
            }
            ids[n] = group.ids[j];
            values[n] = time;
            ++n;
        }
    }
    self->update(ids,values,n,self->mode);
}
}
} // namespace src_m3

// --- Merged from zqwc_client_reload_definitions.cpp ---
namespace src_m4 {
// Client weapon definitions and rumble setup.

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
} // namespace src_m4

// --- Merged from zqwc_discharge.cpp ---
namespace src_m5 {
// Invokes SustainedDischargeBegin on the shared weapon, consuming ammo or flagging completion.

namespace DischargeCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1678];
    void* callbacks[14];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172C944[][6];
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);


extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" byte* g_Globals_14D4EC368;
static DECOMP_NOINLINE void Consume_14101CD40(Weapon* self, unsigned amount)
{
    if (self->Field<byte>(0x1af4))
        return;
    unsigned cur = self->Field<unsigned>(0x1224);
    unsigned next = amount > cur ? 0 : cur - amount;
    if (cur != next)
    {
        short slot = self->Field<short>(0x58);
        if (slot != -1)
            _InterlockedOr16(*reinterpret_cast<short**>(g_Globals_14D4EC368 + 0x78) + 32 + slot, 512);
        self->Field<unsigned>(0x1224) = next;
    }
}
extern "C" int AmmoType_14101DA20(Weapon*);
extern "C" void ConsumePool_14101DC30(Weapon*, int, int);

static FORCEINLINE int Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[13][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_140B5EB70(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[13], &arg, 1, &result, nullptr);
    int answer = 0;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = 0; break;
    case 1: answer = int(result.number); break;
    case 5: answer = result.integer; break;
    case 6: answer = result.value; break;
    }
    void* data = result.object;
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4EA680->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

// @decomp va=0x14100b5b0 symbol=BeginDischarge_14100B5B0 status=cleaned name=BeginDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginDischarge_14100B5B0(Weapon* self)
{
    if (!self->callbacks[13])
        return false;
    int amount = Invoke(self);
    if (amount < 0)
    {
        Warning_1408DDB70("SustainedDischargeBegin callback returned a negative value %i.\n", amount);
        return false;
    }
    if (!amount)
    {
        byte& flag = self->Field<byte>(0x1294);
        if (self->Field<byte>(0x1961) && flag != 1)
        {
            using Change = void (*)(void*, byte*);
            auto* field = &self->Field<Change*>(0x1258);
            (*field)[0](field, &flag);
            flag = 1;
        }
        return false;
    }
    if (amount > 0)
    {
        if (self->Field<int>(0x1ac8) > 0)
        {
            Consume_14101CD40(self, amount);
            if (unsigned(self->Field<int>(0x2750)) - 1 <= 4)
                ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
        }
        else
            ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
    }
    return true;
}
}
} // namespace src_m5

// --- Merged from zqwc_operators.cpp ---
namespace src_m6 {
// Registers weapon operator descriptors with the global weapon operator manager.

namespace ParticleOperatorRegistry
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool alignRemainder>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (alignRemainder)
            {
                nAllocationCount = nGrowSize - (nNewSize - 1) % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nNewSize - 1, &result);
            }
            else
            {
                nAllocationCount = nNewSize - 1;
                nAllocationCount -= nAllocationCount % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool alignRemainder>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<alignRemainder>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        auto* memory = &m_pMemory;
        m_nAllocCount = nNew;
        if (*memory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(*memory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool alignRemainder>
    FORCEINLINE void Append(T value)
    {
        int index = m_nSize;
        s64 required = index + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        m_pMemory[index] = value;
    }
};

struct Operator;
struct Manager
{
    byte pad[0xe0];
    CUtlVector<Operator*> operators;
};
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" Operator g_Operator_141F10798;
extern "C" Operator g_Operator_141F10718;
extern "C" Operator g_Operator_141F0BFC8;
extern "C" Operator g_Operator_141F111E8;
extern "C" Operator g_Operator_141F11168;
extern "C" Operator g_Operator_141F0EDB8;

// @decomp va=0x140aaba80 symbol=RegisterOperators_140AABA80 status=cleaned name=RegisterOperators subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterOperators_140AABA80()
{
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F10798);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F10718);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F0BFC8);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F111E8);
    g_Manager_14D4E6D68->operators.Append<false>(&g_Operator_141F11168);
    g_Manager_14D4E6D68->operators.Append<false>(&g_Operator_141F0EDB8);
}
}
} // namespace src_m6

// --- Merged from zqwc_reload_definitions.cpp ---
namespace src_m7 {
// Server record reset helper.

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
} // namespace src_m7
