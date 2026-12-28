#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlLinkedList destructors
// ---------------------------------------------------------------------------

struct IMemAlloc_UD2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UD2* g_pMemAlloc;
extern "C" IMemAlloc_UD2* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UD2* GetMemAlloc_UD2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD2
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
                GetMemAlloc_UD2()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVec_UD2
{
    UtlMem_UD2<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct Obj6C7_UD2
{
    void*          vtbl;     // +0x00
    u8             pad_08[0x08];
    UtlVec_UD2<u8> m_Vec0;   // +0x10
    UtlVec_UD2<u8> m_Vec1;   // +0x30
    u8             pad_50[0x70];
    UtlVec_UD2<u8> m_Vec2;   // +0xc0
    UtlVec_UD2<u8> m_Vec3;   // +0xe0
};

struct Obj737_UD2
{
    void*          vtbl;   // +0x00
    u8             pad_08[0x10];
    UtlVec_UD2<u8> m_Vec;  // +0x18
};

struct Obj6B3_UD2
{
    void*         vtbl;        // +0x00
    UtlMem_UD2<u8> m_Mem;      // +0x08
    u16           m_Head;      // +0x20
    u16           m_Tail;      // +0x22
    u16           m_FirstFree; // +0x24
    u16           m_ElemCount; // +0x26
    void*         m_pElems;    // +0x28
};

struct LL20_UD2
{
    u8  data[0x10];
    u16 m_Prev; // +0x10
    u16 m_Next; // +0x12
};

struct Obj5D6_UD2
{
    void*               vtbl;        // +0x00
    UtlMem_UD2<LL20_UD2> m_Mem;      // +0x08
    u16                 m_Head;      // +0x20
    u16                 m_Tail;      // +0x22
    u16                 m_FirstFree; // +0x24
    u16                 m_ElemCount; // +0x26
    u16                 m_NumAlloc;  // +0x28
    u16                 m_LastAlloc; // +0x2a
    u32                 pad_2c;
    LL20_UD2*           m_pElems;    // +0x30
    UtlVec_UD2<u8>      m_Vec;       // +0x38
};

extern "C"
{
    extern void* g_Vtbl_6C7_A[];
    extern void* g_Vtbl_6C7_B[];
    extern void* g_Vtbl_6C7_C[];
    extern void* g_Vtbl_737_B[];
    extern void* g_Vtbl_737_C[];
    extern void* g_Vtbl_5D6_A[];
    extern void* g_Vtbl_5D6_B[];
    extern void* g_Vtbl_5D6_C[];

    void BaseDtor_83B410(void* pThis);
    void LL_RemoveAll_6B7A60(Obj6B3_UD2* pThis);
}

extern "C" {

// @decomp va=0x1406c7590 symbol=DestroyVec4_6C7590 status=cleaned name=sub_1406c7590 subsys=client_entities
void DestroyVec4_6C7590(Obj6C7_UD2* pThis)
{
    pThis->vtbl = g_Vtbl_6C7_A;
    pThis->m_Vec3.Destroy();
    pThis->m_Vec2.Destroy();
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    pThis->vtbl = g_Vtbl_6C7_B;
    BaseDtor_83B410(pThis);
    pThis->vtbl = g_Vtbl_6C7_C;
    BaseDtor_83B410(pThis);
}

// @decomp va=0x140737570 symbol=DestroyVec1_737570 status=cleaned name=sub_140737570 subsys=client_entities
void DestroyVec1_737570(Obj737_UD2* pThis)
{
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_737_B;
    BaseDtor_83B410(pThis);
    pThis->vtbl = g_Vtbl_737_C;
    BaseDtor_83B410(pThis);
}

} // extern "C"
