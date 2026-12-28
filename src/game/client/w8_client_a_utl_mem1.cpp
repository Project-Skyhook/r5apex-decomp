#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client memory alloc/free, CUtlMemory purge, and beam init ops
// ---------------------------------------------------------------------------

struct IMemAlloc_UM1
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UM1* g_pMemAlloc;
extern "C" IMemAlloc_UM1* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UM1* GetMemAlloc_UM1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMemPurge_UM1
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
                GetMemAlloc_UM1()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct Entry188_UM1
{
    char                    m_szName[0x130]; // +0x00
    UtlMemPurge_UM1<1>      m_Mem;           // +0x130
    u64                     m_u148;          // +0x148
    u64                     m_u150;          // +0x150
    u8                      m_b158;          // +0x158
    u8                      pad_159[0x07];
    u64                     m_u160;          // +0x160
    u64                     m_u168;          // +0x168
    u8                      pad_170[0x18];
};

struct Vec188_UM1
{
    Entry188_UM1* m_pMemory;
    s64           m_nAlloc;
    s64           m_nGrow;
    s32           m_Size;
};

struct NestedFree_UM1
{
    u8    pad_00[0x2ee8];
    void* m_p2EE8; // +0x2ee8
    u8    pad_2ef0[0x10];
    void* m_p2F00; // +0x2f00
};

struct Owner622_UM1
{
    u8              pad_00[0x8a0];
    u8              m_bOwned; // +0x8a0
    u8              pad_8a1[0x07];
    NestedFree_UM1* m_pData;  // +0x8a8
};

struct Obj5EC_UM1
{
    u8                 pad_00[0x28];
    UtlMemPurge_UM1<8> m_Mem;  // +0x28
    s32                m_Size; // +0x40
    u8                 pad_44[0x06];
    u16                m_w4A;  // +0x4a
    u8                 pad_4c[0x04];
    void*              m_p50;  // +0x50
};

struct Obj633_UM1
{
    void*              vtbl;   // +0x00
    u8                 pad_08[0x20];
    UtlMemPurge_UM1<8> m_Mem;  // +0x28
    s32                m_Size; // +0x40
};

struct Obj646_UM1
{
    u8                 pad_00[0x100];
    u8                 m_Mutex[0x30]; // +0x100
    UtlMemPurge_UM1<1> m_Mem;         // +0x130
};

struct Obj755_UM1
{
    void* vtbl;  // +0x00
    u64   m_u08; // +0x08
    u64   m_u10; // +0x10
    u64   m_u18; // +0x18
    u64   m_u20; // +0x20
    u16   m_w28; // +0x28
    u32   m_d2A; // +0x2a (packed u16)
    u16   m_w2E; // +0x2e
    u64   m_u30; // +0x30
};

#pragma pack(push, 2)
struct Obj755Packed_UM1
{
    void* vtbl;  // +0x00
    u64   m_u08; // +0x08
    u64   m_u10; // +0x10
    u64   m_u18; // +0x18
    u64   m_u20; // +0x20
    s16   m_w28; // +0x28
    u32   m_d2A; // +0x2a
    s16   m_w2E; // +0x2e
    u64   m_u30; // +0x30
};
#pragma pack(pop)

struct Obj6B2_UM1
{
    u8   pad_00[0x04];
    s32  m_Inline; // +0x04
    s32* m_pData;  // +0x08
};

struct BeamMgr_UM1;
struct BeamMgrVtbl_UM1
{
    u8   pad_00[0x10];
    void (*InitPool)(BeamMgr_UM1* pThis); // +0x10
};
struct BeamMgr_UM1
{
    BeamMgrVtbl_UM1* vtbl;
    u8               pad_08[0x18];
    void*            m_pPool;   // +0x20
    u8               pad_28[0x10];
    s32              m_nMax;    // +0x38
};

struct IConVarSys_UM1;
struct IConVarSysVtbl_UM1
{
    u8  pad_00[0x40];
    s32 (*FindParm)(IConVarSys_UM1* pThis, const char* pszName, s32 defVal); // +0x40
};
struct IConVarSys_UM1
{
    IConVarSysVtbl_UM1* vtbl;
};

struct RegObj6CF_UM1
{
    void*          vtbl0; // +0x00
    s32            m_n08; // +0x08
    s32            pad_0c;
    void*          vtbl1; // +0x10
    RegObj6CF_UM1* m_pNext; // +0x18
    u64            m_u20; // +0x20
    u64            m_u28; // +0x28
    u64            m_u30; // +0x30
    u64            m_u38; // +0x38
    u64            m_u40; // +0x40
    u64            m_u48; // +0x48
    u32            m_d50; // +0x50
    u64            m_u54; // +0x54
    u64            m_u5C; // +0x5c
};

struct Slot74E_UM1
{
    u8    pad_00[0x18];
    void* m_pText; // +0x18
    u8    pad_20[0x10];
};

struct MsgPanel74E_UM1;
struct MsgPanel74EVtbl_UM1
{
    u8   pad_00[0x130];
    void (*SetVisible)(MsgPanel74E_UM1* pThis, bool bVis); // +0x130
};
struct MsgPanel74E_UM1
{
    MsgPanel74EVtbl_UM1* vtbl;
    u8                   pad_08[0x278];
    Slot74E_UM1          m_Slots[1023]; // +0x280
    u8                   pad_c250_gap[0x20];
};

extern "C"
{
    extern Vec188_UM1      g_Entries_645320;
    extern void*           g_Vtbl_633970[];
    extern void*           g_Vtbl_7556E0[];
    extern void            (*g_pDestroy_646410)(void* pMutex);
    extern u8              g_bCmdLine_769EF0;
    extern IConVarSys_UM1  g_CmdLine_769EF0;
    extern const char      g_szMaxBeams_769EF0[];
}

extern "C" {

// @decomp va=0x140622000 symbol=FreeNestedData_622000 status=cleaned name=sub_140622000 subsys=client_entities
void FreeNestedData_622000(Owner622_UM1* pThis)
{
    if (!pThis->m_bOwned)
        return;
    GetMemAlloc_UM1()->Free(pThis->m_pData->m_p2F00);
    pThis->m_pData->m_p2F00 = nullptr;
    GetMemAlloc_UM1()->Free(pThis->m_pData->m_p2EE8);
    GetMemAlloc_UM1()->Free(pThis->m_pData);
    pThis->m_bOwned = 0;
    pThis->m_pData = nullptr;
}

// @decomp va=0x1405ec050 symbol=ResetObj_5EC050 status=cleaned name=sub_1405ec050 subsys=client_entities
void ResetObj_5EC050(Obj5EC_UM1* pThis)
{
    if (pThis->m_w4A > 1)
        GetMemAlloc_UM1()->Free(pThis->m_p50);
    pThis->m_p50 = nullptr;
    pThis->m_Size = 0;
    pThis->m_Mem.Purge();
    pThis->m_Mem.Purge();
}

// @decomp va=0x140633970 symbol=DestroyObj_633970 status=cleaned name=sub_140633970 subsys=client_entities
extern "C" void BaseDtor_633970(void* pThis);
void DestroyObj_633970(Obj633_UM1* pThis)
{
    pThis->vtbl = g_Vtbl_633970;
    pThis->m_Size = 0;
    pThis->m_Mem.Purge();
    pThis->m_Mem.Purge();
    pThis->vtbl = g_Vtbl_7556E0;
    BaseDtor_633970(pThis);
}

// @decomp va=0x140646410 symbol=DestroyObj_646410 status=cleaned name=sub_140646410 subsys=client_entities
void DestroyObj_646410(Obj646_UM1* pThis)
{
    pThis->m_Mem.Purge();
    g_pDestroy_646410(pThis->m_Mutex);
}

// @decomp va=0x1406b2d20 symbol=AllocSmallBuf_6B2D20 status=cleaned name=sub_1406b2d20 subsys=client_entities
void AllocSmallBuf_6B2D20(Obj6B2_UM1* pThis, s32 nCount)
{
    if (nCount == 0)
        return;
    if (nCount == 1)
    {
        pThis->m_pData = &pThis->m_Inline;
        return;
    }
    pThis->m_pData = static_cast<s32*>(GetMemAlloc_UM1()->Alloc(static_cast<size_t>(nCount) * sizeof(s32)));
}

} // extern "C"
