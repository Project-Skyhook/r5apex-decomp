// Global CUtlVector<Elem64>::AddToTail and vector accessor helper.
#include "tier0/platform.h"

namespace VecGet_W13CA2
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64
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

    FORCEINLINE void EnsureCapacity(s64 num)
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
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

struct Elem64
{
    u64 q[8];
};

struct UtlVec64Global
{
    UtlMem64<64> m_Memory;
    s32          m_Size;
};

extern "C" UtlVec64Global g_Vec64_164323510;

struct Vec3 { f32 x, y, z; };
struct EntityWithPos
{
    u8 pad00[0xd0];
    Vec3 m_vecPos;
};
struct IEntList
{
    virtual void V0() = 0;
    void* pad[13];
    virtual EntityWithPos* GetEntity(s32 idx) = 0; // +0x70
};
extern "C" IEntList* g_pEntList_1414138F0;
extern "C" const char g_szFmt_141411068[];
extern "C" Vec3 g_vecOrigin_167215080;
extern "C" void Warn_1408DDB70(const char* fmt, s32 idx);

} // namespace VecGet_W13CA2
using namespace VecGet_W13CA2;

extern "C" {

// @decomp va=0x14069aee0 symbol=UtlVec64_AddToTail_14069AEE0 status=matched name=sub_14069aee0 subsys=client_entities
DECOMP_NOINLINE s32 UtlVec64_AddToTail_14069AEE0(void*, const Elem64* pSrc)
{
    s32 elem = g_Vec64_164323510.m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - g_Vec64_164323510.m_Memory.m_nAllocationCount > 0)
        g_Vec64_164323510.m_Memory.EnsureCapacity(nNewSize);
    g_Vec64_164323510.m_Size++;
    *reinterpret_cast<Elem64*>(g_Vec64_164323510.m_Memory.m_pMemory + static_cast<s64>(elem) * 64) = *pSrc;
    return elem;
}

} // extern "C"
