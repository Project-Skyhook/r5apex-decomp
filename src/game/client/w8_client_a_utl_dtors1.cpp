#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlMemory destructors and object factories
// ---------------------------------------------------------------------------

struct IMemAlloc_UD1
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UD1* g_pMemAlloc;
extern "C" IMemAlloc_UD1* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UD1* GetMemAlloc_UD1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
struct UtlMem_UD1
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
                GetMemAlloc_UD1()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    __forceinline ~UtlMem_UD1()
    {
        Purge();
    }
};

template <typename T>
struct UtlVec_UD1
{
    UtlMem_UD1<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }

    __forceinline ~UtlVec_UD1()
    {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct Obj70B_UD1
{
    u8             pad_00[0x28];
    UtlVec_UD1<u8> m_Vec0; // +0x28
    UtlVec_UD1<u8> m_Vec1; // +0x48
    UtlVec_UD1<u8> m_Vec2; // +0x68
    UtlVec_UD1<u8> m_Vec3; // +0x88
    UtlVec_UD1<u8> m_Vec4; // +0xa8
};

struct Inner5DB_UD1
{
    u8             pad_00[0x40];
    UtlVec_UD1<u8> m_Vec; // +0x40
    u8             pad_60[0x08];
};

struct Obj5DB_UD1
{
    u8                       pad_00[0x20];
    UtlVec_UD1<Inner5DB_UD1> m_Vec0; // +0x20
    UtlVec_UD1<Inner5DB_UD1> m_Vec1; // +0x40
};

static_assert(sizeof(Inner5DB_UD1) == 0x68, "Inner5DB");

struct Obj716_UD1
{
    void*          vtbl;     // +0x00
    u8             pad_08[0xe0];
    UtlVec_UD1<u8> m_Vec0;   // +0xe8
    u8             pad_108[0x378];
    UtlVec_UD1<u8> m_Vec1;   // +0x480
};

struct Obj6BD_UD1
{
    void*          vtbl;   // +0x00
    u8             pad_08[0x08];
    UtlVec_UD1<u8> m_Vec;  // +0x10
};

struct Child6BE_UD1;
struct Child6BEVtbl_UD1
{
    u8   pad_00[0x68];
    void (*Release)(Child6BE_UD1* pThis); // +0x68
};
struct Child6BE_UD1
{
    Child6BEVtbl_UD1* vtbl;
};

struct Obj6BE_UD1
{
    void*          vtbl;     // +0x00
    UtlVec_UD1<u8> m_Vec;    // +0x08
    Child6BE_UD1*  m_pChild; // +0x28
};

struct RegObj6CF_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj6CF_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
    u64            m_u28;   // +0x28
    u64            m_u30;   // +0x30
    u64            m_u38;   // +0x38
    u64            m_u40;   // +0x40
    u64            m_u48;   // +0x48
    u32            m_d50;   // +0x50
    u64            m_u54;   // +0x54
    u64            m_u5C;   // +0x5c
};

struct RegObj6D6_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj6D6_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
    u64            m_u28;   // +0x28
    u32            m_d30;   // +0x30
    u32            pad_34;
};

struct RegObj625_UD1
{
    void*          vtbl0;   // +0x00
    s32            m_n08;   // +0x08
    s32            pad_0c;
    void*          vtbl1;   // +0x10
    RegObj625_UD1* m_pNext; // +0x18
    u64            m_u20;   // +0x20
};

struct Slot74E_UD1
{
    void* m_pNext; // +0x00
    u8    pad_08[0x10];
    void* m_pBuf;  // +0x18
    u8    pad_20[0x10];
};

static_assert(sizeof(Slot74E_UD1) == 0x30, "Slot74E");

struct MsgPanel74EFull_UD1;
struct MsgPanel74EVtbl_UD1
{
    u8   pad_00[0x130];
    void (*SetVisible)(MsgPanel74EFull_UD1* pThis, bool bVis); // +0x130
};
struct MsgPanel74E_UD1
{
    MsgPanel74EVtbl_UD1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UD1          m_Slots[1023]; // +0x280
    u8                   pad_c250_gap[0x30];
    void*                m_pHead;       // +0xc280
    Slot74E_UD1*         m_pFreeList;   // +0xc288
};

struct MsgPanel74EFull_UD1;
struct MsgPanel74EFull_UD1
{
    MsgPanel74EVtbl_UD1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UD1          m_Slots[1023]; // +0x280
    void*                m_pC250;       // +0xc250
    u8                   pad_c258[0x28];
    void*                m_pC280;       // +0xc280
    Slot74E_UD1*         m_pFreeList;   // +0xc288
};

extern "C"
{
    extern void* g_Vtbl_716710_A[];
    extern void* g_Vtbl_716710_B[];
    extern void* g_Vtbl_6BDC10_A[];
    extern void* g_Vtbl_6BDC10_B[];
    extern void* g_Vtbl_6BE8C0_A[];
    extern void* g_Vtbl_6BE8C0_B[];

    extern void* g_pRegHead_6CF;
    extern void* g_Vtbl_6CF_0[];
    extern void* g_Vtbl_6CF_1[];
    extern void  (*g_pInit_6CF)(void* pObj, s32 a, s32 b, bool flag);

    extern void* g_Vtbl_6D6_0[];
    extern void* g_Vtbl_6D6_1[];
    extern void  (*g_pInit_6D6)(void* pObj, s32 a, s32 b, bool flag);

    extern void* g_Vtbl_625_0[];
    extern void* g_Vtbl_625_1[];
    extern void  (*g_pInit_625)(void* pObj, s32 a, s32 b, bool flag);
}

extern "C" {

// @decomp va=0x14070b2e0 symbol=DestroyVec5_70B2E0 status=cleaned name=sub_14070b2e0 subsys=client_entities
void DestroyVec5_70B2E0(Obj70B_UD1* pThis)
{
    pThis->m_Vec4.Destroy();
    pThis->m_Vec3.Destroy();
    pThis->m_Vec2.Destroy();
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
}

// @decomp va=0x140716710 symbol=DestroyVecPair_716710 status=cleaned name=sub_140716710 subsys=client_entities
void DestroyVecPair_716710(Obj716_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_716710_A;
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    pThis->vtbl = g_Vtbl_716710_B;
}

// @decomp va=0x1406bdc10 symbol=DestroyVecObj_6BDC10 status=cleaned name=sub_1406bdc10 subsys=client_entities
void DestroyVecObj_6BDC10(Obj6BD_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_6BDC10_A;
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_6BDC10_B;
}

// @decomp va=0x1406be8c0 symbol=DestroyChildVec_6BE8C0 status=cleaned name=sub_1406be8c0 subsys=client_entities
void DestroyChildVec_6BE8C0(Obj6BE_UD1* pThis)
{
    pThis->vtbl = g_Vtbl_6BE8C0_A;
    pThis->m_Vec.m_Size = 0;
    pThis->m_Vec.m_Memory.Purge();
    if (pThis->m_pChild)
    {
        pThis->m_pChild->vtbl->Release(pThis->m_pChild);
        pThis->m_pChild = nullptr;
    }
    pThis->m_Vec.Destroy();
    pThis->vtbl = g_Vtbl_6BE8C0_B;
}

} // extern "C"
