// Source client CUtlMemory / CUtlVector growth and insertion instantiations.
#include "tier0/platform.h"
#include <emmintrin.h>

namespace ClientUtlTemplates
{

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;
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

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNewSize = m_nAllocationCount + num;
        EnsureCapacity(nNewSize);
    }
};

template <size_t ElemSize>
struct UtlVec64
{
    UtlMem64<ElemSize> m_Memory;
    s32                m_Size;
};

struct Elem24
{
    u64 q[3];
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;
    const char* m_pszFunction;
    const char* m_pszDescription;
    const char* m_pszReturnType;
    const char* m_pszArgTypes;
    u8          m_b28;
    u8          m_bIsStatic;
    u8          pad_2a[2];
    s32         m_nFlags;
    const char* m_pParamTypes;
    s32         m_nParamCount;
    s32         m_nReturnType;
    u64         m_ParamMem;
    s64         m_ParamCap;
    s64         m_ParamGrow;
    s32         m_ParamSize;
    s32         m_ParamPad;
    void*       m_pAdapter;

    FORCEINLINE ScriptFuncBinding()
    {
        m_ParamMem = 0;
        m_ParamCap = 0;
        m_ParamGrow = 0;
        m_ParamSize = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

} // namespace ClientUtlTemplates

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientUtlTemplates
{

extern "C" {

// @decomp va=0x1406b65d0 symbol=CUtlMemory8_Grow status=cleaned name=CUtlMemory<8>::Grow subsys=client_entities
DECOMP_NOINLINE void CUtlMemory8_Grow(UtlMem64<8>* pMem, s64 num)
{
    pMem->Grow(num);
}

// @decomp va=0x140697e40 symbol=ScriptFuncVec_AddToTail status=cleaned name=CUtlVector<ScriptFuncBinding>::AddToTail subsys=client_entities
DECOMP_NOINLINE s32 ScriptFuncVec_AddToTail(UtlVec64<0x68>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    ScriptFuncBinding* pDst = reinterpret_cast<ScriptFuncBinding*>(pVec->m_Memory.m_pMemory) + elem;
    new (pDst) ScriptFuncBinding();
    return elem;
}

} // extern "C"

} // namespace ClientUtlTemplates
