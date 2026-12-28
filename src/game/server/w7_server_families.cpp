// Server entity flag setters, CUtlVector insertion helpers, and singleton destructors.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;       // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;           // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
static FORCEINLINE s64 UtlMemory_CalcNewAllocationCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = ((1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize);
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
struct CUtlMemory64
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;

        s64 nAllocationRequested = num;
        s64 nNewAllocationCount = UtlMemory_CalcNewAllocationCount<T>(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));

        if (nNewAllocationCount < nAllocationRequested)
        {
            if (nNewAllocationCount == 0 && nAllocationRequested < 0)
                nNewAllocationCount = -1;
            else
            {
                while (nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }

        m_nAllocationCount = nNewAllocationCount;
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
struct CUtlVector64
{
    CUtlMemory64<T> m_Memory; // +0x00
    s32 m_Size;               // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

extern "C" CUtlVector64<void*> g_ServerVec_c7bee0;
extern "C" CUtlVector64<void*> g_ServerVec_e5bd80;
extern "C" CUtlVector64<void*> g_ServerVec_e5d460;

// @decomp va=0x140e5bd80 symbol=ServerVec_AddToTail_e5bd80 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerVec_AddToTail_e5bd80(void* unused, void* const* src)
{
    return g_ServerVec_e5bd80.AddToTail(*src);
}

extern "C" void Script_RaiseError(const char* fmt, ...);

class CNameVisibleEnt
{
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0; virtual void v5d() = 0; virtual void v5e() = 0; virtual void v5f() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v6a() = 0; virtual void v6b() = 0;
    virtual void v6c() = 0; virtual void v6d() = 0; virtual void v6e() = 0; virtual void v6f() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v7a() = 0; virtual void v7b() = 0;
    virtual void v7c() = 0; virtual void v7d() = 0; virtual void v7e() = 0; virtual void v7f() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v8a() = 0; virtual void v8b() = 0;
    virtual void v8c() = 0; virtual void v8d() = 0; virtual void v8e() = 0; virtual void v8f() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v9a() = 0; virtual void v9b() = 0;
    virtual void v9c() = 0; virtual void v9d() = 0; virtual void v9e() = 0; virtual void v9f() = 0;
    virtual void va0() = 0; virtual void va1() = 0; virtual void va2() = 0; virtual void va3() = 0;
    virtual void va4() = 0; virtual void va5() = 0; virtual void va6() = 0; virtual void va7() = 0;
    virtual void va8() = 0; virtual void va9() = 0; virtual void vaa() = 0; virtual void vab() = 0;
    virtual void vac() = 0; virtual void vad() = 0; virtual void vae() = 0; virtual void vaf() = 0;
    virtual void vb0() = 0; virtual void vb1() = 0; virtual void vb2() = 0; virtual void vb3() = 0;
    virtual void vb4() = 0; virtual void vb5() = 0; virtual void vb6() = 0; virtual void vb7() = 0;
    virtual void vb8() = 0; virtual void vb9() = 0; virtual void vba() = 0; virtual void vbb() = 0;
    virtual void vbc() = 0; virtual void vbd() = 0; virtual void vbe() = 0; virtual void vbf() = 0;
    virtual void vc0() = 0; virtual void vc1() = 0; virtual void vc2() = 0; virtual void vc3() = 0;
    virtual void OnNameVisibleFlagChanged(u32* pFlags) = 0; // +0x620
    virtual void vc5() = 0;
    virtual bool HasNameVisibleFlags() = 0; // +0x630

    u8 pad_08[0x70];
    const char* m_pszClassName; // +0x78
    u8 pad_80[0x80];
    u32 m_nNameVisibleFlags;    // +0x100
};

FORCEINLINE void SetNameVisibleBit(CNameVisibleEnt* self, bool bEnable, u32 bit)
{
    if (!self->HasNameVisibleFlags())
    {
        Script_RaiseError("NameVisible network flags not implemented for this entity type: %s",
            self->m_pszClassName ? self->m_pszClassName : "");
        return;
    }
    u32* pFlags = &self->m_nNameVisibleFlags;
    u32 val = *pFlags;
    if (bEnable)
        val |= bit;
    else
        val &= ~bit;
    if (*pFlags != val)
    {
        ((CNameVisibleEnt*)((u8*)pFlags - 0x100))->OnNameVisibleFlagChanged(pFlags);
        *pFlags = val;
    }
}
