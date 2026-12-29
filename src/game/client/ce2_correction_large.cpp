#include <intrin.h>
#include <string.h>
#include <new>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ColorCorrection::vfunc_7 (CorrectionChanged).
// ---------------------------------------------------------------------------

namespace ColorCorrection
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

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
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

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        s64 delta = nAllocationRequested - m_nAllocCount;
        if (delta > 0 && m_nGrowSize >= 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

};



struct Correction
{
    byte pad[32];
    int index;
    byte pad2[0xa0c - 36];
    char filename[260];
    byte pad3[0xb30 - 0xb10];
    void *handle;
};
extern "C"
{
    extern CUtlVector<void*> g_Corrections_141F12200;
    extern byte g_Manager_141F11FD0[];
    extern void *g_Previous_141F121F8;
    void BaseDataChanged_14061DF10(Correction*,int);
    void CopyString_1411BD6D0(char*,const char*,size_t);
    void CopyBytes_14119E100(char*,const char*,size_t);
    void Format_14047CBE0(char*,size_t,const char*,...);
    void *Load_1405AA830(void*,const char*,const char*,int);
    int SetActive_1405AAE20(void*,void*,bool);
    void Remove_1405AB110(void*,void*);
}

static FORCEINLINE void StripExtension(const char *source, char *dest)
{
    s64 i = strlen(source) - 1;
    while (i > 0 && source[i] != '.' && source[i] != '/' && source[i] != '\\')
        --i;
    if (i > 0 && source[i] != '\\' && source[i] != '/' && i < 260)
    {
        s64 size = i < 259 ? i : 259;
        if (dest != source)
            CopyBytes_14119E100(dest,source,size);
        dest[size] = 0;
    }
    else if (dest != source)
    {
        CopyString_1411BD6D0(dest,source,260);
        dest[259] = 0;
    }
}

// @decomp va=0x14062c1c0 symbol=CorrectionChanged_14062C1C0 status=cleaned name=C_ColorCorrection::vfunc_7 subsys=client_entities
extern "C" void CorrectionChanged_14062C1C0(Correction *self,int updateType)
{
    BaseDataChanged_14061DF10(self,updateType);
    if (updateType != 1 || self->handle)
        return;
    char path[260], name[260];
    StripExtension(self->filename,path);
    Format_14047CBE0(name,260,"%s_%d",path,self->index);

    void *entity = reinterpret_cast<byte*>(self) - 24;
    void *lookup = Load_1405AA830(g_Manager_141F11FD0,name,self->filename,0);
    void *handle = SetActive_1405AAE20(g_Manager_141F11FD0,lookup,true) == 1 ? lookup : nullptr;
    if (handle)
    {
        int index = g_Corrections_141F12200.m_nSize;
        g_Corrections_141F12200.GrowVector<false>();
        g_Corrections_141F12200.m_pMemory[index] = entity;
        if (g_Previous_141F121F8)
        {
            Remove_1405AB110(g_Manager_141F11FD0,g_Previous_141F121F8);
            g_Previous_141F121F8 = nullptr;
        }
    }
    self->handle = handle;
}
}
