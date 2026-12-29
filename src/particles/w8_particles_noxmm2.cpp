// Wave 8 clean pure-integer functions (batch 2): studio model, sparse graph, quadtree, scripted vars.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

extern "C" void ErrorNX2(const char* fmt, ...);
extern "C" void LockStudioNX2(void* pEnt);
extern "C" s32 FindSeqNX2(void* pHdr, s32 nAct, void* pArg);
extern "C" s32 FindByName1NX2(void* pEnt, const char* pszName);
extern "C" s32 FindByName2NX2(void* pHdr, const char* pszName);
extern "C" s32 LookupVarIdxNX2(void* pEnt, const char* pszName);
extern "C" s32 LookupVarIdxPairNX2(const char* pszName, u8* pIsGlobal);
extern "C" void UnlinkQNodeNX2(void* pNode);
extern "C" bool CheckTeamRelNX2(s32 a, s32 b);
extern "C" void DetachParentNX2(void* pParent, void* pChild);
extern "C" void Dtor12F8NX2(void* pSub);
extern "C" void BaseDtorNX2(void* pThis);

struct EntInfoNX2
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

extern EntInfoNX2 g_EntListNX2[];

__forceinline void* ResolveHandleNX2(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    EntInfoNX2* pInfo = &g_EntListNX2[idx];
    if (pInfo->m_nSerial == (h >> 16))
        return pInfo->m_pEntity;
    return nullptr;
}

struct MdlCacheVtblNX2
{
    u8 _pad00[0x08];
    void* (*GetModel)(void* pSelf, s32 nIdx);
};

extern MdlCacheVtblNX2** g_ppMdlCacheNX2;

struct StudioHdrNX2
{
    u8 _pad00[0xe0];
    s32 m_nStrTblSize;      // +0xe0
    s32 m_nStrTblCount;     // +0xe4
    s32 m_nStrTblOfs;       // +0xe8
    s32 m_nGroupCount;      // +0xec
    s32 m_nGroupOfs;        // +0xf0
};

struct StudioPtrNX2
{
    u8 _pad00[0x08];
    StudioHdrNX2* m_pHdr;   // +0x08
};

struct AnimEntNX2
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _padE0[0xa54];
    s32 m_nSeed;            // +0xb34
    u8 _padB38[0x4a0];
    StudioPtrNX2* m_pStudio;// +0xfd8
};

__forceinline StudioPtrNX2* GetModelPtrNX2(AnimEntNX2* pEnt)
{
    if (!pEnt->m_pStudio)
    {
        s32 nIdx = pEnt->m_nModelIdx;
        if ((*g_ppMdlCacheNX2)->GetModel(g_ppMdlCacheNX2, nIdx))
            LockStudioNX2(pEnt);
    }
    if (pEnt->m_pStudio && pEnt->m_pStudio->m_pHdr)
        return pEnt->m_pStudio;
    return nullptr;
}

struct GroupDescNX2
{
    s32 m_n00;
    s32 m_nCount;           // +0x04
    s32 m_nDiv;             // +0x08
    s32 m_nEntryOfs;        // +0x0c
}; // 0x10

extern const char g_EmptyStrNX2[];

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b4f390 (223B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4f930 (223B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4f860 (196B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f860 symbol=AnimEnt_GetSubModelIdxNX2 status=cleaned name=AnimEnt_GetSubModelIdxNX2 subsys=particles
s32 AnimEnt_GetSubModelIdxNX2(AnimEntNX2* pEnt, s32 nGroup)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        ErrorNX2("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return -1;
    }
    GroupDescNX2* pGroup = (GroupDescNX2*)((u8*)pStudio->m_pHdr + pStudio->m_pHdr->m_nGroupOfs) + nGroup;
    s32 nIdx = 0;
    if (pGroup->m_nCount > 1)
        nIdx = (pEnt->m_nSeed / pGroup->m_nDiv) % pGroup->m_nCount;
    return nIdx;
}

// ---------------------------------------------------------------------------
// 0x140b4f7b0 (171B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4f7b0 symbol=AnimEnt_FindSeqInGroupNX2 status=cleaned name=AnimEnt_FindSeqInGroupNX2 subsys=particles
s32 AnimEnt_FindSeqInGroupNX2(AnimEntNX2* pEnt, s32 nGroup, void* pArg)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (nGroup < 0 || nGroup >= pStudio->m_pHdr->m_nGroupCount)
    {
        ErrorNX2("Body group index must be in [0, %i)", pStudio->m_pHdr->m_nGroupCount);
        return -1;
    }
    return FindSeqNX2(pStudio, nGroup, pArg);
}

// ---------------------------------------------------------------------------
// 0x140b4b800 (119B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4b800 symbol=AnimEnt_HasName1NX2 status=cleaned name=AnimEnt_HasName1NX2 subsys=particles
bool AnimEnt_HasName1NX2(AnimEntNX2* pEnt, const char* pszName)
{
    if (!GetModelPtrNX2(pEnt))
        return false;
    return FindByName1NX2(pEnt, pszName) != -1;
}

// ---------------------------------------------------------------------------
// 0x140b4b880 (116B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b4b880 symbol=AnimEnt_HasName2NX2 status=cleaned name=AnimEnt_HasName2NX2 subsys=particles
bool AnimEnt_HasName2NX2(AnimEntNX2* pEnt, const char* pszName)
{
    StudioPtrNX2* pStudio = GetModelPtrNX2(pEnt);
    if (!pStudio)
        return false;
    return FindByName2NX2(pStudio, pszName) != -1;
}

// ---------------------------------------------------------------------------
// 0x140b51c60 (286B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f6c360 (331B), 0x140f6c240 (282B), 0x140f6c130 (264B) — sparse edge graph
// ---------------------------------------------------------------------------
struct EdgeNodeNX2
{
    u16 a;          // +0x00
    u16 b;          // +0x02
    u16 nextA;      // +0x04
    u16 nextB;      // +0x06
}; // 8

struct EdgeGraphNX2
{
    s32 m_nNodeCount;       // +0x00
    EdgeNodeNX2 m_Edges[1]; // +0x04 (offset 0x2584 = 0x04 + 0x2580 -> 0x4b0 edges)
    // m_nFreeHead at +0x2584
    // m_nEdgeCount at +0x2588
    // m_Heads at +0x258c
};

__forceinline EdgeNodeNX2* GraphEdgesNX2(EdgeGraphNX2* g) { return g->m_Edges; }
__forceinline u16& GraphFreeHeadNX2(EdgeGraphNX2* g) { return *(u16*)((u8*)g + 0x2584); }
__forceinline s32& GraphEdgeCountNX2(EdgeGraphNX2* g) { return *(s32*)((u8*)g + 0x2588); }
__forceinline u16* GraphHeadsNX2(EdgeGraphNX2* g) { return (u16*)((u8*)g + 0x258c); }




// ---------------------------------------------------------------------------
// 0x140f6a120 (310B) Quadtree node insert
// ---------------------------------------------------------------------------
struct QTreeNodeNX2
{
    s16 m_nChildren[4];     // +0x00 (m_nChildren[0] == -2 means leaf)
    u32 m_nMinX;            // +0x08
    u32 m_nMinY;            // +0x0c
    u32 m_nMaxX;            // +0x10
    u32 m_nMaxY;            // +0x14
    u32 m_nMidX;            // +0x18
    u32 m_nMidY;            // +0x1c
    struct QItemNX2* m_pHead; // +0x20
}; // 0x28

struct QItemNX2
{
    u32 m_nMinX;            // +0x00
    u8 _pad04[0x04];
    u32 m_nMinY;            // +0x08
    u8 _pad0c[0x44];
    u32 m_nMaxX;            // +0x50
    u8 _pad54[0x04];
    u32 m_nMaxY;            // +0x58
    u8 _pad5c[0x44];
    QItemNX2* m_pNext;      // +0xa0
    QItemNX2* m_pPrev;      // +0xa8
    s16 m_nNode;            // +0xb0
};

struct QTreeNX2
{
    u8 _pad00[0x18];
    QTreeNodeNX2* m_pNodes; // +0x18
    s32 m_nRoot;            // +0x20
};


// ---------------------------------------------------------------------------
// 0x140b62920 (287B), 0x140bfa530 (287B), 0x140b62cb0 (255B), 0x140bfa8e0 (253B)
// ---------------------------------------------------------------------------
struct ScriptVarDescNX2
{
    u8 _pad00[0x08];
    s32 m_nClass;           // +0x08
    s32 m_nType;            // +0x0c
    s32 m_nIndex;           // +0x10
    u8 _pad14[0x0c];
}; // 0x20

struct ScriptVarVtblNX2
{
    u8 _pad00[0x8c8];
    bool (*GetBool)(void* pSelf, s32 nIdx);
    u8 _pad8D0[0x18];
    u32* (*GetHandle)(void* pSelf, u32* pOut, s32 nIdx);
};

struct ScriptEnt49CNX2
{
    u8 _pad00[0x49c];
    u32 m_hTarget;          // +0x49c
};

struct ScriptEnt7A80NX2
{
    u8 _pad00[0x7a80];
    u32 m_hTarget0;         // +0x7a80
    u32 m_hTarget1;         // +0x7a84
};

extern ScriptVarDescNX2 g_VarDescsNX2[];
extern u8 g_VarDefaultsNX2[]; // stride 0x108





// ---------------------------------------------------------------------------
// 0x140bf2190 (331B)
// ---------------------------------------------------------------------------
struct RelTargetNX2
{
    u8 _pad00[0x3a0];
    u32 m_hOwner;           // +0x3a0
    u8 _pad3a4[0x1f0];
    s32 m_nTeam;            // +0x594
    u8 _pad598[0x88];
    u32 m_hSelfRef;         // +0x620
    u32 m_fMask;            // +0x624
};

struct RelSelfNX2
{
    u8 _pad00[0x594];
    s32 m_nTeam;            // +0x594
    u8 _pad598[0x5970];
    u8* m_pState;           // +0x5f08
};

extern u32 g_nFlagOfsNX2;
extern u32 g_nModeOfsNX2;


// ---------------------------------------------------------------------------
// 0x140bb6920 (288B)
// ---------------------------------------------------------------------------
struct TeamTableNX2
{
    u8 _pad00[0x8028];
    u64 m_BitsA[2];         // +0x8028
    u64 m_BitsB[2];         // +0x8038
};

struct TeamGlobalsNX2
{
    u8 _pad00[0x8022];
    u8 m_bFFA;              // +0x8022
};

extern TeamTableNX2 g_TeamTableNX2;
extern TeamGlobalsNX2* g_pTeamGlobalsNX2;


// ---------------------------------------------------------------------------
// 0x140b7a540 (111B) CPropDoor::vfunc_134
// ---------------------------------------------------------------------------
struct PropDoorNX2
{
    u8 _pad00[0x12f8];
    u8 m_Sub12f8[0xdc];     // +0x12f8
    u32 m_hParent;          // +0x13d4
};


} // extern "C"
