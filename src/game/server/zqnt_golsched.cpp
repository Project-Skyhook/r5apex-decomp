#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

struct IMemAllocSchedules
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static IMemAllocSchedules* g_pMemAlloc;
extern "C" IMemAllocSchedules* CreateGlobalMemAlloc();

static FORCEINLINE IMemAllocSchedules* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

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

template <typename T>
struct CUtlMem
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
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

template <typename T>
struct CUtlVec
{
    CUtlMem<T> m_Memory; // +0x00
    s32 m_Size;             // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }

};

namespace GoliathSchedules
{
struct NPC;
using Action = int (*)(NPC*);
extern int ThrowPhysicsObject_140D70FB0(NPC*);
extern int ChargeAttack_140D71070(NPC*);
extern int Reposition_140D71150(NPC*);
extern int Block_140D711F0(NPC*);
struct Binding { Action action; void* object; int flags; };
struct Entry { void* links; const char* name; };
struct StringPool
{
    void* comparator;
    Entry* entries;
    u16 capacity;
    char gap[0x26 - 0x12];
    u16 last;
};
struct Class { const char* name; void* schedules; };
extern Class* g_Classes_165DB00D8;
extern CUtlVec<Binding> g_Actions_165C56290;
extern StringPool g_Pool_1657893A8;
extern int g_Index_141728114;
extern int AddClass_140D855A0();
extern u16 Find_140480FF0(StringPool*, const char**);
extern u16* Links_140481D30(StringPool*, u16);
extern const char* Intern_14047BDA0(StringPool*, const char*);
extern void Insert_1401B4CB0(void*, const char*, int*);
static __declspec(noinline) int AddAction_140D85750(void*, const Binding& action)
{
    return g_Actions_165C56290.AddToTail(action);
}
inline const char* Lookup(const char* name)
{
    u16 index = Find_140480FF0(&g_Pool_1657893A8, &name);
    if (index < g_Pool_1657893A8.capacity && index <= g_Pool_1657893A8.last &&
        *Links_140481D30(&g_Pool_1657893A8, index) != index)
    {
        const char* result = (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Pool_1657893A8.entries[index].name));
        return result && *result ? result : nullptr;
    }
    return nullptr;
}
__forceinline void Bind(Class& type, const char* name, Action action)
{
    Binding binding;
    binding.action = action;
    binding.object = nullptr;
    binding.flags = 0;
    Binding copy = binding;
    int index = AddAction_140D85750(&g_Actions_165C56290, copy);
    Intern_14047BDA0(&g_Pool_1657893A8, name);
    int value = index;
    Insert_1401B4CB0(type.schedules, name, &value);
}
}
using namespace GoliathSchedules;

// @decomp va=0x140d70b40 symbol=RegisterGoliathSchedules status=cleaned name=RegisterGoliathSchedules subsys=server_and_world
extern "C" void RegisterGoliathSchedules()
{
    g_Actions_165C56290.m_Size = 0;
    g_Index_141728114 = AddClass_140D855A0();
    Class& type = g_Classes_165DB00D8[g_Index_141728114];
    const char* registered = Lookup("CNPC_Goliath");
    type.name = registered;
    if (!registered)
    {
        const char* name = Intern_14047BDA0(&g_Pool_1657893A8, "CNPC_Goliath");
        type.name = name && *name ? name : nullptr;
    }
    Bind(type, "SelectSchedule_ThrowPhysicsObject", ThrowPhysicsObject_140D70FB0);
    Bind(type, "SelectSchedule_ChargeAttack", ChargeAttack_140D71070);
    Bind(type, "SelectSchedule_Reposition", Reposition_140D71150);
    Bind(type, "SelectSchedule_Block", Block_140D711F0);
}
