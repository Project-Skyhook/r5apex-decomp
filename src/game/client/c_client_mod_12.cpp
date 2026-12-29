// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include "vscript/script_instance.h"

// --- Merged from zqce_RegisteredEntity.cpp ---
namespace src_m0 {
// Client entities: allocates and initializes a registered client entity instance.

namespace ClientEntityFactory
{
struct RegisteredEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0xac0 - 0x30];
};

extern "C" void* g_Methods_1413FCBF8[];
extern "C" byte g_Render_1413FA7A8[], g_Network_1413EBB28[], g_Think_1413FF380[], g_Unknown_141401288[];
extern "C" void InitBase_1405B8F00(RegisteredEntity*);
struct RegisteredEntityList
{
    RegisteredEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(RegisteredEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<RegisteredEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(RegisteredEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(RegisteredEntity*);
        list.entries = static_cast<RegisteredEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" RegisteredEntityList g_Entities_16447CAC8;

// @decomp va=0x1408a4630 symbol=CreateRegisteredEntity_1408A4630 status=cleaned name=CreateRegisteredEntity subsys=client_entities
extern "C" void* CreateRegisteredEntity_1408A4630(int indexIn, int serial)
{
    auto* self = static_cast<RegisteredEntity*>(Memory()->Alloc(sizeof(RegisteredEntity)));
    memset(self, 0, sizeof(RegisteredEntity));
    if (self)
    {
        InitBase_1405B8F00(self);
        auto* result = &self->networkable;
        self->methods = g_Methods_1413FCBF8;
        self->renderable = g_Render_1413FA7A8;
        *result = g_Network_1413EBB28;
        self->thinkable = g_Think_1413FF380;
        self->unknown = g_Unknown_141401288;
        auto& list = g_Entities_16447CAC8;
        int index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        reinterpret_cast<RegisteredEntity**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(list.entries))))[index] = self;
        using InitFn = void(*)(RegisteredEntity*, int, int, bool);
        reinterpret_cast<InitFn>(self->methods[32])(self, indexIn, serial, true);
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))
            result = nullptr;
        return result;
    }
    return nullptr;
}
}
} // namespace src_m0

// --- Merged from zqce_alloctreenode_9013c0.cpp ---
namespace src_m1 {
// Client alloc tree node.

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree node allocation
// ---------------------------------------------------------------------------

struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ClientTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    u16 root;
    u16 count;
    u16 m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

    FORCEINLINE bool valid(const Tree_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE Tree_Iterator next(const Tree_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? Tree_Iterator(idx) : Tree_Iterator(0xffff);
    }

    FORCEINLINE Tree_Iterator first() const
    {
        return valid(0) ? Tree_Iterator(0) : Tree_Iterator(0xffff);
    }
};

struct Node
{
    u16 left;
    u16 right;
    u8 data[20];
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(ClientTree<Elem>* self, u16& limit, u16& last)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = u16(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern ClientTree<Node> g_Tree_142327DE0;

// @decomp va=0x1409013c0 symbol=AllocTreeNode_1409013C0 status=cleaned name=sub_1409013c0 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_1409013C0()
{
    auto self = &g_Tree_142327DE0;
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        u16 last = self->m_LastAlloc.index;
        u16 limit = u16(self->m_nAllocationCount);
        auto next = [](u16 index, u16 limit) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(last, limit);
        if (candidate.index >= limit)
        {
            Tree_Grow<Node, 2>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m1

// --- Merged from zqce_append24.cpp ---
namespace src_m2 {
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector<T> growth and insertion instantiations
// ---------------------------------------------------------------------------

struct IMemAlloc_Client24
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_Client24* g_pMemAlloc;
extern "C" IMemAlloc_Client24* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_Client24* GetMemAlloc_Client24()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_Client24
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client24()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client24()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_Client24
{
    UtlMem64_Client24<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_Client24 { u64 data[3]; };

// @decomp va=0x140698060 symbol=UtlVec24_AddToTail_698060 status=cleaned name=UtlVec24_AddToTail subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UtlVec24_AddToTail_698060(UtlVec64_Client24<0x18>* pVec, const Elem24_Client24* __restrict pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    Elem24_Client24* pDst = reinterpret_cast<Elem24_Client24*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x18);
    *pDst = *pSrc;
    return elem;
}
} // namespace src_m2

// --- Merged from zqce_append_client_value.cpp ---
namespace src_m3 {
// CUtlMemory / CUtlVector growth and insertion helpers.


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
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
        s64 nAllocationRequested = num;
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
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};


extern "C" void* g_ClientValue_1693BCEA8;

// @decomp va=0x14091d550 symbol=AppendClientValue_14091D550 status=cleaned subsys=client_entities
extern "C" void AppendClientValue_14091D550(TailVector<8>* __restrict self)
{
    void* value = g_ClientValue_1693BCEA8;
    int index = self->m_Size;
    self->AddMultipleToTail(1);
    reinterpret_cast<void**>(self->m_Memory.m_pMemory)[index] = value;
}
} // namespace src_m3

// --- Merged from zqce_append_damage_record_8ecaa0.cpp ---
namespace src_m4 {
// Client entities: appends a damage record with CUtlVector growth.

namespace
{
#pragma pack(push, 4)
struct Record
{
    char prefix[0x10c];
    long long flags;
    int reserved;
    void* data;
};
#pragma pack(pop)
static_assert(sizeof(Record) == 0x120, "Damage record size");
struct DamageList
{
    Record* memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Record* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Record* Reallocate(Record* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" DamageList g_DamageList_164C68CE0;

static __forceinline void Grow(DamageList& list, long long amount)
{
    if (list.growSize < 0)
        return;

    unsigned __int64 result;
    long long requested = amount + list.capacity;
    long long capacity = list.capacity;
    if (list.growSize)
    {
        capacity = requested - 1;
        capacity -= capacity % list.growSize;
        _addcarry_u64(0, capacity, list.growSize, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Reallocate(list.memory, list.capacity * sizeof(Record));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Record);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        list.memory = allocator->Allocate(size);
    }
}


// @decomp va=0x1408ecaa0 symbol=AppendDamageRecord_1408ECAA0 status=cleaned name=AppendDamageRecord subsys=client_entities
extern "C" int AppendDamageRecord_1408ECAA0()
{
    DamageList& list = g_DamageList_164C68CE0;
    int index = list.count;
    long long amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    Record& record = list.memory[index];
    record.data = nullptr;
    record.flags = 0;
    return index;
}
} // namespace src_m4

// --- Merged from zqce_attacker.cpp ---
namespace src_m5 {
// Squirrel binding returning an attacker trace result table for a start/end vector pair.

namespace
{
using namespace ScriptBinding;
struct Entity;
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" Entity* FindHit_1409FC670(Entity*, Vector*, Vector*, Vector*, void*, void*, bool);
extern "C" const Value g_Null_142348B20;
extern "C" int g_ResultType_142395098;
extern "C" int g_HitEntity_1423950B8;
extern "C" int g_HitPosition_142395068;
extern "C" void NewTable_141063280(VM*, int);
extern "C" Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" void PushVector_141061D30(VM*, Vector*);

static FORCEINLINE Vector* GetVector(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}
}

// @decomp va=0x1408ba4d0 symbol=GetAttackerTrace_1408BA4D0 status=cleaned name=GetAttackerTrace subsys=client_entities
extern "C" DECOMP_NOINLINE int GetAttackerTrace_1408BA4D0(VM* vm)
{
    Value* args = vm->args;
    Entity* attacker;
    union { Value arg; Vector hit; };
    if (args[1].type == 0x1000001)
        attacker = nullptr;
    else
    {
        arg = vm->args[1];
        attacker = static_cast<Entity*>(CastType(vm, &arg, &g_EntityTag_141F30CF0));
        if (attacker)
            args = vm->args;
        else
            goto invalid;
    }
    {
        Vector* start = GetVector(args[2]);
        if (!start)
        {
            Warn_1408DDB70("vecStart argument is not a vector.");
            return -1;
        }
        Vector* end = GetVector(args[3]);
        if (!end)
        {
            Warn_1408DDB70("vecEnd argument is not a vector.");
            return -1;
        }
        Entity* target = FindHit_1409FC670(attacker, start, end, &hit, nullptr, nullptr, false);
        if (!target)
        {
            u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (g_Null_142348B20.type & 0x08000000)
                ++g_Null_142348B20.object->refs;
            ReplaceSlot(*slot, g_Null_142348B20);
            return 1;
        }
        NewTable_141063280(vm, g_ResultType_142395098);
        alignas(16) Value value = *GetScriptObject_1407D9330(target);
        PushObject_141065150(vm, &value);
        SetField_1410633B0(vm, g_HitEntity_1423950B8);
        PushVector_141061D30(vm, &hit);
        SetField_1410633B0(vm, g_HitPosition_142395068);
        return 1;
    }
invalid:
    Warn_1408DDB70("Invalid attacker parameter. Must be a valid entity or null type");
    return -1;
}
} // namespace src_m5
