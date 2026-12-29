// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"

// --- Merged from zqsw_contact.cpp ---
namespace src_m0 {
// Accumulate a contact value and refresh its position on stronger hits.

namespace ContactList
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

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Vector { float x, y, z; };
struct Body
{
    struct Methods { void* pad[0x130/8]; void (*GetPosition)(Body*, Vector*, Vector*); }* methods;
};
struct Contact
{
    void* owner;
    int index, flags;
    float value, expiry;
    u16 first, second;
    Vector position;
    void* data;
};
}
using namespace ContactList;

// @decomp va=0x140d76870 symbol=UpdateContact_140D76870 status=cleaned name=PhysicsContact_Update subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateContact_140D76870(CUtlVector<Contact>* list, void* owner, int index, void* data, void* unused, Body* body, int first, int second, float value, float time)
{
    float expiry = float(time + 0.0001);
    for (int i = list->m_Size - 1; i >= 0; --i)
    {
        Contact& item = list->m_Memory.m_pMemory[i];
        if (first == item.first || list->m_Size > 4)
        {
            if (value > item.value)
            {
                body->methods->GetPosition(body, &item.position, nullptr);
                item.second = u16(second);
                item.owner = owner;
                item.index = index;
                item.data = data;
                item.flags = 0;
            }
            item.value += value;
            item.expiry = expiry > item.expiry ? expiry : item.expiry;
            return;
        }
    }
    int slot = list->AddToTail();
    Contact& item = list->m_Memory.m_pMemory[slot];
    item.owner = owner;
    item.index = index;
    item.data = data;
    item.flags = 0;
    body->methods->GetPosition(body, &item.position, nullptr);
    item.second = u16(second);
    item.first = u16(first);
    item.value = value;
    item.expiry = expiry;
}
} // namespace src_m0

// --- Merged from zqsw_entity_flag.cpp ---
namespace src_m1 {
namespace ServerFlagBinding
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void SetFlag_140CB6F80(void*, bool);
extern void ClearParent_140CFC360(void*);
extern void* FindClass_140D37170(float, void*, const char*);
extern void* FindSphere_140D37400(float, void*, const void*, float);
}
using namespace ServerFlagBinding;

// @decomp va=0x140d24e60 symbol=SetEntityFlag_140D24E60 status=cleaned name=SetEntityFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetEntityFlag_140D24E60(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    SetFlag_140CB6F80(entity, enabled != 0);
    return Finish(vm, 0);
}
} // namespace src_m1
