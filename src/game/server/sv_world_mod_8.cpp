// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqsw_gibmanager.cpp ---
namespace src_m0 {
// Server world: destroys and frees a CGameGibManager entity.

// ---------------------------------------------------------------------------
// Trigger cleanup
// ---------------------------------------------------------------------------

struct IMemAllocTrigger
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocTrigger* g_pMemAlloc_14D40B538;
extern "C" IMemAllocTrigger* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocTrigger* GetMemAllocTrigger()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemTrigger
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};


extern "C" void DestroyEntity_140CE49C0(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

extern "C" void ClearGibs_140C8DB80(void*);
extern "C" byte methods_1414F0D70[];
extern "C" byte* g_GibManager_14D4EA688;

// @decomp va=0x140c0e2d0 symbol=DeleteGibManager_140C0E2D0 status=cleaned name=CGameGibManager::vfunc_1 subsys=server_and_world
extern "C" void* DeleteGibManager_140C0E2D0(byte* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = methods_1414F0D70;
    g_GibManager_14D4EA688 = g_GibManager_14D4EA688 == self ? nullptr : g_GibManager_14D4EA688;
    auto* gibs = reinterpret_cast<UtlMemTrigger<byte>*>(self + 0xb10);
    ClearGibs_140C8DB80(gibs);
    gibs->Purge();
    DestroyEntity_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAllocTrigger()->Free(self);
        else
            FreeSized_1401B3280(self, 0xb50);
    }
    return self;
}
} // namespace src_m0

// --- Merged from zqsw_header.cpp ---
namespace src_m1 {
// Construct the PIN telemetry header once per session.

namespace Header
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

using namespace ScriptBinding;
struct Buffer
{
    char* memory;
    s64 capacity;
    s64 growth;
    s64 size;
    Buffer()
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (growth >= 0 && memory)
            GetMemAlloc()->Free(memory);
    }
};
struct Setting { byte pad[0x6c]; int enabled; };
static int created_169509718;
extern "C" Setting* option_1423947C8;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Serialize_1408F0900(VM*, Buffer*, int);
extern "C" void Log_140C804E0(VM*, Buffer*, int);
extern "C" void Grow_1401C8320(Buffer*, s64);
extern "C" void SetHeader_1402730D0(int, int, int, const char*);

// The binding expects numeric VM arguments.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}
}
using namespace Header;

// @decomp va=0x140c685d0 symbol=CreateHeader_140C685D0 status=cleaned name=Telemetry_CreatePINHeader subsys=server_and_world
extern "C" DECOMP_NOINLINE int CreateHeader_140C685D0(VM* vm)
{
    if (created_169509718)
    {
        Error_1408DDB70("Already created PIN telemetry header");
        return 0;
    }
    created_169509718 = 1;
    int a = ReadInt(vm->args[1]);
    int b = ReadInt(vm->args[2]);
    Buffer data;
    Serialize_1408F0900(vm, &data, 0);
    if (option_1423947C8->enabled)
    {
        Buffer info;
        Log_140C804E0(vm, &info, 0);
    }
    if (!data.size)
    {
        data.size = 1;
        if (data.capacity < 1)
        {
            Grow_1401C8320(&data, 1 - data.capacity);
            if (data.capacity < 1)
                data.size = data.capacity;
        }
        data.memory[0] = 0;
    }
    SetHeader_1402730D0(1, a, b, data.memory);
    return 0;
}
} // namespace src_m1

// --- Merged from zqsw_impact.cpp ---
namespace src_m2 {
// Append a record and keep the highest value seen for each active target.

namespace ImpactRecords
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail(void (*Init)(byte*))
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        T* p = &m_Memory.m_pMemory[elem];
        ++m_Size;
        Init(p->data);
        return elem;
    }
};

struct Target
{
    struct Methods { void* pad[7]; bool (*Valid)(Target*); }* methods;
};
struct Source
{
    struct Physics
    {
        struct Methods { void* pad[26]; float (*Strength)(Physics*); }* methods;
    };
    byte pad[0x230];
    u32 flags;
    byte gap[0x3b8 - 0x234];
    Physics* physics;
};
struct Record
{
    Source* source;
    Target* target;
    byte data[128];
    bool active;
};
struct Summary { byte pad[24]; Target* target; float strength; };
struct Owner { byte pad[0x110]; CUtlVector<Record> records; CUtlVector<Summary> summaries; };
extern "C" void Init_140C37840(byte*);
extern "C" void Copy_140D2A440(byte*, const void*);
extern "C" int Add_140D7A8A0(Owner*, Target*, float, const void*, const void*, bool);
}
using namespace ImpactRecords;

// @decomp va=0x140d7a600 symbol=AddRecord_140D7A600 status=cleaned name=PhysicsImpact_AddRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddRecord_140D7A600(Owner* self, Source* source, const void* data, Target* target, bool active, const void* a, const void* b)
{
    byte skip = (byte)source->flags;
    self = (Owner*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self));
    if (skip & 1)
        return;
    int index = self->records.AddToTail(Init_140C37840);
    Record& item = self->records.m_Memory.m_pMemory[index];
    item.source = source;
    Copy_140D2A440(item.data, data);
    item.active = active;
    item.target = target;
    if (target && target->methods->Valid(target))
    {
        if (item.active)
        {
            float strength = source->physics->methods->Strength(source->physics);
            int i = self->summaries.m_Size - 1;
            for (; i >= 0; --i)
                if (self->summaries.m_Memory.m_pMemory[i].target == target)
                    goto found;
        missing:
            Add_140D7A8A0(self, target, strength, a, b, true);
            return;
        found:
            if (i < 0)
                goto missing;
            if (strength > self->summaries.m_Memory.m_pMemory[i].strength)
                self->summaries.m_Memory.m_pMemory[i].strength = strength;
        }
    }
    else
        item.active = false;
}
} // namespace src_m2

// --- Merged from zqsw_initializers.cpp ---
namespace src_m3 {
// Server: small entity/subsystem initialization helpers.

namespace ServerInit
{
#pragma pack(push, 4)
extern const void* g_vtable_1415653B0[];
struct Object_140DB7CD0
{
    const void** vtable;
    u64 field_8;
    u64 field_10;
    u64 field_18;
    u32 field_20;
    u64 field_24;
    u64 field_2c;
    u64 field_34;
    u64 field_3c;
    u64 field_44;
    u64 field_4c;
    u64 field_54;
};
extern const void* g_vtable_141547B70[];
struct Object_140DB7BF0
{
    const void** vtable;
    u32 field_8;
    u64 field_c;
    byte pad_14[8];
    u64 field_1c;
    u64 field_24;
    u64 field_2c;
    u64 field_34;
    u64 field_3c;
    u64 field_44;
    u64 field_4c;
    u64 field_54;
    u32 field_5c;
};
extern const void* g_vtable_14153CE50[];
struct Object_140DB7C30
{
    const void** vtable;
    u32 field_8;
    u64 field_c;
    byte pad_14[60];
    u64 field_50;
    u64 field_58;
    u32 field_60;
    u64 field_64;
    byte pad_6c[4];
    u64 field_70;
    u32 field_78;
};
extern const void* g_vtable_141540168[];
struct Object_140DB7D70
{
    const void** vtable;
    u32 field_8;
    u32 field_c;
    u64 field_10;
    u64 field_18;
    u32 field_20;
};
#pragma pack(pop)
}
using namespace ServerInit;

// @decomp va=0x140db7cd0 symbol=Init_140DB7CD0 status=cleaned name=Init_DB7CD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Object_140DB7CD0* Init_140DB7CD0(Object_140DB7CD0* self)
{
    self->vtable = g_vtable_1415653B0;
    self->field_8 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_24 = 0;
    self->field_20 = 0;
    self->field_2c = 0;
    self->field_34 = 0;
    self->field_3c = 0;
    self->field_44 = 0;
    self->field_4c = 0;
    self->field_54 = 0;
    return self;
}

// @decomp va=0x140db7bf0 symbol=Init_140DB7BF0 status=cleaned name=Init_DB7BF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Object_140DB7BF0* Init_140DB7BF0(Object_140DB7BF0* self)
{
    self->vtable = g_vtable_141547B70;
    self->field_c = 0;
    self->field_8 = 0;
    self->field_1c = 0;
    self->field_24 = 0;
    self->field_2c = 0;
    self->field_34 = 0;
    self->field_3c = 0;
    self->field_44 = 0;
    self->field_4c = 0;
    self->field_54 = 0;
    self->field_5c = 0;
    return self;
}

// @decomp va=0x140db7c30 symbol=Init_140DB7C30 status=cleaned name=Init_DB7C30 subsys=server_and_world
extern "C" DECOMP_NOINLINE volatile Object_140DB7C30* Init_140DB7C30(volatile Object_140DB7C30* self)
{
    self->vtable = g_vtable_14153CE50;
    self->field_c = 0;
    self->field_8 = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_60 = 0;
    self->field_64 = -1;
    self->field_70 = 0;
    self->field_78 = 0;
    return self;
}

// @decomp va=0x140db7d70 symbol=Init_140DB7D70 status=cleaned name=Init_DB7D70 subsys=server_and_world
extern "C" DECOMP_NOINLINE volatile Object_140DB7D70* Init_140DB7D70(volatile Object_140DB7D70* self)
{
    self->vtable = g_vtable_141540168;
    self->field_8 = -1;
    self->field_10 = 0;
    self->field_c = 0;
    self->field_18 = 0;
    self->field_20 = 0;
    return self;
}
} // namespace src_m3

// --- Merged from zqsw_invoke_callback.cpp ---
namespace src_m4 {
namespace
{
struct ServerEntity;

struct ScriptArgument
{
    union
    {
        void* instance;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void* g_Callback_141729268;
extern "C" void* GetScriptInstance_140B5EB70(ServerEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x140cc6670 symbol=InvokeEntityCallback_140CC6670 status=cleaned name=InvokeEntityCallback subsys=server_and_world
extern "C" DECOMP_NOINLINE void InvokeEntityCallback_140CC6670(ServerEntity* entity, const char* reason)
{
    void* callback = g_Callback_141729268;
    if (!callback)
        return;

    ScriptArgument reasonArgument;
    reasonArgument.flags = 0;
    reasonArgument.type = 0x22;
    reasonArgument.string = reason;

    ScriptArgument parameters[2];
    void* instance = entity ? GetScriptInstance_140B5EB70(entity) : nullptr;
    parameters[0].flags = 0;
    parameters[0].type = 0x23;
    parameters[1] = reasonArgument;
    parameters[0].instance = instance;
    CallScript_141055BF0(g_ServerVM_14D4EA680, callback, parameters, 2, nullptr, nullptr);
}
} // namespace src_m4

// --- Merged from zqsw_matchphase.cpp ---
namespace src_m5 {
// Server world: sets the active match phase and validates team round counts.

struct MatchHost
{
    struct Methods
    {
        void* pad[144];
        void (*SetPhase)(MatchHost*, int, int, int, int, int, int, int, int, int);
    }* methods;
};
extern "C" MatchHost* g_Host_14D4EC388;
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x140e48070 symbol=SetMatchPhase_140E48070 status=cleaned name=SetMatchPhase subsys=server_and_world
extern "C" void SetMatchPhase_140E48070(int index, int phase, int imc, int militia, int a, int b, int c, int d, int e)
{
    if ((unsigned)index <= 4)
    {
        if ((unsigned)imc > 255)
            Warning_1408DDB70("Invalid roundsIMC %i", imc);
        if ((unsigned)militia > 255)
            Warning_1408DDB70("Invalid roundsMilitia %i", militia);
        g_Host_14D4EC388->methods->SetPhase(g_Host_14D4EC388, index, phase, imc, militia, a, b, c, d, e);
    }
    else
        Warning_1408DDB70("Invalid index given for match phase: %d.\n", index);
}
} // namespace src_m5

// --- Merged from zqsw_neighbors.cpp ---
namespace src_m6 {
// Check whether two eligible entities are within the requested radius.

namespace Nearby
{
struct Vector { float x,y,z; };
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x450-0x234];
    Vector origin;
    byte gap2[0x499-0x45c];
    bool inactive;
    byte gap3[0x594-0x49a];
    int team;
};
struct Team
{
    struct Methods {
        void* pad[0x8e8/8];
        int (*Count)(Team*);
        Entity* (*At)(Team*, int);
    }* methods;
};
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" Entity** entities_1657894A8;
extern "C" int count_1657894C0;
extern "C" Team** teams_165C56460;
extern "C" int teamCount_165C56478;

static FORCEINLINE const Vector& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return entity->origin;
}

static FORCEINLINE float DistanceSquared(const Vector& a, const Vector& b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x*x + y*y + z*z;
}
}
using namespace Nearby;

// @decomp va=0x140cb6100 symbol=HasNeighbors_140CB6100 status=cleaned name=Entity_HasFriendlyNeighbors subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasNeighbors_140CB6100(Entity* self, void*, float radius)
{
    float limit = radius * radius;
    const Vector& center = Origin(self);
    int team = self->team;
    int n = count_1657894C0;
    Entity** list = n > 0 ? entities_1657894A8 : nullptr;
    int hits = 0;
    for (int i = 0; i < n; ++i)
    {
        Entity* e = list[i];
        if (self == e || !Friendly_140BB6A40(e->team, team) || e->inactive)
            continue;
        if (DistanceSquared(Origin(e), center) < limit)
            ++hits;
        if (hits == 2)
            return true;
    }
    int index = self->team;
    Team* group = index >= 0 && index < teamCount_165C56478 ? teams_165C56460[index] : nullptr;
    if (group)
    {
        int size = group->methods->Count(group);
        for (int j = 0; j < size; ++j)
        {
            Entity* member = group->methods->At(group, j);
            if (!member->inactive && limit > DistanceSquared(Origin(member), center))
                ++hits;
            if (hits == 2)
                return true;
        }
    }
    return false;
}
} // namespace src_m6

// --- Merged from zqsw_npcquery.cpp ---
namespace src_m7 {
// Filter the entity array by class, team relationship, and radius.

namespace NpcQuery
{
using namespace ScriptBinding;
extern "C" byte names_1657893A8[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" bool Hostile_140BB6920(int, int);
extern "C" void CalcAbsPosition_140D00790(byte*);
extern "C" byte** npcs_1427D1440;
extern "C" int count_1427D1458;

// The binding signature requires numeric arguments for team filters and radius.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return result;
}
}
using namespace NpcQuery;

// @decomp va=0x140c5d3e0 symbol=NpcQuery_140C5D3E0 status=cleaned name=NpcQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int NpcQuery_140C5D3E0(VM* vm)
{
    const char* name = nullptr;
    Name(vm, 1, name);
    int team = ReadInt(vm->args[2]);
    int hostile = ReadInt(vm->args[3]);
    const float* center = vm->args[4].type == 0x40000 ? &vm->args[4].tagLane + 1 : nullptr;
    float radius = ReadFloat(vm->args[5]);
    float limit = radius * radius;
    NewArray_141062040(vm, 0);
    byte** cursor = count_1427D1458 != 0 ? npcs_1427D1440 : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1657893A8, name);
    if (!key || !*key)
        return 1;
    for (int i = 0; i < count_1427D1458; ++i, ++cursor)
    {
        byte* entity = *cursor;

        int current = *reinterpret_cast<int*>(entity + 0x594);
        if (team > -1 && team != current)
            continue;
        if (hostile > -1 && !Hostile_140BB6920(hostile, current))
            continue;
        if (match && key != *reinterpret_cast<const char**>(entity + 0x78))
            continue;
        if (radius > 0.f)
        {
            if (u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
                CalcAbsPosition_140D00790(entity);
            const float* origin = reinterpret_cast<float*>(entity + 0x450);
            float x = origin[0] - center[0];
            float y = origin[1] - center[1];
            float z = origin[2] - center[2];
            if (x*x + y*y + z*z > limit)
                continue;
        }
        Value* instance = GetInstance_140B5EB70(entity);
        if (!instance)
            continue;
        Value value = *instance;
        RefCounted* object = value.object;
        u32 refs = value.type & 0x08000000;
        if (refs)
            ++object->refs;
        const u32 index = vm->top++;
        Value* slot = vm->stack + index;
        if (refs)
            ++object->refs;
        ReplaceSlot(*slot, value);
        if (refs && !--object->refs)
            object->Release();
        Append_1410621F0(vm, -2);
    }
    return 1;
}
} // namespace src_m7

// --- Merged from zqsw_object_caps.cpp ---
namespace src_m8 {
// Server entity capabilities and parent inheritance.
namespace ServerObjectCaps
{
struct Entity
{
    void** methods;
    char pad[0xde - 8];
    short model;
    char pad2[0x310 - 0xe0];
    unsigned parent;
    char pad3[0x5b4 - 0x314];
    unsigned flags;
    char gap[0x624 - 0x5b8];
    int toggle;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[36]; };
extern "C" bool Check_140BEEF90(Entity*, float, float);
extern Models* models_14D4EC360;
extern Entry entries_14241F1A8[];

static __forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = entries_14241F1A8[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static __forceinline unsigned ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(Models*, int);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = unsigned (*)(Entity*);

    int modelIndex = self->model;
    unsigned caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = reinterpret_cast<GetModel>(models_14D4EC360->methods[1])(models_14D4EC360, modelIndex);
    bool brush = model && reinterpret_cast<ModelType>(models_14D4EC360->methods[12])(models_14D4EC360, model) == 1;
    if (!brush)
        caps |= 0x80;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[93])(self))
    {
        unsigned inherited = reinterpret_cast<GetCaps>(parent->methods[32])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[93])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}
using namespace ServerObjectCaps;

// @decomp va=0x140cf87f0 symbol=ObjectCaps_140CF87F0 status=cleaned name=ObjectCaps_CF87F0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140CF87F0(Entity* self)
{
    return ObjectCaps(self);
}

// @decomp va=0x140d2abe0 symbol=ObjectCaps_140D2ABE0 status=cleaned name=ObjectCaps_D2ABE0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D2ABE0(Entity* self)
{
    return (ObjectCaps(self) & ~0x80u) | 0x80000001u;
}

// @decomp va=0x140d8d630 symbol=ObjectCaps_140D8D630 status=cleaned name=ObjectCaps_D8D630 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8D630(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if (Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}

// @decomp va=0x140d8b650 symbol=ObjectCaps_140D8B650 status=cleaned name=ObjectCaps_D8B650 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8B650(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if ((static_cast<unsigned char>(self->flags >> 13) & 1) && Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}
} // namespace src_m8

// --- Merged from zqsw_optic.cpp ---
namespace src_m9 {
// Server world: parses OpticAppearances KeyValues definitions.

namespace OpticAppearances
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetName(int);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    byte reserved[0x24];
    byte type, flags;
    u16 nameHigh;
    Key* peer;
    Key* child;

    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((nameHigh << 8) | nameLow);
    }
};

struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Weapon
{
    byte pad[6];
    char name[0x45a0 - 6];
    unsigned count;
    Appearance appearances[32];
};
static_assert(sizeof(Appearance) == 0x498, "Optic appearance layout");

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" s64 GetInteger_140474960(Key*, const char*);
extern "C" char* Find_14119E548(char*, const char*);
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}
using namespace OpticAppearances;

// @decomp va=0x140c77b90 symbol=ParseOpticAppearances_140C77B90 status=cleaned name=ParseOpticAppearances subsys=server_and_world
extern "C" void ParseOpticAppearances_140C77B90(Weapon* weapon, Key* root)
{
    Key* section = FindKey_1404744E0(root, "OpticAppearances", false);
    if (!section)
        return;

    weapon->count = 0;
    for (Key* key = section->child; key; key = key->peer)
    {
        if (weapon->count >= 32)
        {
            Warning_1408DDB70("\nParsing weapon info for: %s;\n Too many optic appearances. Max is %d.", weapon->name, 32);
            break;
        }
        Appearance& optic = weapon->appearances[weapon->count++];
        strcpy(optic.name, key->Name());
        const char* ui = GetString_140474AE0(key, "uidatas", "");
        int n;
        if (ui && *ui)
        {
            char buffer[256];
            strcpy(buffer, ui);
            char* word = buffer;
            int parsed = 0;
            while (word && *word)
            {
                char* end = Find_14119E548(word, " ");
                if (end)
                    *end = 0;
                if (*word)
                    strcpy(optic.uiData[parsed++], word);
                if (!end)
                    break;
                while (end[1] == ' ')
                    ++end;
                *end = 0;
                word = end + 1;
            }
            n = parsed;
        }
        else
            n = 0;
        optic.uiCount = n;
        optic.count = 0;
        for (Key* group = key->child; group; group = group->peer)
        {
            if (Compare_1411C3A50(group->Name(), "bodygroups"))
                continue;
            for (Key* part = group->child; part; part = part->peer)
            {
                const char* name = part->Name();
                s64 index = 0;
                if (part->type == 2)
                    index = GetInteger_140474960(part, nullptr);
                else
                    Warning_1408DDB70("\nParsing weapon info for: %s;\n Value for bodygroup index should be an int. Using 0 as default.", weapon->name);
                optic.indices[optic.count] = int(index);
                strcpy(optic.bodygroups[optic.count++], name);
            }
        }
    }
}
} // namespace src_m9

// --- Merged from zqsw_outputs.cpp ---
namespace src_m10 {
// Server world: releases script references and tears down an entity output record.

struct OutputAction
{
    union { OutputAction* freeNext; int type; };
    byte pad[0x20];
    int script;
    byte data[0x1c];
    OutputAction* next;
};
struct EntityOutput
{
    void* methods;
    byte pad[0x18];
    OutputAction* first;
};
extern "C" byte methods_1414DB3D0[];
extern "C" byte* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, void*);
extern "C" int g_Used_1423A43FC;
extern "C" OutputAction* g_Free_1423A4410;

// @decomp va=0x140d0d0c0 symbol=DestroyOutput_140D0D0C0 status=cleaned name=DestroyOutput subsys=server_and_world
extern "C" void DestroyOutput_140D0D0C0(EntityOutput* self)
{
    self->methods = methods_1414DB3D0;
    OutputAction* action = self->first;
    while (action)
    {
        OutputAction* next = action->next;
        if (action->type == 1 && action->script & 0x8000000)
        {
            byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
            Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, &action->script);
        }
        --g_Used_1423A43FC;
        action->freeNext = g_Free_1423A4410;
        g_Free_1423A4410 = action;
        action = next;
    }
}
} // namespace src_m10

// --- Merged from zqsw_pair_140c8e7d0.cpp ---
namespace src_m11 {
namespace
{
using Index = unsigned short;
struct Pair
{
    void* key;
    void* value;
};

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};

extern "C" Links& GetLinks_140C8E7D0(Tree*, Index);
}

// @decomp va=0x140c7bb30 symbol=FindPair_140C7BB30 status=cleaned name=FindPair subsys=server_and_world
extern "C" __declspec(noinline) Index FindPair_140C7BB30(Tree* tree, void* const& key)
{
    Pair probe;
    probe.key = key;
    Index i = tree->root;
    while (i != 0xffff)
    {
        if (tree->less(probe, tree->nodes[i].data))
            i = GetLinks_140C8E7D0(tree, i).left;
        else if (tree->less(tree->nodes[i].data, probe))
            i = GetLinks_140C8E7D0(tree, i).right;
        else
            break;
    }
    return i;
}
} // namespace src_m11
