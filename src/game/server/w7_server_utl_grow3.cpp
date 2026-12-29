// Server-side entity initialization and global list registration helper.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct CUtlMemorySized
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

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

    FORCEINLINE void Grow(s64 num)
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
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

struct CUtlVectorPtr
{
    CUtlMemorySized<8> m_Memory;
    s32 m_Size;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobalVars* g_pGlobals;
extern "C" s32 g_CachedEntityDescOffset;
extern "C" CUtlVectorPtr g_RegisteredEntityList;
extern "C" void SetCollisionFlag(void* sub, s32 flag);
extern "C" void SetNextThink(void* ent, f32 when, s32 slot);
extern "C" void InitEntityObj(void* ent);

// Clears collision flag, schedules optional think delay (+0xB1C), caches descriptor offset,
// and appends ent to g_RegisteredEntityList.
// @decomp va=0x140e0ad80 symbol=Entity_RegisterInGlobalList status=cleaned name=Entity::RegisterInGlobalList subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_RegisterInGlobalList(u8* ent)
{
    SetCollisionFlag(ent + 0x328, 0);
    f32 delay = *reinterpret_cast<f32*>(ent + 0xb1c);
    if (delay > 0.0f)
        SetNextThink(ent, delay + g_pGlobals->curtime, 0);
    InitEntityObj(ent);
    if (g_CachedEntityDescOffset == 0)
    {
        u8* desc = reinterpret_cast<u8*(*)(void*)>((*reinterpret_cast<void***>(ent))[0x18 / 8])(ent);
        g_CachedEntityDescOffset = *reinterpret_cast<s32*>(desc + 0x18);
    }
    s32 elem = g_RegisteredEntityList.m_Size;
    s64 need = (s64)(elem + 1) - g_RegisteredEntityList.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_RegisteredEntityList.m_Memory.Grow(need);
    u8* mem = g_RegisteredEntityList.m_Memory.m_pMemory;
    g_RegisteredEntityList.m_Size++;
    reinterpret_cast<void**>(mem)[elem] = ent;
}
