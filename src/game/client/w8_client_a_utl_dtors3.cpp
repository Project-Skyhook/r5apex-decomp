#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity scalar deleting destructors and list purges
// ---------------------------------------------------------------------------

struct IMemAlloc_UD3
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UD3* g_pMemAlloc;
extern "C" IMemAlloc_UD3* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UD3* GetMemAlloc_UD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD3
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD3()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVec_UD3
{
    UtlMem_UD3<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct UtlLL_UD3
{
    UtlMem_UD3<u8> m_Mem;       // +0x00
    u16            m_Head;      // +0x18
    u16            m_Tail;      // +0x1a
    u16            m_FirstFree; // +0x1c
    u16            m_ElemCount; // +0x1e
    u16            m_NumAlloc;  // +0x20
    u16            m_LastAlloc; // +0x22
    u32            pad_24;
    void*          m_pElems;    // +0x28
};

struct Ent6DA_UD3
{
    u8             pad_00[0xac0];
    UtlVec_UD3<u8> m_Vec0; // +0xac0
    UtlVec_UD3<u8> m_Vec1; // +0xae0
};

struct Ent5E1_UD3
{
    u8             pad_00[0xa30];
    UtlVec_UD3<u8> m_Vec; // +0xa30
};

struct PairLL_UD3
{
    UtlMem_UD3<u8> m_Mem0;      // +0x00
    u16            m_Head0;     // +0x18
    u16            m_Tail0;     // +0x1a
    u16            m_Free0;     // +0x1c
    u16            m_Cnt0;      // +0x1e
    s32            m_Alloc0;    // +0x20
    u32            pad_24;
    s32            m_Num0;      // +0x28
    s32            m_Last0;     // +0x2c
    void*          m_pElems0;   // +0x30
    UtlMem_UD3<u8> m_Mem1;      // +0x38
    u16            m_Head1;     // +0x50
    u16            m_Tail1;     // +0x52
    u16            m_Free1;     // +0x54
    u16            m_Cnt1;      // +0x56
    s32            m_Alloc1;    // +0x58
    u32            pad_5c;
    s32            m_Num1;      // +0x60
    s32            m_Last1;     // +0x64
    void*          m_pElems1;   // +0x68
};

struct LeafSys5C7_UD3
{
    void*          vtbl;            // +0x00
    UtlVec_UD3<u8> m_Vec0;          // +0x08
    u8             pad_28[0x08];
    s32            m_nCount;        // +0x30
    u32            pad_34;
    s64            m_Arr[1];        // +0x38
};

struct Obj69B460_UD3
{
    UtlMem_UD3<u8> m_Mem0; // +0x00
    UtlMem_UD3<u8> m_Mem1; // +0x18
    u8             pad_30[0x18];
    UtlMem_UD3<u8> m_Mem2; // +0x48
};

extern "C"
{
    void EntBaseDtor_616890(void* pThis);
    void FreeSized_1B3280(void* pThis, size_t sz);

    void LL_RemoveAll_6B2DF0(void* pList);
    void LL_RemoveAll_6B2E80(void* pList);
    void LL_RemoveAll_6B38B0(void* pList);
    void LL_RemoveAll_6B7A60(void* pList);
    void LL_RemoveAll_6B3790(void* pList);

    extern Obj69B460_UD3 g_ListA_69B0B0;
}

extern "C" {

// @decomp va=0x1406da420 symbol=CTriggerMultipleClientSide_vfunc1_W8 status=cleaned name=C_TriggerMultipleClientSide::vfunc_1 subsys=client_entities
void* CTriggerMultipleClientSide_vfunc1_W8(Ent6DA_UD3* pThis, u32 flags)
{
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_UD3()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xb00);
    }
    return pThis;
}

// @decomp va=0x1405e18c0 symbol=CAmbientGeneric_vfunc1_W8 status=cleaned name=C_AmbientGeneric::vfunc_1 subsys=client_entities
void* CAmbientGeneric_vfunc1_W8(Ent5E1_UD3* pThis, u32 flags)
{
    pThis->m_Vec.Destroy();
    EntBaseDtor_616890(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc_UD3()->Free(pThis);
        else
            FreeSized_1B3280(pThis, 0xa80);
    }
    return pThis;
}

// @decomp va=0x1405c6ab0 symbol=PurgePairLL_5C6AB0 status=cleaned name=sub_1405c6ab0 subsys=client_entities
void PurgePairLL_5C6AB0(PairLL_UD3* pThis)
{
    LL_RemoveAll_6B2E80(&pThis->m_Mem1);
    pThis->m_Mem1.Purge();
    LL_RemoveAll_6B2DF0(&pThis->m_Mem0);
    pThis->m_Mem0.Purge();
}

} // extern "C"
