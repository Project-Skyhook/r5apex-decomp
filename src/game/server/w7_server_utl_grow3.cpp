// Server-side CUtlVector growth helpers.

#include "tier0/platform.h"

struct IMemAlloc_SUG3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_SUG3* g_pMemAlloc;
extern "C" IMemAlloc_SUG3* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_SUG3* GetMemAlloc_SUG3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_SUG3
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
            m_pMemory = (u8*)GetMemAlloc_SUG3()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_SUG3()->Alloc(nBytes);
        }
    }
};

struct UtlVecPtr_SUG3
{
    UtlMem64_SUG3<8> m_Memory;
    s32 m_Size;
};

struct CGlobals_e0ad80
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobals_e0ad80* g_pGlobals_e0ad80;
extern "C" s32 g_CachedOff_e0ad80;
extern "C" UtlVecPtr_SUG3 g_List_e0ad80;
extern "C" void SetCollFlag_140b72690(void* sub, s32 flag);
extern "C" void SetThink_140b5cec0(void* ent, f32 when, s32 slot);
extern "C" void InitObj_140cfa810(void* ent);

// @decomp va=0x140e0ad80 symbol=Entity_RegisterList_e0ad80 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_RegisterList_e0ad80(u8* ent)
{
    SetCollFlag_140b72690(ent + 0x328, 0);
    f32 delay = *reinterpret_cast<f32*>(ent + 0xb1c);
    if (delay > 0.0f)
        SetThink_140b5cec0(ent, delay + g_pGlobals_e0ad80->curtime, 0);
    InitObj_140cfa810(ent);
    if (g_CachedOff_e0ad80 == 0)
    {
        u8* desc = reinterpret_cast<u8*(*)(void*)>((*reinterpret_cast<void***>(ent))[0x18 / 8])(ent);
        g_CachedOff_e0ad80 = *reinterpret_cast<s32*>(desc + 0x18);
    }
    s32 elem = g_List_e0ad80.m_Size;
    s64 need = (s64)(elem + 1) - g_List_e0ad80.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_List_e0ad80.m_Memory.Grow(need);
    u8* mem = g_List_e0ad80.m_Memory.m_pMemory;
    g_List_e0ad80.m_Size++;
    reinterpret_cast<void**>(mem)[elem] = ent;
}

extern "C" UtlVecPtr_SUG3 g_List_e35eb0;
extern "C" void InitBase_140e31bc0(void* ent);
extern "C" void Think_140e363c0(void* ent);
