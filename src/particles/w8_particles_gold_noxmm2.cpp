// Wave 8 clean low-call pure-integer particle, entity, tree, and Squirrel helpers (batch 2).
// @decomp-flags /fp:precise

#include "tier0/platform.h"

extern "C" void WarnGN2(const char* fmt, ...);
extern "C" s32 StrCmpGN2(const char* a, const char* b);
extern "C" void DtorNodeGN2(void* pNode);
extern "C" void FreeSizedGN2(void* pMem, size_t nBytes);
extern "C" void* GetListHeadGN2(void* pSys, void* pEnt);
extern "C" void OnUnlinkGN2(void* pEnt, void* pOther);
extern "C" void ClearListGN2(void* pEnt, s32 nZero);
extern "C" s32 DispatchHashGN2(s32 nA, u32 nTag, s32 nZero);
extern "C" s32 ThrowErrGN2(void* pVM, const char* pszMsg);
extern "C" void ResizeVecGN2(void* pVec, s32 nSize, const void* pFill);
extern "C" void AfterResizeGN2(void* pArr);
extern "C" void GetCPPosGN2(void* pCtx, s32 nCP, bool bFlag, f32* pOut);
extern "C" void DirToAnglesGN2(const f32* pDir, f32* pAng, f32* pOther);
extern "C" void SetCPTransformGN2(void* pCtx, s32 nCP, const f32* pPos, const f32* pAng, const f32* pOther);
extern "C" u16 MapFindGN2(void* pMap, const void* pKey);
extern "C" void* MapElemGN2(void* pMap, u16 nIdx);
extern "C" void MapUnlinkGN2(void* pMap, u16 nIdx);
extern "C" void FreeEntryGN2(void* pEntry);
extern "C" s32 FindEntryGN2(void* pThis, const char* pszName);
extern "C" const char* AllocSymGN2(void* pTbl, const char* pszName);
extern "C" void GrowVecGN2(void* pVec, s32 nCount);
extern "C" u8 CheckEntFlagGN2(void* pEnt, s32 nZero);
extern "C" void NotifyEntGN2(void* pTarget, void* pSrc, void* pSrc2, s32 nFlags);
extern "C" s32 LookupIntKeyGN2(void* pKey, u8* pOutFlag);
extern "C" void GetIntFieldGN2(void* pEnt, void* pKey, s32 nIdx, s32* pOut);
extern "C" void GetDefaultIntGN2(void* pKey, s32 nIdx, s32* pOut);
extern "C" void SQCheckArgsGN2(void* pVM, s32 nIdx);
extern "C" void SQToStringGN2(void* pVM, s32 nIdx, void* pOut);
extern "C" void SQSprintfGN2(void* pVM, const char* pszFmt, const char* pszCat, const char* pszStr);
extern "C" void* FindByNameGN2(void* pPlayer, const char* pszName, void* pPrev);
extern "C" void RemoveByNameGN2(const char* pszEmpty, s32 nZero, void* pEnt, s32 nZero2);
extern "C" void GetFieldExGN2(void* pEnt, s32 nId, void* pOutA, void* pOutB);

struct EntInfoGN2
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

struct GlobalsGN2
{
    u8 _pad00[0x10];
    s32 curtime_bits;       // +0x10
    u8 _pad14[0x20];
    s32 maxClients;         // +0x34
    u8 _pad38[0x40];
    u8* m_pSlots;           // +0x78
};

struct DispatchVtblGN2
{
    void (*SetHash)(void* pSelf, s32 nHash);
    u8 _pad08[0x10];
    s32 (*Run)(void* pSelf, s32 nZero, s32 nArg);
};

extern EntInfoGN2 g_EntListGN2[];
extern GlobalsGN2* g_pGlobalsGN2;
extern s32 g_nClientIdxGN2;
extern void* g_pSys1GN2;
extern void* g_pSys2GN2;
extern DispatchVtblGN2** g_ppDispAGN2;
extern DispatchVtblGN2* g_pDispBGN2;
extern u8 g_SymTableGN2;
extern const char g_szEmptyGN2[];

__forceinline void* ResolveHandleGN2(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfoGN2* info = &g_EntListGN2[h & 0xFFFFu];
    if (info->m_nSerial == (h >> 16))
        return info->m_pEntity;
    return nullptr;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b2a320 (94B) std::_Tree::_Erase (node size 0x78)
// ---------------------------------------------------------------------------
struct TreeNode78GN2
{
    TreeNode78GN2* left;    // +0x00
    TreeNode78GN2* parent;  // +0x08
    TreeNode78GN2* right;   // +0x10
    u8 color;               // +0x18
    u8 isNil;               // +0x19
    u8 _pad1a[0x0e];
    u8 data[0x50];          // +0x28
}; // 0x78

// @decomp va=0x140b2a320 symbol=Tree78_EraseSubtreeGN2 status=cleaned name=Tree78_EraseSubtreeGN2 subsys=particles
void Tree78_EraseSubtreeGN2(void* pTree, TreeNode78GN2* pNode)
{
    for (TreeNode78GN2* pCur = pNode; !pCur->isNil; pNode = pCur)
    {
        Tree78_EraseSubtreeGN2(pTree, pCur->right);
        pCur = pCur->left;
        DtorNodeGN2(pNode->data);
        FreeSizedGN2(pNode, 0x78);
    }
}

// ---------------------------------------------------------------------------
// 0x140b202e0 (96B)
// ---------------------------------------------------------------------------
struct SQObjGN2
{
    u32 type;
    u32 pad;
    void* val;
}; // 0x10

struct SQVMGN2
{
    u8 _pad00[0x54];
    s32 m_nStackBaseIdx;    // +0x54
    SQObjGN2* m_pStackBase; // +0x58
    struct {
        u8 _pad00[0x4388];
        void (*m_pPrint)(void* pVM, const char* fmt, const char* s);
    }* m_pSS;               // +0x60
    u8 _pad68[0x10];
    s32 m_nTop;             // +0x78
    u8 _pad7c[0x0c];
    SQObjGN2* m_pStack;     // +0x88
};

extern const SQObjGN2 g_NullObjGN2;

// @decomp va=0x140b202e0 symbol=SQVM_ArrayResizeGN2 status=cleaned name=SQVM_ArrayResizeGN2 subsys=particles
s32 SQVM_ArrayResizeGN2(SQVMGN2* pVM)
{
    SQObjGN2* pBase = pVM->m_pStackBase;
    void* pArr = pBase[0].val;
    s32 nNewSize = *(s32*)&pBase[1].val;
    if (nNewSize < 0)
    {
        ThrowErrGN2(pVM, "Cannot resize to negative size");
        return -1;
    }
    const SQObjGN2* pFill = (pVM->m_nTop - pVM->m_nStackBaseIdx > 2) ? &pBase[2] : &g_NullObjGN2;
    ResizeVecGN2((u8*)pArr + 0x40, nNewSize, pFill);
    AfterResizeGN2(pArr);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x140ae16d0 (97B) C_OP_SetCPOrientationToDirection::vfunc_14
// ---------------------------------------------------------------------------
struct SetCPDirOpGN2
{
    u8 _pad00[0x70];
    s32 m_nInputCP;         // +0x70
    s32 m_nOutputCP;        // +0x74
};


// ---------------------------------------------------------------------------
// 0x140b80380 (100B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b40460 (238B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bd4f80 (150B) CPhysSaveRestoreBlockHandler::vfunc_1
// ---------------------------------------------------------------------------
struct MapNodeGN2
{
    u16 left;               // +0x00
    u16 right;              // +0x02
    u8 _pad04[0x0c];
    void* pEntry;           // +0x10
}; // 0x18

struct SaveMapGN2
{
    u8 _pad00[0x30];
    u8 m_Map[0x08];         // +0x30
    MapNodeGN2* m_pNodes;   // +0x38
    u8 _pad40[0x12];
    u16 m_nCount;           // +0x52
    u16 m_nFreeHead;        // +0x54
};


// ---------------------------------------------------------------------------
// 0x140bccb00 (221B)
// ---------------------------------------------------------------------------
struct LinkNodeGN2
{
    u32 m_hEnt;             // +0x00
    u32 _pad04;
    LinkNodeGN2* m_pNext;   // +0x08
};

struct LinkSysVtblGN2
{
    u8 _pad00[0x08];
    LinkNodeGN2* (*GetList)(void* pSelf, void* pEnt);
};

struct LinkEntGN2
{
    u8 _pad00[0x22c];
    u32 m_fFlags;           // +0x22c
};

extern LinkSysVtblGN2** g_ppLinkSysGN2;
extern LinkNodeGN2* g_pFreeNodesGN2;
extern s32 g_nFreeCount1GN2;
extern s32 g_nFreeCount2GN2;


// ---------------------------------------------------------------------------
// 0x140b68420 (259B)
// ---------------------------------------------------------------------------
struct RefChgVtblGN2
{
    void (*Change)(void* pSelf, void* pField);
};

struct RefTargetGN2
{
    struct {
        u8 _pad00[0x2e8];
        bool (*IsRefCounted)(void* pSelf);
    }* vftable;             // +0x00
    u32 m_hSelf;            // +0x08
    u8 _pad0c[0x5a84];
    RefChgVtblGN2* m_pChg;  // +0x5a90
    u8 _pad5a98[0x1f4];
    s32 m_nRefCount;        // +0x5c8c
};

struct RefHolderGN2
{
    u8 _pad00[0x2558];
    u32 m_hTarget;          // +0x2558
};


// ---------------------------------------------------------------------------
// 0x140b544e0 (262B)
// ---------------------------------------------------------------------------
struct SlotTableGN2
{
    u8 _pad00[0x08];
    u32 m_hGroup1[9];       // +0x08
    u32 m_hGroup2[6];       // +0x2c
};


// ---------------------------------------------------------------------------
// 0x140b5cd50 (163B)
// ---------------------------------------------------------------------------
struct StrEntryGN2
{
    u64 a;
    u8 b[8];
    const char* pszSym;     // +0x10
    u64 c;
}; // 0x20

struct StrVecHolderGN2
{
    u8 _pad00[0x98];
    StrEntryGN2* m_pMem;    // +0x98
    u8 _padA0[0x10];
    s32 m_Size;             // +0xb0
};


// ---------------------------------------------------------------------------
// 0x140be7e40 (168B)
// ---------------------------------------------------------------------------
struct NotifyTargetVtblGN2
{
    u8 _pad00[0x310];
    bool (*V310)(void* pSelf);
    u8 _pad318[0x08];
    bool (*V320)(void* pSelf);
};

struct NotifyTargetGN2
{
    NotifyTargetVtblGN2* vftable;
    u8 _pad08[0x61c];
    u32 m_fFlags624;        // +0x624
};

struct NotifySrcGN2
{
    u8 _pad00[0x5a90];
    RefChgVtblGN2* m_pChg;  // +0x5a90
    u8 _pad5a98[0x318];
    u8 m_b5DB0;             // +0x5db0
};


// ---------------------------------------------------------------------------
// 0x140bfa650 (178B)
// ---------------------------------------------------------------------------
struct KeyEntGN2
{
    u8 _pad00[0x7a80];
    u32 m_hA;               // +0x7a80
    u32 m_hB;               // +0x7a84
};


// ---------------------------------------------------------------------------
// 0x140bc1810 (187B)
// ---------------------------------------------------------------------------
struct CmdArgsGN2
{
    u8 _pad00[0x04];
    s32 m_nArgc;            // +0x04
    u8 _pad08[0x410];
    const char* m_ppArgv[1]; // +0x418
};

struct PlayerStateGN2
{
    u8 _pad00[0x6300];
    s32 m_nState;           // +0x6300
};


// ---------------------------------------------------------------------------
// 0x140bfcd70 (344B)
// ---------------------------------------------------------------------------
struct StateHolderVtblGN2
{
    u8 _pad00[0x1b0];
    s32 (*GetIdByName)(void* pSelf, const char* pszName);
    bool (*HasCustomId)(void* pSelf);
};

struct StateHolderGN2
{
    StateHolderVtblGN2* vftable;
    u8 _pad08[0x11fc];
    s32 m_nCustomId;        // +0x1204
};

struct TrackerGN2
{
    u8 _pad00[0x5e44];
    s32 m_nSrc[6];          // +0x5e44
    u8 _pad5e5c[0xa34];
    u32 m_hTarget;          // +0x6890
    u8 _pad6894[0x14];
    s32 m_nFallbackId;      // +0x68a8
    u8 _pad68ac[0x14];
    s32 m_nHasFallback;     // +0x68c0
    u8 _pad68c4[0x0c];
    s32 m_nVersion;         // +0x68d0
    s32 m_nCachedVersion;   // +0x68d4
    u8 _pad68d8[0x04];
    u8 m_OutA[0x0c];        // +0x68dc
    u8 m_OutB[0x0c];        // +0x68e8
    s32 m_nTimeBits;        // +0x68f4
    s32 m_nDst[6];          // +0x68f8
};


} // extern "C"
