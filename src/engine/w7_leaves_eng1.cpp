// Source Engine Core: Leaf utility, client query, and linked-list unlink functions

#include "tier0/platform.h"

struct Vec3_LE { f32 x, y, z; };

struct HandleSlot_LE
{
    u8  m_pad00[0x14];
    u32 m_nHandle14;
    u8  m_pad18[0x560];
};
static_assert(sizeof(HandleSlot_LE) == 0x578, "HandleSlot_LE");

struct HandleEntry_LE
{
    void* m_p00;
    s32*  m_pState08;
};

struct ClientInfo_LE
{
    char m_c00;
    char m_c01;
    u8   m_pad02[2];
    s32  m_nVal04;
};

struct ClientSlot_LE
{
    u8  m_pad00[0x340];
    u8  m_bSelfListen340;
    u8  m_pad341[3];
    u32 m_nListenBits344[0x4A4C0 / 4 - 0x344 / 4];
};
static_assert(sizeof(ClientSlot_LE) == 0x4A4C0, "ClientSlot_LE");

struct ClientSlotSelf_LE
{
    u8  m_pad00[0x410];
    s32 m_nEntIdx410;
    u8  m_pad414[0x4A4C0 - 0x414];
};
static_assert(sizeof(ClientSlotSelf_LE) == 0x4A4C0, "ClientSlotSelf_LE");

#pragma pack(push, 4)
struct NetAddr_LE
{
    s32 m_type;
    u64 m_q04;
    u64 m_q0C;
};
#pragma pack(pop)

struct AlignObj_LE
{
    u8   m_pad00[0x10];
    u64  m_nSize10;
    u8   m_pad18[0x10];
    u8*  m_pBase28;
    u64  m_nCookie30;
};

struct RatioObj_LE
{
    u8  m_pad00[0xE60];
    u64 m_nTotalE60;
    u8  m_padE68[0xC18];
    s32 m_nCount1A80;
};

struct RemapObj_LE
{
    u8  m_pad00[0x40];
    f32 m_fl40;
    f32 m_fl44;
    f32 m_fl48;
    f32 m_fl4C;
};

struct BlockNode_LE
{
    BlockNode_LE* m_pNext;
    s64           m_nCount;
    u8            m_Data[1];
};

struct BlockIter_LE
{
    BlockNode_LE* m_pNode;
    s64           m_nIdx;
};

struct UtlLL32Node_LE
{
    u8  m_data[0x18];
    u32 m_Prev;
    u32 m_Next;
};
static_assert(sizeof(UtlLL32Node_LE) == 0x20, "UtlLL32Node_LE");

struct UtlLL32_LE
{
    UtlLL32Node_LE* m_pMem;
    u32             m_nAlloc;
    u8              m_pad0C[0x0C];
    s32             m_Head;
    s32             m_Tail;
    u8              m_pad20[4];
    s32             m_Count;
    u8              m_pad28[4];
    u32             m_MaxElem;
};

template <size_t Stride>
struct UtlLL16Node_LE
{
    u8  m_data[Stride - 8];
    u16 m_Prev;
    u16 m_Next;
    u32 m_padEnd;
};

template <size_t Stride>
struct UtlLL16_LE
{
    UtlLL16Node_LE<Stride>* m_pMem;
    u16                     m_nAlloc;
    u8                      m_pad0A[0x0E];
    u16                     m_Head;
    u16                     m_Tail;
    u16                     m_pad1C;
    u16                     m_Count;
    u16                     m_pad20;
    u16                     m_MaxElem;
};

struct UtlLL16GlobNode_LE
{
    u8  m_data[0x20];
    u16 m_Prev;
    u16 m_Next;
    u32 m_pad24;
};
static_assert(sizeof(UtlLL16GlobNode_LE) == 0x28, "UtlLL16GlobNode_LE");

struct UtlLL16Glob_LE
{
    UtlLL16GlobNode_LE* m_pMem;    // +0x00
    u16                 m_nAlloc;  // +0x08
    u8                  m_pad0A[0x0E];
    u16                 m_Head;    // +0x18
    u16                 m_Tail;    // +0x1A
    u16                 m_pad1C;   // +0x1C
    u16                 m_Count;   // +0x1E
    u16                 m_pad20;   // +0x20
    u16                 m_MaxElem; // +0x22
};

extern "C" {
extern f32 g_flViewFov_LE;
extern u32 g_nViewFlags_LE;
extern Vec3_LE g_vecViewOrigin_LE;

extern u64 g_nLocalHost1_A;
extern u64 g_nLocalHost1_B;
extern u64 g_nLocalHost2_A;
extern u64 g_nLocalHost2_B;

extern u64 g_nAlignCookie_LE;

extern u64            g_nClientCountA_LE;
extern ClientInfo_LE* g_pClientsA_LE[];
extern u64            g_nClientCountB_LE;
extern ClientInfo_LE* g_pClientsB_LE[];

extern s32            g_nViewCoordX_LE;
extern s32            g_nViewCoordY_LE;
extern s32            g_nViewCoordZ_LE;
extern u32            g_hViewTarget_LE;
extern HandleSlot_LE  g_HandleSlots_LE[];
extern HandleEntry_LE g_HandleEntries_LE[];

extern s32            g_nMaxClients_LE;
extern ClientSlot_LE  g_ClientSlots_LE[];

extern UtlLL16Glob_LE g_LLGlob40_LE;

// @decomp va=0x140200e90 symbol=CEngineClient_v440 status=matched name=CEngineClient::vfunc_440 subsys=engine_core
s32 CEngineClient_v440(void*, s32 nVal)
{
    s32 best = -1;
    for (u64 i = 0; i < g_nClientCountA_LE; ++i)
    {
        ClientInfo_LE* p = g_pClientsA_LE[i];
        if (p && p->m_c00 && p->m_nVal04 < nVal)
            best = p->m_nVal04;
    }
    return best;
}

// @decomp va=0x140201180 symbol=CEngineClient_v449 status=matched name=CEngineClient::vfunc_449 subsys=engine_core
s32 CEngineClient_v449(void*, s32 nVal)
{
    s32 best = -1;
    for (u64 i = 0; i < g_nClientCountB_LE; ++i)
    {
        ClientInfo_LE* p = g_pClientsB_LE[i];
        if (p && p->m_c00 && p->m_nVal04 < nVal)
            best = p->m_nVal04;
    }
    return best;
}

// @decomp va=0x1402635c0 symbol=RatioObj_GetRatio status=matched name=sub_1402635c0 subsys=engine_core
f32 RatioObj_GetRatio(const RatioObj_LE* p)
{
    if (p->m_nTotalE60 == 0 && p->m_nCount1A80 == 0)
        return 0.0f;
    return (f32)p->m_nCount1A80 / (f32)(p->m_nTotalE60 + (u64)(s64)p->m_nCount1A80);
}

// @decomp va=0x140200c90 symbol=CEngineClient_v431 status=matched name=CEngineClient::vfunc_431 subsys=engine_core
bool CEngineClient_v431(void*, s32* pX, s32* pY, s32* pZ, bool* pOut)
{
    *pX = g_nViewCoordX_LE;
    *pY = g_nViewCoordY_LE;
    *pZ = g_nViewCoordZ_LE;
    u32 h = g_hViewTarget_LE;
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_HandleSlots_LE[idx].m_nHandle14 == h)
    {
        HandleEntry_LE* pEnt = &g_HandleEntries_LE[idx];
        if (pEnt)
        {
            *pOut = (*pEnt->m_pState08 != 2);
            return true;
        }
    }
    *pOut = false;
    return true;
}

} // extern "C"
