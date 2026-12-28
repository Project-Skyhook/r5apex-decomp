// Source Engine Core: Additional leaf queries, allocator checks, and struct ops

#include "tier0/platform.h"

struct ClientInfo_E2
{
    char m_c00;
    char m_c01;
    u8   m_pad02[2];
    s32  m_nVal04;
};

struct SpanMgr16K_E2
{
    u8  m_pad00[0xF0048];
    u64 m_nBase;
};

struct SpanMgr64K_E2
{
    u8  m_pad00[0x8048];
    u64 m_nBase;
};

struct CStdMemAlloc_E2
{
    void**          m_vtable;      // +0x0000
    u8              m_pad0008[0x10C8];
    SpanMgr16K_E2*  m_pMgr16K;     // +0x10D0
    u8              m_pad10D8[0x10C8];
    SpanMgr64K_E2*  m_pMgr64K;     // +0x21A0
};

struct ClientEntEntry_E2
{
    u8   m_pad00[0x48];
    u16  m_nKey48;
    u8   m_pad4A[6];
    void* m_pVal50;
};
static_assert(sizeof(ClientEntEntry_E2) == 0x58, "ClientEntEntry_E2");

struct ClientEntList_E2
{
    u8                 m_pad00[0x160];
    ClientEntEntry_E2* m_pEntries160;
    s32                m_nCount168;
};

struct NetMsg30_E2
{
    u8   m_pad00[0x20];
    u32  m_nA20;
    u32  m_nB24;
    u16* m_pData28;
};

struct ModelElem24_E2
{
    u8    m_pad00[0x10];
    void* m_pObj10;
};
static_assert(sizeof(ModelElem24_E2) == 0x18, "ModelElem24_E2");

struct ModelHolder_E2
{
    u8              m_pad00[0x78];
    ModelElem24_E2* m_pElems78;
};

struct ModelNode_E2
{
    u8              m_pad00[0x140];
    ModelHolder_E2* m_pHolder140;
    u32             m_nStart148;
    u32             m_nCount14C;
};

struct IModelObj_E2
{
    virtual void* GetVal() = 0;
};

struct NetChanStats_E2
{
    u8  m_pad00[0x22C];
    s16 m_nSeq22C;
};

struct NetChanFlow_E2
{
    u8  m_pad00[0xA24];
    s32 m_nChokedA24;
    f32 m_flLatencyA28;
};

struct Struct1B0_E2
{
    u8  m_pad00[0x38];
    u32 m_a38;
    u32 m_a3C;
    u32 m_a40;
    u8  m_vec44[16];
    u8  m_pad54[0x1C];
    u32 m_nZero70;
    u8  m_pad74[0x18];
    u32 m_nZero8C;
    u8  m_pad90[4];
    u32 m_b94;
    u32 m_b98;
    u32 m_b9C;
    u8  m_padA0[0xAC];
    u32 m_out14C;
    u32 m_out150;
    u32 m_out154;
    u8  m_outVec158[16];
    u64 m_zero168;
    u64 m_zero170;
    u64 m_zero178;
    u32 m_zero180;
    u8  m_pad184[0x1C];
    u32 m_outB1A0;
    u32 m_outB1A4;
    u32 m_outB1A8;
    f32 m_flVal1AC;
};

struct BlockNode70_E2
{
    BlockNode70_E2* m_pNext;
    s64             m_nCount;
    u8              m_Data[1];
};

struct BlockIter70_E2
{
    BlockNode70_E2* m_pNode;
    s64             m_nIdx;
};

struct Vec3_E2 { f32 x, y, z; };

struct StudioRenderLight_E2
{
    u8      m_pad00[8];
    Vec3_E2 m_v08;
    Vec3_E2 m_v14;
    Vec3_E2 m_v20;
    Vec3_E2 m_v2C;
    f32     m_fl38;
    f32     m_fl3C;
    u8      m_pad40[0x114];
    s32     m_n154;
};

struct BikDictEntry_E2
{
    u8          m_pad00[8];
    const char* m_pszName08;
};

struct BikDictNode_E2
{
    BikDictEntry_E2* m_pEntry00;
    u16              m_pad08;
    u16              m_Next0A;
    u32              m_pad0C;
};
static_assert(sizeof(BikDictNode_E2) == 0x10, "BikDictNode_E2");

struct CBik_E2
{
    u8              m_pad00[0x38];
    BikDictNode_E2* m_pNodes38;
    u8              m_pad40[0x10];
    u16             m_Head50;
};

struct LockSlot40_E2
{
    u8  m_pad00[0x10];
    s32 m_nOwner10;
    u8  m_pad14[0x14];
};
static_assert(sizeof(LockSlot40_E2) == 0x28, "LockSlot40_E2");

struct LockReq_E2
{
    u8  m_pad00[8];
    s32 m_nIdx08;
    u8  m_bLock0C;
};

extern "C" {
extern u64            g_nClientCountC_E2;
extern ClientInfo_E2* g_pClientsC_E2[];
extern ClientEntList_E2* g_pClientEntList_E2;
extern u32            g_nMsgOutA_E2;
extern u32            g_nMsgOutB_E2;
extern s32            g_nMsgShortCount_E2;
extern u16*           g_pMsgShorts_E2;
extern u32            g_HashTbl_E2[256];
extern u8*            g_pNetChan_E2;
extern LockSlot40_E2  g_LockSlots_E2[];

void* MemAlloc_Realloc16K_E2(void* pSubHeap, void* pMem, size_t nSize);
void* MemAlloc_Realloc64K_E2(void* pSubHeap, void* pMem, size_t nSize);
void* MemAlloc_ReallocCRT_E2(void* pMem, size_t nSize);

// @decomp va=0x140462770 symbol=CStdMemAlloc_v38 status=matched name=CStdMemAlloc::vfunc_38 subsys=engine_core
bool CStdMemAlloc_v38(const CStdMemAlloc_E2* pThis, const void* pMem)
{
    u64 base16 = pThis->m_pMgr16K->m_nBase;
    if ((u64)pMem >= base16 && (s64)((u64)pMem - base16) < 0xF000000)
        return true;
    u64 base64 = pThis->m_pMgr64K->m_nBase;
    if ((u64)pMem >= base64 && (s64)((u64)pMem - base64) < 0x2000000)
        return true;
    return false;
}

// @decomp va=0x14028d5a0 symbol=CClientState_v30 status=matched name=CClientState::vfunc_30 subsys=engine_core
bool CClientState_v30(void*, const NetMsg30_E2* pMsg)
{
    g_nMsgOutA_E2 = pMsg->m_nA20;
    g_nMsgOutB_E2 = pMsg->m_nB24;
    for (s32 i = 0; i < g_nMsgShortCount_E2; ++i)
        g_pMsgShorts_E2[i] = pMsg->m_pData28[i];
    return true;
}

} // extern "C"
