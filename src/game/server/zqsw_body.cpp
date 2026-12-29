// Append a physics summary and link the other bodies of a compound entity.
#include "tier0/platform.h"
#include <intrin.h>

namespace ImpactSummaries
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

struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Body;
struct Entity
{
    struct Methods { void* pad[0x5b8/8]; int (*GetBodies)(Entity*, Body**, int); }* methods;
};
struct Body
{
    struct Methods
    {
        void* pad[0x70/8];
        Entity* (*Owner)(Body*);
        void* gap[(0x148-0x78)/8];
        void (*Velocity)(Body*, Vector*, Vector*);
    }* methods;
};
struct Summary
{
    Vector linear, angular;
    Body* body;
    float strength;
    short next;
    u16 flags;
};
struct Owner { byte pad[0x130]; CUtlVector<Summary> summaries; };
}
using namespace ImpactSummaries;

// @decomp va=0x140d7a8a0 symbol=Add_140D7A8A0 status=cleaned name=PhysicsSummary_Add subsys=server_and_world
extern "C" DECOMP_NOINLINE int Add_140D7A8A0(Owner* self, Body* body, float strength, const Vector* linear, const Vector* angular, bool includeOthers)
{
    int index = self->summaries.AddToTail();
    Summary& item = self->summaries.m_Memory.m_pMemory[index];
    item.body = body;
    item.linear = *linear;
    item.angular = *angular;
    item.strength = strength;
    item.flags = 0;
    item.next = -1;
    if (includeOthers)
    {
        Entity* entity = body->methods->Owner(body);
        if (entity)
        {
            Body* bodies[1024];
            const int count = entity->methods->GetBodies(entity, bodies, 1024);
            if (count > 1)
            {
                int previous = index;
                for (s64 i = 0; i < count; ++i)
                {
                    if (bodies[i] == body)
                        continue;
                    Vector v, w;
                    bodies[i]->methods->Velocity(bodies[i], &v, &w);
                    int next = Add_140D7A8A0(self, bodies[i], strength, &v, &w, false);
                    self->summaries.m_Memory.m_pMemory[previous].next = short(next);
                    previous = next;
                }
            }
        }
    }
    return index;
}
