// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include "game/shared/script_class_registration.h"

// --- Merged from zq2c_screen_enumerator.cpp ---
namespace src_m0 {
namespace
{
struct ClientEntity;
struct EntityHandle { uint32_t value; };

struct EntityHandleSlot
{
    char pad00[8];
    EntityHandle handle;
};

struct ClientEntityInterface
{
    struct Methods
    {
        void* pad00[6];
        ClientEntity* (*GetEntity)(ClientEntityInterface*);
    }* methods;
};

struct EntityList
{
    struct Methods
    {
        void* pad00[3];
        ClientEntityInterface* (*Resolve)(EntityList*, const EntityHandle*);
    }* methods;
};

struct Screen
{
    char pad00[8];
    EntityHandle handle;
};

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct ScreenEnumerator
{
    void* methods;
    EntityHandle* handles;
    long long capacity;
    long long growSize;
    int count;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 8;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        EntityHandle* data = handles;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = handles;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            handles = static_cast<EntityHandle*>(allocator->Reallocate(data, newCapacity * sizeof(*handles)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*handles);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            handles = static_cast<EntityHandle*>(allocator->Allocate(bytes));
        }
    }
};

extern "C" EntityList g_EntityList_1421B3FA8;
extern "C" char g_EntityType_142888A58;
extern "C" char g_ScreenType_14288A9D0;
extern "C" Screen* RuntimeCast_14119FA5C(ClientEntity*, int, const void*, const void*, int);

}

// @decomp va=0x1406e4630 symbol=EnumVGuiScreenEntity_1406E4630 status=cleaned name=CVGuiScreenEnumerator::EnumEntity subsys=client_entities
extern "C" int EnumVGuiScreenEntity_1406E4630(ScreenEnumerator* self, EntityHandleSlot* slot)
{
    EntityHandle handle = slot->handle;
    auto* interface = g_EntityList_1421B3FA8.methods->Resolve(&g_EntityList_1421B3FA8, &handle);
    if (interface)
    {
        auto* entity = interface->methods->GetEntity(interface);
        if (entity)
        {
            auto* screen = RuntimeCast_14119FA5C(entity, 0, &g_EntityType_142888A58, &g_ScreenType_14288A9D0, 0);
            if (screen)
            {
                const int index = self->count;
                self->EnsureCapacity(index + 1);
                ++self->count;
                const uintptr_t offset = static_cast<int64_t>(index) << 2;
                auto* entry = reinterpret_cast<EntityHandle*>(offset + reinterpret_cast<uintptr_t>(self->handles));
                entry->value = 0xffffffff;
                u64 address;
                _addcarry_u64(0, offset, u64(self->handles), &address);
                auto* assigned = reinterpret_cast<EntityHandle*>(address);
                *assigned = screen->handle;
            }
        }
    }

    // Keep the enumerator live through the common exit.
    u64 enumeratorAddress;
    _addcarry_u64(0, u64(self), 0, &enumeratorAddress);
    return 0;
}
} // namespace src_m0

// --- Merged from zq2c_tasklist.cpp ---
namespace src_m1 {
namespace
{
using namespace ScriptClasses;

extern "C" Descriptor g_Class_142327830;
extern "C" Descriptor g_Class_141F30CF0;
extern "C" bool g_Registered_16A2DFD10;

extern "C" int Append_140697E40(Entry**);
extern "C" void Reserve_140317430(void**, s64);
extern "C" void Grow_1401E9C50(void**, s64);
extern "C" void Method_14070D010();
extern "C" void Method_1408FDE30();
extern "C" void Method_1408FDD70();
extern "C" void Method_1408FDCB0();
extern "C" void Method_1408FDBF0();
extern "C" void Method_1408FDB30();
extern "C" void Method_1408FDA70();
extern "C" void Method_1408FD9B0();
extern "C" void Method_1408FD8F0();
extern "C" void Method_1408FD870();
extern "C" void Method_1408FD7D0();

static DECOMP_FORCEINLINE void InitializeEntry(Entry& initial)
{
    initial.storage = nullptr;
    initial.capacity = 0;
    initial.growSize = 0;
    initial.count = 0;
    initial.native = nullptr;
    initial.help = nullptr;
    initial.returnType = nullptr;
    initial.params = nullptr;
    initial.flags = 1;
    initial.optional = false;
    initial.type = 33;
    initial.signature = nullptr;
    initial.code = 0;
}

template<bool Alternate = false, bool Task = false>
static DECOMP_FORCEINLINE int Append()
{
    Descriptor& desc = g_Class_142327830;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            if (Alternate)
            {
                capacity = required - 1;
                capacity -= capacity % grow;
                _addcarry_u64(0, capacity, grow, &result);
            }
            else
            {
                capacity = grow - (required - 1) % grow;
                _addcarry_u64(0, capacity, required - 1, &result);
            }
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 1;
            if (capacity < required)
            {
                do { capacity *= 2; } while (capacity < required);
                _ReadWriteBarrier();
            }
        }

        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        desc.capacity = capacity;
        if (desc.entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Realloc(desc.entries, desc.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = desc.capacity * sizeof(Entry);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
        }
    }

    ++desc.count;
    if (Task)
    {
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        u64 offset = s64(index) * sizeof(Entry);
        _addcarry_u64(0, 0, offset, &offset);
        InitializeEntry(*reinterpret_cast<Entry*>(offset + storage));
    }
    else
    {
        u64 offset = s64(index) * sizeof(Entry);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        InitializeEntry(*reinterpret_cast<Entry*>(offset + storage));
    }
    return index;
}

static DECOMP_FORCEINLINE void AddParameter(Entry& binding, int type)
{
    int index = binding.count;
    s64 growth = s64(index + 1) - binding.capacity;
    if (growth > 0)
        Grow_1401E9C50(&binding.storage, growth);
    ++binding.count;
    static_cast<int*>(binding.storage)[index] = type;
}

static DECOMP_FORCEINLINE void AddTypedParameter(Entry& binding, int type)
{
    int index = binding.count;
    s64 growth = s64(index + 1) - binding.capacity;
    int count = index;
    if (growth > 0)
    {
        Grow_1401E9C50(&binding.storage, growth);
        count = binding.count;
    }
    binding.count = count + 1;
    static_cast<int*>(binding.storage)[index] = type;
}

}

// @decomp va=0x140878d20 symbol=RegisterPlayerTasklist_140878D20 status=cleaned name=RegisterPlayerTasklist subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterPlayerTasklist_140878D20()
{
    if (g_Registered_16A2DFD10)
        return;
    g_Registered_16A2DFD10 = true;
    Descriptor& desc = g_Class_142327830;
    desc.description = "Player Tasklist";
    desc.name = "C_PlayerTasklist";
    desc.native = "C_PlayerTasklist";
    desc.parent = &g_Class_141F30CF0;
    desc.next = nullptr;

    {
        int index = Append();
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        Entry& binding = reinterpret_cast<Entry*>(storage)[index];
        binding.help = "";
        binding.name = "GetTasklistCustomInt";
        binding.native = "GetTasklistCustomInt";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "";
        binding.paramCount = 0;
        binding.type = 5;
        binding.callback = reinterpret_cast<void*>(Method_14070D010);
    }

    {
        int index = Append();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistStatus";
        binding.native = "GetTasklistStatus";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDE30);
    }

    {
        int index = Append();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistType";
        binding.native = "GetTasklistType";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDD70);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistCountGoal";
        binding.native = "GetTasklistCountGoal";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDCB0);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistCountNow";
        binding.native = "GetTasklistCountNow";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDBF0);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistFlags";
        binding.native = "GetTasklistFlags";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDB30);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "float";
        binding.params = "int index";
        binding.name = "GetTasklistGameTime";
        binding.native = "GetTasklistGameTime";
        binding.paramCount = 0;
        binding.type = 1;
        binding.growSize = 1;
        Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&binding))));
        Reserve_140317430(&binding.storage, 1);
        AddTypedParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDA70);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistInt";
        binding.native = "GetTasklistInt";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&binding))));
        Reserve_140317430(&binding.storage, 1);
        AddTypedParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD9B0);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "float";
        binding.params = "int index";
        binding.name = "GetTasklistFloat";
        binding.native = "GetTasklistFloat";
        binding.paramCount = 0;
        binding.type = 1;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD8F0);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.returnType = "entity";
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.params = "int index";
        binding.name = "GetTasklistEntity";
        binding.native = "GetTasklistEntity";
        binding.paramCount = 0;
        binding.type = 0xd;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD870);
    }

    {
        int index = Append_140697E40(&desc.entries);
        Entry& binding = desc.entries[index];
        binding.returnType = "string";
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.params = "int index";
        binding.name = "GetTasklistString";
        binding.native = "GetTasklistString";
        binding.paramCount = 0;
        binding.type = 0x22;
        binding.growSize = 1;
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(&binding), &storage);
        Entry& entry = *reinterpret_cast<Entry*>(storage);
        Reserve_140317430(&binding.storage, 1);
        AddParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD7D0);
    }
}
} // namespace src_m1

// --- Merged from zq2c_titan_soul.cpp ---
namespace src_m2 {
namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        u64 difference;
        _subborrow_u64(0, s64(elem + 1), m_Memory.m_nAllocationCount, &difference);
        s64 need = difference;
        if (need > 0)
            m_Memory.EnsureCapacity(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

struct TimedStatusEffect
{
    void** methods;
    byte reserved[16];
};
struct EndlessStatusEffect
{
    void** methods;
    byte reserved[8];
};

struct TitanSoul
{
    void** methods;
    byte reserved08[8];
    void** renderMethods;
    void** networkMethods;
    void** thinkMethods;
    void** modelMethods;
    byte reserved30[0x518 - 0x30];
    const char* className;
    byte reserved520[0xa00 - 0x520];
    u32 handles[3];
    byte reservedA0C[4];
    TimedStatusEffect activeTimed[10];
    EndlessStatusEffect activeEndless[10];
    byte reservedBA0[0x28];
    TimedStatusEffect cachedTimed[10];
    EndlessStatusEffect cachedEndless[10];
    void* data;
    void* auxiliary;
    byte reservedD68[0x12];
    bool initialized;
};

struct PoolNode
{
    uint16 left, right, parent, color;
    const char* text;
};

struct Pool
{
    void* less;
    PoolNode* nodes;
    s64 capacity;
    s64 growth;
    uint16 root, count, free, last;
};

extern "C" void ConstructClientEntity_1406161B0(TitanSoul*);
extern "C" void* g_TitanSoulMethods_1413E8AC8[];
extern "C" void* g_RenderMethods_1413D74D0[];
extern "C" void* g_NetworkMethods_1413CA7F0[];
extern "C" void* g_ThinkMethods_1413D7140[];
extern "C" void* g_ModelMethods_1413CDFC0[];
extern "C" void* g_TimedMethods_1413EA298[];
extern "C" void* g_EndlessMethods_1413CC180[];
extern "C" RecordVector<sizeof(TitanSoul*)> g_TitanSouls_1647D8BA8;
extern "C" Pool g_EntityNameTree_1647CCF48;
struct EntityNamePool;
extern "C" EntityNamePool g_EntityNamePool_1647CCF48;
// The name tree is the first member of the entity string pool.
#pragma comment(linker, "/alternatename:g_EntityNameTree_1647CCF48=g_EntityNamePool_1647CCF48")
extern "C" uint16 Find_140480FF0(Pool*, const char* const&);
extern "C" PoolNode* TreeLinks_140481D30(Pool*, uint16);
extern "C" const char* Intern_14047BDA0(EntityNamePool*, const char*);

}

// @decomp va=0x1405e0510 symbol=ConstructTitanSoul status=cleaned name=C_TitanSoul::C_TitanSoul subsys=client_entities
extern "C" DECOMP_NOINLINE void* ConstructTitanSoul(void* memory)
{
    auto* soul = static_cast<TitanSoul*>(memory);
    ConstructClientEntity_1406161B0(soul);
    soul->methods = g_TitanSoulMethods_1413E8AC8;
    soul->renderMethods = g_RenderMethods_1413D74D0;
    soul->networkMethods = g_NetworkMethods_1413CA7F0;
    soul->thinkMethods = g_ThinkMethods_1413D7140;
    soul->modelMethods = g_ModelMethods_1413CDFC0;
    soul->handles[0] = 0xffffffffu;
    soul->handles[1] = 0xffffffffu;
    soul->handles[2] = 0xffffffffu;
    soul->activeTimed[0].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[1].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[2].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[3].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[4].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[5].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[6].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[7].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[8].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[9].methods = g_TimedMethods_1413EA298;
    soul->activeEndless[0].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[1].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[2].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[3].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[4].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[5].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[6].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[7].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[8].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[9].methods = g_EndlessMethods_1413CC180;
    soul->cachedTimed[0].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[1].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[2].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[3].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[4].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[5].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[6].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[7].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[8].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[9].methods = g_TimedMethods_1413EA298;
    soul->cachedEndless[0].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[1].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[2].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[3].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[4].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[5].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[6].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[7].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[8].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[9].methods = g_EndlessMethods_1413CC180;
    soul->initialized = true;

    *reinterpret_cast<TitanSoul**>(g_TitanSouls_1647D8BA8.AddToTail()) = soul;
    const char* const name = "titan_soul";
    Pool& pool = g_EntityNameTree_1647CCF48;
    uint16 index = Find_140480FF0(&pool, name);
    const char* interned = nullptr;
    if (index < uint16(pool.capacity) && index <= pool.last && TreeLinks_140481D30(&pool, index)->left != index)
    {
        interned = pool.nodes[index].text;
    }
    if (!interned)
    {
        interned = Intern_14047BDA0(&g_EntityNamePool_1647CCF48, "titan_soul");
    }

    soul->className = interned;
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    _ReadWriteBarrier();
    soul->data = (void*)zero;
    soul->auxiliary = (void*)zero;
    return soul;
}
} // namespace src_m2
