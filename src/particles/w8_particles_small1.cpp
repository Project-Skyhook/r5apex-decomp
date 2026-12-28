// Small scalar entity, handle, studio, Squirrel, and container helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

struct EntHandleEntryS1
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 _pad0c[0x24];
}; // size 0x30

struct CDirtyFlagTableS1
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsS1
{
    u8 _pad00[0x78];
    CDirtyFlagTableS1* m_pDirtyTbl; // +0x78
};

struct CEngineIfS1
{
    void** vtable;
};

struct CConVarIntS1
{
    u8 _pad00[0x6c];
    s32 m_nValue; // +0x6c
};

struct CStudioPartS1
{
    u8 _pad00[0x68];
    f32 m_fl68; // +0x68
    f32 m_fl6c; // +0x6c
    u8 _pad70[0x60];
}; // size 0xd0

struct CStudioHdrRawS1
{
    u8 _pad00[0xc0];
    u32 m_nCount;     // +0xc0
    s32 m_nOffset;    // +0xc4
    u8 _padc8[0x28];
    s32 m_nOffsetF0;  // +0xf0
    s32 m_nCountF4;   // +0xf4
    s32 m_nOffsetF8;  // +0xf8
};

struct CStudioNodeS1
{
    void* _p0;             // +0x00
    CStudioHdrRawS1* m_pRaw; // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CStudioHolderS1
{
    u8 _pad00[0x08];
    CStudioNodeS1* m_pNodes; // +0x08
};

struct CStudioOwnerS1
{
    u8 _pad00[0x08];
    CStudioHdrRawS1* m_pRaw;   // +0x08
    CStudioHolderS1* m_pHolder; // +0x10
};

struct Vec3S1
{
    f32 x;
    f32 y;
    f32 z;
};

struct CEntBe9
{
    u8 _pad00[0x3c4];
    u32 m_h3C4;        // +0x3c4
    u8 _pad3c8[0x63b9];
    u8 m_b6781;        // +0x6781
    u8 _pad6782[0x36];
    u8 m_b67B8;        // +0x67b8
    u8 _pad67b9[0x1b];
    u32 m_h67D4;       // +0x67d4
};

struct CGrenadeS1
{
    void** vtable;          // +0x00
    u8 _pad08[0x228];
    u32 _bf0 : 12;          // +0x230
    u32 m_bDirtyVel : 1;
    u32 _bf1 : 19;
    u8 _pad234[0x184];
    void* m_pChild3B8;      // +0x3b8
    u8 _pad3c0[0x1c];
    Vec3S1 m_vec3DC;        // +0x3dc
};

struct CEntB5D
{
    void** vtable;          // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0x1d6];
    u32 m_bBit0 : 1;        // +0x230
    u32 _bf5d0 : 10;
    u32 m_bDirtyPos : 1;
    u32 _bf5d1 : 20;
    u8 _pad234[0x184];
    void* m_pChild3B8;      // +0x3b8
    u8 _pad3c0[0x90];
    Vec3S1 m_vec450;        // +0x450
    Vec3S1 m_vec45C;        // +0x45c
};

struct CEntB52
{
    void** vtable;         // +0x00
    u8 _pad08[0x5f00];
    const char** m_ppStrs; // +0x5f08
};

struct CEntB52Sub
{
    u8 _pad00[0x25a];
    u16 m_nOff25A; // +0x25a
};

struct CEntB52Arg
{
    u8 _pad00[0x15a8];
    CEntB52Sub* m_pSub; // +0x15a8
};

struct CEntBf8
{
    u8 _pad00[0x6738];
    void (**m_pNotify)(void*, void*); // +0x6738
    u8 _pad6740[0x60];
    u32 m_hTarget;                     // +0x67a0
    u8 _pad67a4[0x14];
    u8 m_bActive;                      // +0x67b8
};

struct CEntWithHandleS1
{
    u8 _pad00[0x08];
    u32 m_hSelf; // +0x08
};

struct CEntBf9
{
    void (**m_pNotify)(void*, void*); // +0x00
    u32 m_nMask;                      // +0x08
    u8 _pad0c[0x08];
    s32 m_nArr[2];                    // +0x14
};

struct SQRefObjS1
{
    void** vtable;   // +0x00
    s32 m_nRefCount; // +0x08
};

struct SQObjS1
{
    u32 m_nType;     // +0x00
    u32 _pad04;      // +0x04
    SQRefObjS1* m_pRef; // +0x08
}; // size 0x10

struct SQVM_S1
{
    u8 _pad00[0x58];
    SQObjS1* m_pStackBase; // +0x58
    u8 _pad60[0x18];
    s32 m_nTop;            // +0x78
    u8 _pad7c[0x0c];
    SQObjS1* m_pStack;     // +0x88
};

struct CEntB52d
{
    u8 _pad00[0x08];
    u32 m_hArr[1]; // +0x08
};

struct CLeafB74
{
    u8 _pad00[0x2f];
    u8 m_bEnabled;  // +0x2f
    u8 _pad30[0x02];
    s16 m_nSlot;    // +0x32
};

struct CLeafB74Globals
{
    u8 _pad00[0x10400];
    u16 m_nSlotMasks[1]; // +0x10400
};

struct CAvoidFilterS1
{
    void** vtable;  // +0x00
    u8 _pad08[0x08];
    void* m_pArg10; // +0x10
    void* m_pArg18; // +0x18
    s32 m_nArg20;   // +0x20
    u32 _pad24;
    void* m_pArg28; // +0x28
    s32 m_nArg30;   // +0x30
    u32 _pad34;
    void* m_pArg38; // +0x38
};

struct CEntB3d
{
    void** vtable;    // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;  // +0x58
    u8 _pad5a[0x5ae6];
    s32 m_nIndex5B40; // +0x5b40
};

struct CAISettingEntryS1
{
    u8 _pad00[0x1e08];
    void* m_pKV; // +0x1e08
}; // size 0x1e10

struct CEntB3f
{
    u8 _pad00[0xb10];
    u32 m_hTarget; // +0xb10
};

struct CGlobalVecS1
{
    void** m_pMemory; // +0x00
    u8 _pad08[0x10];
    s32 m_nSize;      // +0x18
};

struct CEntB55
{
    void** vtable;     // +0x00
    u8 _pad08[0x16fc];
    s32 m_nFlag1704;   // +0x1704
    u8 _pad1708[0x04];
    u8 m_nBits170C;    // +0x170c
};

struct CEntB55Sub
{
    u8 _pad00[0x44];
    u32 m_hArr[3]; // +0x44
};

struct CEntB55Child
{
    u8 _pad00[0x1244];
    s32 m_n1244;   // +0x1244
    u8 _pad1248[0x0c];
    u32 m_nFlags;  // +0x1254
};

struct CEntB15Item
{
    Vec3S1 m_v0;     // +0x00
    Vec3S1 m_vC;     // +0x0c
    u8 _pad18[0x58];
}; // size 0x70

struct CEntB15
{
    u8 _pad00[0x6c];
    s32 m_nDirty6C;       // +0x6c
    u8 _pad70[0xdc];
    s32 m_nItemCount;     // +0x14c
    CEntB15Item* m_pItems; // +0x150
    u8 _pad158[0x90];
    s32 m_nLastIdx;       // +0x1e8
    u8 _pad1ec[0x504];
    u32 m_nFlags6F0;      // +0x6f0
};

struct CActEntryS1
{
    s32 m_nIndex;   // +0x00
    u16 m_nSym;     // +0x04
    u16 _pad06;
}; // size 0x08

struct CSymTableS1
{
    u8 _pad00[0x08];
    CStudioNodeS1* m_pNodes; // +0x08
    u16 m_nCount;            // +0x10
    u8 _pad12[0x14];
    u16 m_nInvalid;          // +0x26
};

struct CEntB5cEntry
{
    u8 _pad00[0x10];
    const char* m_pszName; // +0x10
    u8 _pad18[0x08];
}; // size 0x20

struct CEntB5c
{
    u8 _pad00[0x98];
    CEntB5cEntry* m_pEntries; // +0x98
    u8 _pad9c[0x10];
    s32 m_nCount;             // +0xb0
};

struct CEntB4d
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0xef8];
    CStudioNodeS1* m_pHdr;  // +0xfd8
};

struct CEntB6c
{
    void** vtable;     // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;   // +0x58
    u8 _pad5a[0x2ce];
    u8 m_Sub328[0x28]; // +0x328
    u32 m_nFlags350;   // +0x350
    u8 _pad354[0x260];
    u32 m_bBit0 : 1;   // +0x5b4
    u32 m_bBit1 : 1;
    u32 _bf6c : 30;
};

struct CEntB61
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;   // +0x58
    u8 _pad5a[0x54e];
    s32 m_nVal5A8;     // +0x5a8
};

extern "C" {
extern EntHandleEntryS1 g_EntList_14241f1a8[];
extern CNetGlobalsS1* g_pNetGlobals_14d4ec368;
extern CEngineIfS1* g_pEngine_14d4ec388;
extern CConVarIntS1* g_pCvarInt_14236eb08;
extern const char g_szGetPlaylistVarInt_14143f9b8[];
extern const char g_szPlaylistErrFmt_14143f3a8[];
extern u32 g_nOffStr_142386118;
extern const char g_szGrappleNotActive_14145ac38[];
extern CLeafB74Globals g_B74Globals_14234c4a0;
extern volatile s16 g_nB74Mask_142364ad0;
extern s32 g_nB74Count_142364ad4;
extern CAISettingEntryS1* g_pAISettings_165e4b850;
extern const char g_szAISettingFmt_141431e90[];
extern CGlobalVecS1 g_VecF63_165db2540;
extern CActEntryS1* g_pActArr_1657892e8;
extern s32 g_nActCount_165789300;
extern CSymTableS1* g_pSymTbl_1657895e0;
extern const char g_szInvalidAct_14142bcb0[];
extern const char g_szEmptyStr_141324120[];
extern CEngineIfS1* g_pModelInfo_14d4ec360;
extern const char g_szNegErr_141434ba0[];

void* GetChild_140fd89f0(void* pEnt);
s32 strtol_1411ade3c(const char* pStr, char** ppEnd, s32 nBase);
void Msg_1408ddb70(const char* pFmt, ...);
void B68Sync_140d00f10(CGrenadeS1* pSelf);
void B5dSync_140d00790(CEntB5D* pSelf);
void* B5dFind_140f64230(CEntB5D* pSelf, Vec3S1* p1, Vec3S1* p2);
void B5dApply_140b5d5e0(CEntB5D* pSelf, void* pArg);
s32 sq_popcheck_1410638a0(SQVM_S1* v);
bool B52dCheck_140b52d20(CEntB52d* pSelf, void* pChild);
bool Bcf9Check_140c412d0(void* pEnt, void* p1, void* p2, s32 n3, s32 n4);
const char* B3dName_140b61e30(CEntB3d* pSelf);
void* KeyValues_FindKey_1404744e0(void* pKV, const char* pName, bool bCreate);
void* B3dParse_140c47290(void* pKey, void* pOut);
const char* B3fName_1407bee60(CEntB3f* pSelf);
s32 B3fLookup_140c18a70(void* pArg, const char* pName, s32 n1, s32 n2, u64 a5);
void B3fEval_140c18f50(void* pEnt, void* pArg, s32 nIdx, f32* pOut);
void* memmove_14119e100(void* pDst, const void* pSrc, size_t nBytes);
u16* B38Lookup_1401b5460(CSymTableS1* pTbl, u16 nSym);
void B4dLockStudio_140b4f170(CEntB4d* pSelf);
void B6cBase_140cfa810(CEntB6c* pSelf);
void B6cSub1_140b72690(void* pSub, s32 nArg);
void B6cPost_140d649b0(CEntB6c* pSelf);
void B6cSub2_140b72a90(void* pSub, u32 nFlags);
}

static FORCEINLINE void* ResolveHandleS1(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryS1* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}

static FORCEINLINE void MarkDirtyS1(void* pObj, s16 nBit)
{
    s16 nIdx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pObj) + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[nIdx], nBit);
    }
}


// @decomp va=0x140bb5ce0 symbol=GetPlaylistVarInt status=cleaned name=sub_140bb5ce0 subsys=particles
extern "C" DECOMP_NOINLINE s32 GetPlaylistVarInt(const char* pPlaylist, const char* pVar, s32 nDefault)
{
    typedef const char* (*GetFn)(CEngineIfS1*, const char*, const char*);
    const char* pStr = reinterpret_cast<GetFn>(g_pEngine_14d4ec388->vtable[0x278 / 8])(
        g_pEngine_14d4ec388, pPlaylist, pVar);
    if (!pStr)
        return nDefault;
    char* pEnd;
    s32 nVal = strtol_1411ade3c(pStr, &pEnd, 10);
    if (g_pCvarInt_14236eb08->m_nValue != 0 && *pEnd != '\0')
    {
        Msg_1408ddb70(g_szPlaylistErrFmt_14143f3a8, g_szGetPlaylistVarInt_14143f9b8, pVar, nDefault, pStr);
        return nDefault;
    }
    return nVal;
}










// @decomp va=0x140b3d9b0 symbol=EntB3d_GetAISetting status=cleaned name=sub_140b3d9b0 subsys=particles
extern "C" DECOMP_NOINLINE void* EntB3d_GetAISetting(CEntB3d* pSelf, u32* pOut, const char* pName)
{
    CAISettingEntryS1* pEntry = &g_pAISettings_165e4b850[pSelf->m_nIndex5B40];
    pOut[3] = 0;
    *reinterpret_cast<u64*>(pOut) = 0;
    void* pKV = pEntry->m_pKV;
    if (!pKV)
    {
        s32 nIdx = (pSelf->m_nNetIndex != -1) ? pSelf->m_nNetIndex : 0;
        Msg_1408ddb70(g_szAISettingFmt_141431e90, B3dName_140b61e30(pSelf), nIdx);
        return pOut;
    }
    void* pKey = KeyValues_FindKey_1404744e0(pKV, pName, false);
    if (pKey)
        B3dParse_140c47290(pKey, pOut);
    return pOut;
}


struct DeletableF63
{
    void** vtable;
};






struct StudioSeqElem3C
{
    s32 m_nNameOff;
    u8 _pad[0x38];
}; // size 0x3c

// @decomp va=0x140b4dcd0 symbol=EntB4d_GetSeqName status=cleaned name=sub_140b4dcd0 subsys=particles
extern "C" DECOMP_NOINLINE const char* EntB4d_GetSeqName(CEntB4d* pSelf, s32 nIdx)
{
    if (!pSelf->m_pHdr)
    {
        typedef void* (*GetMdlFn)(CEngineIfS1*, s32);
        s32 nModel = pSelf->m_nModelIdx;
        if (reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(g_pModelInfo_14d4ec360, nModel))
            B4dLockStudio_140b4f170(pSelf);
    }
    CStudioNodeS1* pHdr = pSelf->m_pHdr;
    if (pHdr && pHdr->m_pRaw && nIdx >= 1 && nIdx <= pHdr->m_pRaw->m_nCountF4)
    {
        StudioSeqElem3C* pBase = reinterpret_cast<StudioSeqElem3C*>(reinterpret_cast<u8*>(pHdr->m_pRaw) + pHdr->m_pRaw->m_nOffsetF8);
        StudioSeqElem3C* pElem = &pBase[nIdx - 1];
        return reinterpret_cast<const char*>(pElem) + pElem->m_nNameOff;
    }
    return g_szEmptyStr_141324120;
}


// @decomp va=0x140b61750 symbol=EntB61_SetVal status=cleaned name=sub_140b61750 subsys=particles
extern "C" DECOMP_NOINLINE void EntB61_SetVal(CEntB61* pSelf, s32 nVal)
{
    if (nVal < 0)
    {
        Msg_1408ddb70(g_szNegErr_141434ba0);
        if (pSelf->m_nVal5A8 != 0)
        {
            MarkDirtyS1(pSelf, 0x200);
            pSelf->m_nVal5A8 = 0;
        }
        return;
    }
    if (pSelf->m_nVal5A8 != nVal)
    {
        MarkDirtyS1(pSelf, 0x200);
        pSelf->m_nVal5A8 = nVal;
    }
}

