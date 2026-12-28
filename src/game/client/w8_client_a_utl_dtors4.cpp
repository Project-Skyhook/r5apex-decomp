#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client container cleanup and multi-vector destructors
// ---------------------------------------------------------------------------

struct IMemAlloc_UD4
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UD4* g_pMemAlloc;
extern "C" IMemAlloc_UD4* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UD4* GetMemAlloc_UD4()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem64_UD4
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_UD4()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec64_UD4
{
    UtlMem64_UD4 m_Memory; // +0x00
    s32          m_Size;   // +0x18

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct PoolNode_UD4
{
    u8  pad_00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
};

struct Obj5D6_UD4
{
    void*         vtbl;     // +0x00
    PoolNode_UD4* m_pNodes; // +0x08
    s64           m_nAlloc; // +0x10
    s64           m_nGrow;  // +0x18
    u16           m_nHead;  // +0x20
    u16           m_nTail;  // +0x22
    u16           m_nFree;  // +0x24
    u16           m_nCount; // +0x26
    u16           pad_28;
    u16           m_nMax;   // +0x2a
    u8            pad_2c[0x0c];
    UtlVec64_UD4  m_Vec;    // +0x38
};

struct SubVecElem_UD4
{
    UtlVec64_UD4 m_Vec; // +0x00
    u8           pad_1c[0x04];
    u8*          m_pObj; // +0x20
};

struct EntLink_UD4
{
    EntLink_UD4*  m_pNext;  // +0x00
    EntLink_UD4*  m_pPrev;  // +0x08
    u8*           m_pOwner; // +0x10
};

struct Ent642_UD4
{
    void*        vtbl0; // +0x00
    u64          pad08;
    void*        vtbl1; // +0x10
    void*        vtbl2; // +0x18
    void*        vtbl3; // +0x20
    void*        vtbl4; // +0x28
    u8           pad_30[0x800];
    UtlVec64_UD4 m_Vec; // +0x830
    u8           pad_84c[0x1bd];
    u8           m_bActive; // +0xa09
    u8           pad_a0a[0x9e];
    EntLink_UD4  m_Link;    // +0xaa8
};

struct LeafSys_UD4
{
    u8           pad_00[0x08];
    UtlMem64_UD4 m_Mem08;       // +0x08
    s32          m_nCount20;    // +0x20
    u8           pad_24[0x0c];
    u32          m_nBitsCount;  // +0x30
    u32          pad_34;
    u64          m_Bits[1];     // +0x38
};

struct TreeNode6BA_UD4
{
    s32          m_nLeft;  // +0x00
    s32          m_nRight; // +0x04
    u8           pad_08[0x10];
    UtlVec64_UD4 m_Vec;    // +0x18 (size 0x20 -> total 0x38!)
};

struct Tree6BA_UD4
{
    u8               pad_00[0x08];
    TreeNode6BA_UD4* m_pNodes;     // +0x08
    s32              m_nTotal;     // +0x10
    u8               pad_14[0x0c];
    s32              m_nRoot;      // +0x20
    s32              m_nCount;     // +0x24
    s32              m_nFreeHead;  // +0x28
    s32              m_nMaxUsed;   // +0x2c
};

struct Obj5C5_UD4
{
    void*        vtbl0; // +0x00
    u8           pad_08[0x280050];
    void*        vtbl1; // +0x280058
    UtlVec64_UD4 m_Vec; // +0x280060 (size 0x20 -> ends 0x280080)
    u8           pad_280080[0x100010];
    UtlMem64_UD4 m_Mem38; // +0x380090
};

struct Item70A_UD4
{
    u8    pad_00[0x18];
    void* m_pBuf; // +0x18
};

struct Bucket70A_UD4
{
    u8           pad_00[0x4fd8];
    UtlVec64_UD4 m_Vec; // +0x4fd8
};

struct Vec70A_UD4
{
    Bucket70A_UD4** m_pMemory; // +0x00
    s64             m_nAlloc;  // +0x08
    s64             m_nGrow;   // +0x10
    s32             m_Size;    // +0x18
};

struct Node5EB_UD4;
struct Node5EBVtbl_UD4
{
    u8   pad_00[0x160];
    void (*Unregister)(Node5EB_UD4* pThis, void* pArg); // +0x160
};
struct Node5EB_UD4
{
    Node5EBVtbl_UD4* vtbl;
};

struct Obj5EB_UD4
{
    u8           pad_00[0x18];
    UtlVec64_UD4 m_Vec;   // +0x18 (size 0x20 -> ends 0x38)
    u8           pad_38[0x820];
    void*        m_p858;  // +0x858
    u8           pad_860[0x10];
    Node5EB_UD4* m_pNode; // +0x870
    u8           pad_878[0x14];
    s32          m_n88C;  // +0x88c
};

struct HashTbl69B_UD4
{
    UtlMem64_UD4 m_MemA;    // +0x00
    UtlMem64_UD4 m_MemB;    // +0x18
    u8           pad_30[0x18];
    void*        m_pExtra;  // +0x48
};

struct GlobalVecPtr_UD4
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    s32    m_Size;    // +0x18
};

extern "C"
{
    extern void* g_Vt_5D6_0[];
    extern void* g_Vt_5D6_1[];
    extern void* g_Vt_5D6_2[];
    void BaseDtor_83B410(void* pThis);

    void TreeDtor_6B2DF0(void* p);
    void TreeDtor_6B2E80(void* p);

    s32* GetNode_6BA860(Tree6BA_UD4* pTree, s32 idx);

    extern void* g_Vt_642_0[];
    extern void* g_Vt_642_1[];
    extern void* g_Vt_642_2[];
    extern void* g_Vt_642_3[];
    extern void* g_Vt_642_4[];
    void EntPreDtor_6437E0(void* pThis);
    bool CheckFlag_B18CA0(void* pObj);
    void EntBaseDtor_616890(void* pThis);

    extern void* g_Vt_5C5_0[];
    extern void* g_Vt_5C5_1[];
    void SubCleanup_5C5B40(void* pThis);
    void VecCleanup_6B3190(void* p);
    void BaseDtor_801CE0(void* pThis);

    void FreeSized_117FCF0(void* p, size_t sz);

    void Unreg_33F180(s32 id, void* pArg);

    void HashCleanupA_6B3790(void* p);
    void HashCleanupB_6B7A60(void* p);
    extern HashTbl69B_UD4 g_HashTbl_69B;

    extern void* g_Vt_6F0[];
    extern GlobalVecPtr_UD4 g_HudListA_6F0;
    extern GlobalVecPtr_UD4 g_HudListB_6F0;
    extern u8 g_TypeA_6F0[];
    extern u8 g_TypeB_6F0[];
    void* DynamicCast_119FA5C(void* p, s32 vfdelta, void* pSrc, void* pDst, s32 isRef);
}

extern "C" {

// @decomp va=0x1405c5a00 symbol=DestroyObj_5C5A00 status=cleaned name=sub_1405c5a00 subsys=client_entities
void DestroyObj_5C5A00(Obj5C5_UD4* pThis)
{
    pThis->vtbl0 = g_Vt_5C5_0;
    pThis->vtbl1 = g_Vt_5C5_1;
    SubCleanup_5C5B40(pThis);
    VecCleanup_6B3190(&pThis->m_Mem38);
    pThis->m_Mem38.Purge();
    pThis->m_Vec.Destroy();
    BaseDtor_801CE0(pThis);
}

// @decomp va=0x14069b0b0 symbol=DestroyGlobalHash_69B0B0 status=cleaned name=sub_14069b0b0 subsys=client_entities
void DestroyGlobalHash_69B0B0()
{
    HashCleanupA_6B3790(&g_HashTbl_69B.m_MemA);
    if (g_HashTbl_69B.m_pExtra)
        GetMemAlloc_UD4()->Free(g_HashTbl_69B.m_pExtra);
    HashCleanupB_6B7A60(&g_HashTbl_69B.m_MemB);
    g_HashTbl_69B.m_MemB.Purge();
    g_HashTbl_69B.m_MemA.Purge();
}

// @decomp va=0x1405ebe90 symbol=DestroyObj_5EBE90 status=cleaned name=sub_1405ebe90 subsys=client_entities
void* DestroyObj_5EBE90(Obj5EB_UD4* pThis)
{
    Unreg_33F180(pThis->m_n88C, pThis->m_p858);
    pThis->m_p858 = nullptr;
    if (pThis->m_pNode)
        pThis->m_pNode->vtbl->Unregister(pThis->m_pNode, pThis);
    pThis->m_Vec.Destroy();
    FreeSized_117FCF0(pThis, 0x890);
    return pThis;
}

} // extern "C"
