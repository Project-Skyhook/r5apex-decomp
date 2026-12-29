// Physics, collision, qhull, VTF, and surface utility routines.

#include "tier0/platform.h"

struct PipeProcessObj
{
    u8 m_Pad00[0x10];
    void* m_hReadPipe10;          // +0x10
};

struct IVP_CompactTreeNode
{
    s32 m_nRightOffset00;         // +0x00
    s32 m_nLedgeOffset04;         // +0x04
    s32 m_nCenterX08;             // +0x08
    s32 m_nCenterY0C;             // +0x0C
    s32 m_nCenterZ10;             // +0x10
    s32 m_nRadius14;              // +0x14
    u8 m_nBox0_18;                // +0x18
    u8 m_nBox1_19;                // +0x19
    u8 m_nBox2_1A;                // +0x1A
    u8 m_nPad1B;                  // +0x1B
};
static_assert(sizeof(IVP_CompactTreeNode) == 0x1C, "IVP_CompactTreeNode size");

struct IVP_CompactLedgeHdr
{
    u32 m_nPad00;
    s32 m_nTreeNodeOff04;         // +0x04
    u32 m_nFlags08;               // +0x08
};

struct IVP_BuildTreeNode
{
    u8 m_Pad00[0x10];
    s32 m_nCenterX10;             // +0x10
    s32 m_nCenterY14;             // +0x14
    s32 m_nCenterZ18;             // +0x18
    u32 m_nPad1C;
    s32 m_nRadius20;              // +0x20
    u8 m_nBox0_24;                // +0x24
    u8 m_nBox1_25;                // +0x25
    u8 m_nBox2_26;                // +0x26
    u8 m_nPad27;
    IVP_CompactLedgeHdr* m_pLedge28; // +0x28
    IVP_BuildTreeNode* m_pLeft30;    // +0x30
    IVP_BuildTreeNode* m_pRight38;   // +0x38
};

struct IVP_TreeBuilder
{
    u8 m_Pad00[0xA8];
    IVP_CompactTreeNode* m_pWriteCurA8; // +0xA8
};

struct QhullRidgeObj
{
    u64 m_nWord00;
    u64 m_nWord08;
    u64 m_nWord10;
    u32 m_nId24 : 24;
    u32 m_nFlags8 : 8;
    u32 m_nPad1C;
};
static_assert(sizeof(QhullRidgeObj) == 0x20, "QhullRidgeObj size");

struct QhullVertexObj
{
    u64 m_nWord00;
    u64 m_nWord08;
    void* m_pPoint10;             // +0x10
    u64 m_nWord18;
    u32 m_nPad20;
    u32 m_nId24 : 24;
    u32 m_nBits24 : 3;
    u32 m_bDeleted : 1;           // bit 27 (0x8000000)
    u32 m_nHighBits : 4;
};
static_assert(sizeof(QhullVertexObj) == 0x28, "QhullVertexObj size");

struct QhullFacetObj
{
    u64 m_nWord00;                // +0x00
    f64 m_flVal08;                // +0x08
    u8 m_Pad10[0x30];
    void* m_pVertices40;          // +0x40
    u64 m_nPad48;
    void* m_pSet50;               // +0x50
    u8 m_Pad58[0x14];
    u32 m_nId6C;                  // +0x6C
    u32 m_nFlags70;               // +0x70
    u32 m_nPad74;
};
static_assert(sizeof(QhullFacetObj) == 0x78, "QhullFacetObj size");

struct QhullSetObj
{
    s32 m_nMaxSize00;             // +0x00
    u32 m_nPad04;
    void* m_pElems08[1];          // +0x08
};

struct QhullMemTable
{
    u8 m_Pad00[0x80];
    s32 m_nRidgeIdx80;            // +0x80
    u8 m_Pad84[0x15C];
    s32 m_nFacetIdx1E0;           // +0x1E0
};

struct SurfaceClipEntry32
{
    s32 m_nPad00;                 // +0x00
    s32 m_nPad04;                 // +0x04
    s32 m_nOffX08;                // +0x08
    s32 m_nOffY0C;                // +0x0C
    s32 m_nX0_10;                 // +0x10
    s32 m_nX1_14;                 // +0x14
    s32 m_nY0_18;                 // +0x18
    s32 m_nY1_1C;                 // +0x1C
};
static_assert(sizeof(SurfaceClipEntry32) == 0x20, "SurfaceClipEntry32 size");

struct CMatSurfaceClipObj
{
    u8 m_Pad00[0x18];
    s32 m_nCurOffX18;             // +0x18
    s32 m_nCurOffY1C;             // +0x1C
    u8 m_Pad20[0x28];
    s32 m_nClipHeight48;          // +0x48
    u8 m_Pad4C[0x74];
    void* m_pHwndC0;              // +0xC0
    u8 m_PadC8[0x28];
    SurfaceClipEntry32* m_pStackF0; // +0xF0
    u8 m_PadF8[0x10];
    s32 m_nStackDepth108;         // +0x108
    u8 m_Pad10C[0x10094];
    s32 m_nWinX101A0;             // +0x101A0
    s32 m_nWinY101A4;             // +0x101A4
    s32 m_nInsetX101A8;           // +0x101A8
    s32 m_nInsetY101AC;           // +0x101AC
    u8 m_Pad101B0[0xD0];
    u8 m_bUseOverride10280;       // +0x10280
    u8 m_Pad10281[3];
    s32 m_nOverrideW10284;        // +0x10284
    s32 m_nOverrideH10288;        // +0x10288
};
static_assert(__builtin_offsetof(CMatSurfaceClipObj, m_nOverrideH10288) == 0x10288, "m_nOverrideH10288");

struct ISurfWindowQuery
{
    virtual void W00() = 0; virtual void W01() = 0; virtual void W02() = 0; virtual void W03() = 0;
    virtual void W04() = 0; virtual void W05() = 0; virtual void W06() = 0; virtual void W07() = 0;
    virtual void W08() = 0; virtual void W09() = 0; virtual void W0A() = 0; virtual void W0B() = 0;
    virtual void GetWindowSize60(void* pHwnd, s32* pW, s32* pH) = 0; // +0x60
};

struct VTFImageFormatInfo16
{
    u8 m_Pad00[0x08];
    u8 m_nBytesPerBlock08;        // +0x08
    u8 m_Pad09[0x06];
    u8 m_bCompressed0F;           // +0x0F
};
static_assert(sizeof(VTFImageFormatInfo16) == 0x10, "VTFImageFormatInfo16 size");

struct VTFTextureObj
{
    u8 m_Pad00[0x10];
    s32 m_nWidth10;               // +0x10
    s32 m_nHeight14;              // +0x14
    s32 m_nDepth18;               // +0x18
    s32 m_nFormat1C;              // +0x1C
};

struct PhysPackedFieldEntry8
{
    u16 m_wKind00;                // +0x00
    u16 m_wTableIdx02;            // +0x02
    u16 m_wNameIdx04;             // +0x04
    u16 m_wPad06;
};

struct PhysPackedTypeDesc24
{
    const char* m_pszTypeName00;  // +0x00
    const char* (*m_pSubNames08)[4]; // +0x08 (stride 32 = 4 qwords)
    u64 m_nPad10;
};
static_assert(sizeof(PhysPackedTypeDesc24) == 0x18, "PhysPackedTypeDesc24 size");

struct PhysPackedParserObj
{
    u8 m_Pad00[0x10];
    PhysPackedFieldEntry8* m_pFields10; // +0x10
    u16* m_pNameOffs18;                 // +0x18
    const char* m_pszStringPool20;      // +0x20
    u32 m_nPad28;
    s32 m_nCurField2C;                  // +0x2C
};

struct PhysCompactTreeHdr
{
    u8 m_Pad00[0x20];
    s32 m_nRootNodeOff20;         // +0x20
};

struct PhysCompactCollideObj
{
    u8 m_Pad00[0x10];
    PhysCompactTreeHdr* m_pTree10;// +0x10
};

struct PhysCompactWalkCtx
{
    u8 m_bHasLedge00;             // +0x00
    u8 m_Pad01[3];
    s32 m_nVisited04;             // +0x04
};

struct PhysHashEntry16
{
    u32 m_nHash00;                // +0x00
    u32 m_nPad04;
    void* m_pVal08;               // +0x08
};

struct PhysRobinHoodMap
{
    u64 m_nPad00;
    s32 m_nMask08;                // +0x08
    u32 m_nCount24 : 24;          // +0x0C
    u32 m_nFlags8 : 8;
    PhysHashEntry16* m_pEntries10;// +0x10
};

struct IPhysPreload40
{
    virtual void P00() = 0; virtual void P01() = 0; virtual void P02() = 0; virtual void P03() = 0;
    virtual void P04() = 0; virtual void P05() = 0; virtual void P06() = 0; virtual void P07() = 0;
    virtual void Preload40(u8 bZero, const char* pszName, s32 nNeg1, u64 nZero) = 0; // +0x40
};

struct PhysClientModeCtorObj
{
    void* m_pVt00;                // +0x00
    u64 m_nPad08;
    void* m_pVt10;                // +0x10
    void* m_pVt18;                // +0x18
    void* m_pVt20;                // +0x20
    void* m_pVt28;                // +0x28
    u8 m_Pad30[0x9D0];
    s32 m_nStateA00;              // +0xA00
};
static_assert(__builtin_offsetof(PhysClientModeCtorObj, m_nStateA00) == 0xA00, "m_nStateA00");

struct PhysCvarBlock
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

struct PhysTraceFilterObj
{
    void* m_pVTable00;            // +0x00
    s32 m_nVal08;                 // +0x08
    u32 m_nPad0C;
    void* m_pSkip10;              // +0x10
    void* m_pExtra18;             // +0x18
    s32 m_nColGroup20;            // +0x20
    u32 m_nPad24;
};

struct PhysRayBuf
{
    u8 m_Pad00[0x50];
    void* m_pZero50;              // +0x50
    u8 m_Pad58[0x08];
    s32 m_nVal60;                 // +0x60
    s32 m_nVal64;                 // +0x64
};

struct IEngineTracePhys
{
    virtual void T00() = 0; virtual void T01() = 0; virtual void T02() = 0;
    virtual void TraceRay18(PhysRayBuf* pRay, u32 nMask, PhysTraceFilterObj* pFilter, void* pTrace) = 0; // +0x18
};

struct IPhysEntityTypeQuery
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0; virtual void E0E() = 0; virtual void E0F() = 0;
    virtual void E10() = 0; virtual void E11() = 0; virtual void E12() = 0; virtual void E13() = 0;
    virtual void E14() = 0; virtual void E15() = 0; virtual void E16() = 0; virtual void E17() = 0;
    virtual void E18() = 0; virtual void E19() = 0; virtual void E1A() = 0; virtual void E1B() = 0;
    virtual void E1C() = 0; virtual void E1D() = 0; virtual void E1E() = 0; virtual void E1F() = 0;
    virtual void E20() = 0; virtual void E21() = 0; virtual void E22() = 0; virtual void E23() = 0;
    virtual void E24() = 0; virtual void E25() = 0; virtual void E26() = 0; virtual void E27() = 0;
    virtual void E28() = 0; virtual void E29() = 0; virtual void E2A() = 0; virtual void E2B() = 0;
    virtual void E2C() = 0; virtual void E2D() = 0; virtual void E2E() = 0; virtual void E2F() = 0;
    virtual void E30() = 0; virtual void E31() = 0; virtual void E32() = 0; virtual void E33() = 0;
    virtual void E34() = 0; virtual void E35() = 0; virtual void E36() = 0; virtual void E37() = 0;
    virtual void E38() = 0; virtual void E39() = 0; virtual void E3A() = 0; virtual void E3B() = 0;
    virtual void E3C() = 0; virtual void E3D() = 0; virtual void E3E() = 0; virtual void E3F() = 0;
    virtual void E40() = 0; virtual void E41() = 0; virtual void E42() = 0; virtual void E43() = 0;
    virtual void E44() = 0; virtual void E45() = 0; virtual void E46() = 0; virtual void E47() = 0;
    virtual void E48() = 0; virtual void E49() = 0; virtual void E4A() = 0; virtual void E4B() = 0;
    virtual void E4C() = 0; virtual void E4D() = 0; virtual void E4E() = 0; virtual void E4F() = 0;
    virtual void E50() = 0; virtual void E51() = 0; virtual void E52() = 0; virtual void E53() = 0;
    virtual void E54() = 0; virtual void E55() = 0; virtual void E56() = 0; virtual void E57() = 0;
    virtual void E58() = 0; virtual void E59() = 0; virtual void E5A() = 0; virtual void E5B() = 0;
    virtual void E5C() = 0; virtual void E5D() = 0; virtual void E5E() = 0; virtual void E5F() = 0;
    virtual void E60() = 0; virtual void E61() = 0; virtual void E62() = 0; virtual void E63() = 0;
    virtual void E64() = 0; virtual void E65() = 0; virtual void E66() = 0; virtual void E67() = 0;
    virtual void E68() = 0; virtual void E69() = 0; virtual void E6A() = 0; virtual void E6B() = 0;
    virtual void E6C() = 0; virtual void E6D() = 0; virtual void E6E() = 0; virtual void E6F() = 0;
    virtual void E70() = 0; virtual void E71() = 0; virtual void E72() = 0; virtual void E73() = 0;
    virtual void E74() = 0; virtual void E75() = 0; virtual void E76() = 0; virtual void E77() = 0;
    virtual void E78() = 0; virtual void E79() = 0; virtual void E7A() = 0; virtual void E7B() = 0;
    virtual void E7C() = 0; virtual void E7D() = 0; virtual void E7E() = 0; virtual void E7F() = 0;
    virtual void E80() = 0; virtual void E81() = 0; virtual void E82() = 0; virtual void E83() = 0;
    virtual void E84() = 0; virtual void E85() = 0; virtual void E86() = 0; virtual void E87() = 0;
    virtual void E88() = 0; virtual void E89() = 0; virtual void E8A() = 0; virtual void E8B() = 0;
    virtual void E8C() = 0; virtual void E8D() = 0; virtual void E8E() = 0; virtual void E8F() = 0;
    virtual void E90() = 0; virtual void E91() = 0; virtual void E92() = 0; virtual void E93() = 0;
    virtual void E94() = 0; virtual void E95() = 0; virtual void E96() = 0;
    virtual bool IsWeapon4B8() = 0;          // +0x4B8
    virtual void E98() = 0; virtual void E99() = 0; virtual void E9A() = 0; virtual void E9B() = 0;
    virtual void E9C() = 0; virtual void E9D() = 0; virtual void E9E() = 0; virtual void E9F() = 0;
    virtual void EA0() = 0; virtual void EA1() = 0; virtual void EA2() = 0; virtual void EA3() = 0;
    virtual void EA4() = 0; virtual void EA5() = 0; virtual void EA6() = 0; virtual void EA7() = 0;
    virtual void EA8() = 0; virtual void EA9() = 0;
    virtual u8* GetWeaponObj550() = 0;       // +0x550
    virtual void EAB() = 0; virtual void EAC() = 0; virtual void EAD() = 0; virtual void EAE() = 0;
    virtual void EAF() = 0; virtual void EB0() = 0; virtual void EB1() = 0; virtual void EB2() = 0;
    virtual bool IsNPC598() = 0;             // +0x598
};

struct PhysWeaponInfoOut
{
    const char* m_pszName00;      // +0x00
    s32 m_nVal08;                 // +0x08
    u32 m_nPad0C;
    const char* m_pszDesc10;      // +0x10
    s32 m_nVal18;                 // +0x18
    u8 m_bFlag1C;                 // +0x1C
};

struct PhysNPCFlags1A0C
{
    u32 m_nLow : 10;
    u32 m_bFlag10 : 1;
    u32 m_nHigh : 21;
};

struct PhysHashSlot32
{
    u64 m_nKey00;
    u64 m_nPad08;
    u8* m_pData10;
    u64 m_nPad18;
};
static_assert(sizeof(PhysHashSlot32) == 0x20, "PhysHashSlot32 size");

struct PhysHashTableBase
{
    u8 m_Pad0000[0x1000];
    PhysHashSlot32 m_Slots[0x40000]; // +0x1000
};

extern "C"
{
    extern s32 (__stdcall* g_pfnReadFile)(void* hFile, void* pBuf, u32 nBytes, u32* pRead, void* pOverlapped);

    // Qhull globals & helpers
    extern QhullMemTable* g_pQhullMem;
    extern void** g_ppQhullFreeList;
    extern s32 g_nQhullFreeReuseCount;
    extern s32 g_nQhullRidgeAllocCount;
    extern u32 g_nQhullRidgeId;
    extern s32 g_nQhullTraceLevel;
    extern void* g_pQhullLogFile;
    void* Qhull_MemAlloc(s32 nSize);
    void Qhull_MemFree(void* pPtr);
    void Qhull_Printf(const char* pszFmt, ...);
    void Qhull_Fprintf(void* pFile, const char* pszFmt, ...);
    void Qhull_ZeroMem(void* pDst, s32 nVal, u64 nSize);
    extern s32 g_nQhullVertexAllocCount;
    extern u32 g_nQhullVertexId;
    extern u32 g_nQhullTraceVertexId;
    extern QhullVertexObj* g_pQhullTraceVertex;
    s32 Qhull_PointId(void* pPoint);
    __declspec(noreturn) void Qhull_ErrExit(s32 nCode, void* pA, void* pB);
    extern u32 g_nQhullFacetId;
    extern u32 g_nQhullTraceFacetId;
    extern QhullFacetObj* g_pQhullTraceFacet;
    extern s32 g_nQhullFacetSetSize;
    void* Qhull_NewSet(s32 nSize);
    extern s32 g_bQhullFlagA;
    extern s32 g_bQhullFlagB;
    extern f64 g_flQhullValA;
    extern f64 g_flQhullValB;
    extern s32 g_nQhullDelVertexCount;
    void Qhull_SetDel(void* pSet, void* pElem);
    extern QhullSetObj* g_pQhullDelVertices;
    void Qhull_SetLarger(QhullSetObj** ppSet);
    extern s32 g_nQhullMaxQuickSize;
    extern s32 g_nQhullSetFreeCount;
    extern s32* g_pQhullSizeIdxTable;

    // Surface / VTF / Cvar / Physics helpers
    extern s32 g_nSurfClipX0;
    extern s32 g_nSurfClipY0;
    extern s32 g_nSurfClipX1;
    extern s32 g_nSurfClipY1;
    extern ISurfWindowQuery* g_pSurfWindowQuery;

    extern VTFImageFormatInfo16 g_VTFImageFormats[64];

    extern void* g_pCvarInst;
    extern u8 g_CvarDefaultInst[8];
    extern s32 g_nCvarConnectCount;
    extern void* g_pCvarGlobalRef;
    extern u8 g_CvarGlobalObj[8];
    void Cvar_RegisterDefaults(s32 a, s32 b);

    extern PhysPackedTypeDesc24 g_PhysPackedTypes[16];
    void PhysCompact_WalkNode(PhysCompactCollideObj* pThis, PhysCompactWalkCtx* pCtx, s32* pNode);
    void PhysRobinHood_Rehash(PhysRobinHoodMap* pMap, s32 nNewSize);
    extern IPhysPreload40* g_pPhysPreload;

    void PhysClientMode_BaseCtor(void* pThis);
    extern u8 g_PhysClientVt00[8];
    extern u8 g_PhysClientVt10[8];
    extern u8 g_PhysClientVt18[8];
    extern u8 g_PhysClientVt20[8];
    extern u8 g_PhysClientVt28[8];

    void Phys_InitRay(PhysRayBuf* pRay, void* pStart, void* pEnd, void* pMins, void* pMaxs, void* pArg5);
    extern u8 g_PhysTraceFilterVTable[8];
    extern IEngineTracePhys* g_pEngineTracePhys;
    extern PhysCvarBlock* g_pPhysTraceDebugCvar;
    void Phys_DebugDrawTrace(void* pTrace, void* pEnd);

    extern u32 g_nPhysOffName;
    extern u32 g_nPhysOffVal08;
    extern u32 g_nPhysOffDesc;
    extern u32 g_nPhysOffVal18;
    extern u32 g_nPhysOffFlag1C;
    extern u8* g_pPhysNPCSettingsBase;

    extern PhysHashTableBase g_PhysHashTable;
}

// @decomp va=0x14059f1e0 symbol=CProcess_ReadPipe status=cleaned name=CProcess::WriteStdin subsys=physics
extern "C" DECOMP_NOINLINE u32 CProcess_ReadPipe(PipeProcessObj* pThis, void* pBuf, u32 nBytes)
{
    void* hPipe = pThis->m_hReadPipe10;
    if (hPipe == (void*)-1)
        return 0;
    u32 nRead = 0;
    s32 nOk = g_pfnReadFile(hPipe, pBuf, nBytes, &nRead, 0);
    u32 nRet = 0;
    if (nOk)
        nRet = nRead;
    return nRet;
}

// @decomp va=0x140597ec0 symbol=CCvar_Connect status=cleaned name=CCvar__Connect subsys=physics
extern "C" DECOMP_NOINLINE bool CCvar_Connect()
{
    void* pInst = g_pCvarInst;
    if (!pInst)
        pInst = g_CvarDefaultInst;
    ++g_nCvarConnectCount;
    g_pCvarInst = pInst;
    g_pCvarGlobalRef = g_CvarGlobalObj;
    Cvar_RegisterDefaults(0, 0);
    return true;
}



// ============================================================================
// Wave 4 Batch 3: Sweet-spot physics, qhull, surface, cvar, and VTF routines
// ============================================================================

struct IClientLocalize1A8_P3
{
    virtual void L00() = 0; virtual void L01() = 0; virtual void L02() = 0; virtual void L03() = 0;
    virtual void L04() = 0; virtual void L05() = 0; virtual void L06() = 0; virtual void L07() = 0;
    virtual void L08() = 0; virtual void L09() = 0; virtual void L0A() = 0; virtual void L0B() = 0;
    virtual void L0C() = 0; virtual void L0D() = 0; virtual void L0E() = 0; virtual void L0F() = 0;
    virtual void L10() = 0; virtual void L11() = 0; virtual void L12() = 0; virtual void L13() = 0;
    virtual void L14() = 0; virtual void L15() = 0; virtual void L16() = 0; virtual void L17() = 0;
    virtual void L18() = 0; virtual void L19() = 0; virtual void L1A() = 0; virtual void L1B() = 0;
    virtual void L1C() = 0; virtual void L1D() = 0; virtual void L1E() = 0; virtual void L1F() = 0;
    virtual void L20() = 0; virtual void L21() = 0; virtual void L22() = 0; virtual void L23() = 0;
    virtual void L24() = 0; virtual void L25() = 0; virtual void L26() = 0; virtual void L27() = 0;
    virtual void L28() = 0; virtual void L29() = 0; virtual void L2A() = 0; virtual void L2B() = 0;
    virtual void L2C() = 0; virtual void L2D() = 0; virtual void L2E() = 0; virtual void L2F() = 0;
    virtual void L30() = 0; virtual void L31() = 0; virtual void L32() = 0; virtual void L33() = 0;
    virtual void L34() = 0;
    virtual const char* LookupKey1A8(s32 nArg1, s32 nArg2) = 0; // +0x1A8
};

struct PhysConvexParams_P3
{
    s32 m_nVal00;
    u16 m_wVal04;
    u16 m_wPad06;
    f32 m_flVal08;
    u32 m_nPad0C;
    u64 m_nVal10;
};

struct IPhysMatSys2E0_P3
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0;
    virtual void M0C() = 0; virtual void M0D() = 0; virtual void M0E() = 0; virtual void M0F() = 0;
    virtual void M10() = 0; virtual void M11() = 0; virtual void M12() = 0; virtual void M13() = 0;
    virtual void M14() = 0; virtual void M15() = 0; virtual void M16() = 0; virtual void M17() = 0;
    virtual void M18() = 0; virtual void M19() = 0; virtual void M1A() = 0; virtual void M1B() = 0;
    virtual void M1C() = 0; virtual void M1D() = 0; virtual void M1E() = 0; virtual void M1F() = 0;
    virtual void M20() = 0; virtual void M21() = 0; virtual void M22() = 0; virtual void M23() = 0;
    virtual void M24() = 0; virtual void M25() = 0; virtual void M26() = 0; virtual void M27() = 0;
    virtual void M28() = 0; virtual void M29() = 0; virtual void M2A() = 0; virtual void M2B() = 0;
    virtual void M2C() = 0; virtual void M2D() = 0; virtual void M2E() = 0; virtual void M2F() = 0;
    virtual void M30() = 0; virtual void M31() = 0; virtual void M32() = 0; virtual void M33() = 0;
    virtual void M34() = 0; virtual void M35() = 0; virtual void M36() = 0; virtual void M37() = 0;
    virtual void M38() = 0; virtual void M39() = 0; virtual void M3A() = 0; virtual void M3B() = 0;
    virtual void M3C() = 0; virtual void M3D() = 0; virtual void M3E() = 0; virtual void M3F() = 0;
    virtual void M40() = 0; virtual void M41() = 0; virtual void M42() = 0; virtual void M43() = 0;
    virtual void M44() = 0; virtual void M45() = 0; virtual void M46() = 0; virtual void M47() = 0;
    virtual void M48() = 0; virtual void M49() = 0; virtual void M4A() = 0; virtual void M4B() = 0;
    virtual void M4C() = 0; virtual void M4D() = 0; virtual void M4E() = 0; virtual void M4F() = 0;
    virtual void M50() = 0; virtual void M51() = 0; virtual void M52() = 0; virtual void M53() = 0;
    virtual void M54() = 0; virtual void M55() = 0; virtual void M56() = 0; virtual void M57() = 0;
    virtual void M58() = 0; virtual void M59() = 0; virtual void M5A() = 0; virtual void M5B() = 0;
    virtual void SetCursor2E0(s32 nNeg1, void* pCursor) = 0; // +0x2E0
};

struct IPhysExportSub_P3
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0;
    virtual bool IsActive70() = 0; // +0x70
};

struct IPhysExportMgr_P3
{
    virtual void G00() = 0; virtual void G01() = 0; virtual void G02() = 0; virtual void G03() = 0;
    virtual void G04() = 0; virtual void G05() = 0;
    virtual IPhysExportSub_P3* GetActiveSub30() = 0; // +0x30
};

struct VTFInfoBlock36_P3
{
    u32 m_nSize00;
    u8 m_Data04[0x20];
};
static_assert(sizeof(VTFInfoBlock36_P3) == 0x24, "VTFInfoBlock36_P3");

struct IConCmdBase_P3
{
    virtual void C00() = 0;
    virtual bool IsCommand08() = 0; // +0x08
};

struct PhysColorCorrSlot16_P3
{
    void* m_pHandle00;            // +0x00
    u8 m_Pad08[0x06];
    u8 m_bReady0E;                // +0x0E
    u8 m_Pad0F;
};
static_assert(sizeof(PhysColorCorrSlot16_P3) == 0x10, "PhysColorCorrSlot16_P3");

struct PhysPackedStructHdr_P3
{
    u16 m_wPad00;
    u16 m_wPad02;
    u16 m_wFieldCount04;          // +0x04
};

struct PhysPackedParserFull_P3
{
    u64 m_nPad00;
    PhysPackedStructHdr_P3* m_pHdr08;   // +0x08
    PhysPackedFieldEntry8* m_pFields10; // +0x10
    u8 m_Pad18[0x10];
    s32 m_nCursor28;                    // +0x28
    s32 m_nCurField2C;                  // +0x2C
};

struct PipeReadObj_P3
{
    u8 m_Pad00[0x10];
    void* m_hPipe10;              // +0x10
    u8 m_Pad18[0x20];
    u64 m_nBuffered38;            // +0x38
};

struct PhysMemPoolOwner_P3
{
    void* m_pVTable00;            // +0x00
    u8 m_Pool08[0x0C];            // +0x08
    s32 m_nBlocksLeft14;          // +0x14
    u8 m_Pad18[0x20];
    u8 m_CritSec38[0x28];         // +0x38
};

struct QhullVertexNode_P3
{
    QhullVertexNode_P3* m_pNext00; // +0x00
    u64 m_nPad08;
    void* m_pPoint10;              // +0x10
};

extern "C"
{
    extern u8 g_ClientLocObj_P3[8];
    void* PhysCol_CreateConvex_P3(void* pThis, void* pA, s32 nB, PhysConvexParams_P3* pParams);
    extern IPhysMatSys2E0_P3* g_pPhysMatSys2E0_P3;
    extern IPhysExportMgr_P3* g_pPhysExportMgr_P3;
    void Phys_MemCopy_P3(void* pDst, const void* pSrc, u64 nSize);
    extern s32 g_anPhysTagCache_P3[28];
    IConCmdBase_P3* Cvar_FindBase_P3(void* pMap, const char* pszName);
    extern u8 g_ColorCorrMgr_P3[8];
    extern PhysColorCorrSlot16_P3 g_aColorCorrSlots_P3[64];
    s32 ColorCorr_PollAsync_P3(void* pMgr, void* pHandle);
    void Phys_ScriptError_P3(const char* pszMsg);
    extern s32 g_nQhullNumPoints_P3;
    extern s32 g_nQhullHullDim_P3;
    extern f64* g_pQhullFirstPoint_P3;
    extern QhullSetObj* g_pQhullOtherPoints_P3;
    s32 Qhull_SetSize_P3(QhullSetObj* pSet);
    extern s32 (__stdcall* g_pfnPeekNamedPipe_P3)(void* hPipe, void* pBuf, u32 nSize, u32* pRead, u32* pAvail, u32* pLeft);
    extern u8 g_MemPoolVTable0_P3[8];
    extern u8 g_MemPoolVTableBase_P3[8];
    void MemPool_Clear_P3(void* pPool);
    extern void (__stdcall* g_pfnDeleteCritSec_P3)(void* pCS);
    extern void (*g_pfnMemLeakLog_P3)(const char* pszFmt, s32 nCount);
    void MemPool_FreeBacking_P3(void* pPool);
    extern s32 g_nClientInitCount_P3;
    extern void** g_ppClientInitList_P3;
    void Client_InitItem_P3(void* pItem);
    QhullSetObj* Qhull_SetNew_P3(s32 nSize);
    void Qhull_SetZero_P3(QhullSetObj* pSet, s32 nUnused, s32 nSize);
    extern QhullVertexNode_P3* g_pQhullVertexList_P3;
    void Qhull_SetPointVertex_P3(QhullSetObj* pSet, void* pPoint, QhullVertexNode_P3* pVert);
    void Qhull_SetPrint_P3(void* pFile, const char* pszMsg, QhullSetObj* pSet);
}

// @decomp va=0x140548f80 symbol=CMatSystemSurface_SetCursor144 status=cleaned name=CMatSystemSurface::vfunc_144 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursor144(u8* pThis, void* pCursor)
{
    g_pPhysMatSys2E0_P3->SetCursor2E0(-1, pCursor);
    u8 nFlags = *(u8*)(pThis + 0x10140);
    if (pCursor)
        *(u8*)(pThis + 0x10140) = (u8)(nFlags | 0x10u);
    else
        *(u8*)(pThis + 0x10140) = (u8)(nFlags & 0xEFu);
}



// ============================================================================
// Wave 4 Batch 4: Zero-callee-saved Physics, VTF, and Surface helpers
// ============================================================================

struct Vector
{
    f32 x, y, z;
};

struct PhysCompactSurf_P4
{
    u64 m_nVTable00;
    Vector* m_pMassCenter08;      // +0x08
};

struct PhysViewportEntry32_P4
{
    u8 m_Pad00[0x08];
    s32 m_nOffX08;                // +0x08
    s32 m_nOffY0C;                // +0x0C
    s32 m_nX10;                   // +0x10
    s32 m_nW14;                   // +0x14
    s32 m_nY18;                   // +0x18
    s32 m_nH1C;                   // +0x1C
};
static_assert(sizeof(PhysViewportEntry32_P4) == 0x20, "PhysViewportEntry32_P4");

struct PhysSurfaceView_P4
{
    u8 m_Pad00[0x18];
    s32 m_nCurOffX18;             // +0x18
    s32 m_nCurOffY1C;             // +0x1C
    f32 m_flAlpha20;              // +0x20
    u8 m_Pad24[0x24];
    s32 m_nCurDeltaH48;           // +0x48
    u8 m_Pad4C[0xA4];
    PhysViewportEntry32_P4* m_pStackF0; // +0xF0
    u8 m_PadF8[0x10];
    s32 m_nStackCount108;         // +0x108
    u8 m_Pad10C[0x0C];
    void* m_pWindowHandle118;     // +0x118
};

struct PhysVTFImgFmt16_P4
{
    u8 m_Pad00[0x08];
    u8 m_nBytesPerBlock08;        // +0x08
    u8 m_Pad09[0x06];
    u8 m_nFlags0F;                // +0x0F
};
static_assert(sizeof(PhysVTFImgFmt16_P4) == 0x10, "PhysVTFImgFmt16_P4");

struct PhysVTFObj_P4
{
    u8 m_Pad00[0x10];
    s32 m_nWidth10;               // +0x10
    s32 m_nHeight14;              // +0x14
    u32 m_nPad18;
    s32 m_nFormat1C;              // +0x1C
};

struct IPhysSurfaceCursor_P4
{
    virtual void C00() = 0; virtual void C01() = 0; virtual void C02() = 0; virtual void C03() = 0;
    virtual void C04() = 0; virtual void C05() = 0; virtual void C06() = 0; virtual void C07() = 0;
    virtual void C08() = 0; virtual void C09() = 0; virtual void C0A() = 0; virtual void C0B() = 0;
    virtual void SetCursorLocked60(void* hWnd, void* pRect) = 0; // +0x60
};

struct IPhysClientRender_P4
{
    virtual void R00(); virtual void R01(); virtual void R02(); virtual void R03();
    virtual void R04(); virtual void R05(); virtual void R06(); virtual void R07();
    virtual void R08(); virtual void R09(); virtual void R0A(); virtual void R0B();
    virtual void R0C(); virtual void R0D(); virtual void R0E(); virtual void R0F();
    virtual void R10(); virtual void R11(); virtual void R12(); virtual void R13();
    virtual void R14();
    virtual void BeginViewA8();               // +0xA8
    virtual void SetViewParamB0(f32 flVal);   // +0xB0
};

struct IPhysSurfaceChild_P4
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06();
    virtual void* GetOrCall38(); // +0x38
};

struct IPhysProxyEnt_P4
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0; virtual void E0E() = 0; virtual void E0F() = 0;
    virtual void E10() = 0; virtual void E11() = 0; virtual void E12() = 0; virtual void E13() = 0;
    virtual void E14() = 0; virtual void E15() = 0; virtual void E16() = 0; virtual void E17() = 0;
    virtual void E18() = 0; virtual void E19() = 0; virtual void E1A() = 0; virtual void E1B() = 0;
    virtual void E1C() = 0; virtual void E1D() = 0; virtual void E1E() = 0; virtual void E1F() = 0;
    virtual void E20() = 0; virtual void E21() = 0; virtual void E22() = 0; virtual void E23() = 0;
    virtual void E24() = 0; virtual void E25() = 0; virtual void E26() = 0; virtual void E27() = 0;
    virtual void E28() = 0; virtual void E29() = 0; virtual void E2A() = 0; virtual void E2B() = 0;
    virtual void E2C() = 0; virtual void E2D() = 0; virtual void E2E() = 0; virtual void E2F() = 0;
    virtual void E30() = 0; virtual void E31() = 0; virtual void E32() = 0; virtual void E33() = 0;
    virtual void E34() = 0; virtual void E35() = 0; virtual void E36() = 0; virtual void E37() = 0;
    virtual void E38() = 0; virtual void E39() = 0; virtual void E3A() = 0; virtual void E3B() = 0;
    virtual void E3C() = 0; virtual void E3D() = 0; virtual void E3E() = 0; virtual void E3F() = 0;
    virtual void E40() = 0; virtual void E41() = 0; virtual void E42() = 0; virtual void E43() = 0;
    virtual void E44() = 0; virtual void E45() = 0; virtual void E46() = 0; virtual void E47() = 0;
    virtual void E48() = 0; virtual void E49() = 0; virtual void E4A() = 0; virtual void E4B() = 0;
    virtual void E4C() = 0; virtual void E4D() = 0; virtual void E4E() = 0; virtual void E4F() = 0;
    virtual void E50() = 0; virtual void E51() = 0; virtual void E52() = 0; virtual void E53() = 0;
    virtual void E54() = 0; virtual void E55() = 0; virtual void E56() = 0; virtual void E57() = 0;
    virtual void E58() = 0; virtual void E59() = 0; virtual void E5A() = 0; virtual void E5B() = 0;
    virtual void E5C() = 0; virtual void E5D() = 0; virtual void E5E() = 0; virtual void E5F() = 0;
    virtual void E60() = 0; virtual void E61() = 0; virtual void E62() = 0; virtual void E63() = 0;
    virtual void E64() = 0; virtual void E65() = 0; virtual void E66() = 0; virtual void E67() = 0;
    virtual void E68() = 0; virtual void E69() = 0; virtual void E6A() = 0; virtual void E6B() = 0;
    virtual void E6C() = 0; virtual void E6D() = 0; virtual void E6E() = 0; virtual void E6F() = 0;
    virtual void E70() = 0; virtual void E71() = 0;
    virtual f32 GetAnimRate390() = 0; // +0x390
    virtual f32 GetAnimPhase398() = 0;// +0x398
};

struct IPhysProxyRenderable_P4
{
    virtual void R00() = 0; virtual void R01() = 0; virtual void R02() = 0; virtual void R03() = 0;
    virtual void R04() = 0; virtual void R05() = 0;
    virtual IPhysProxyEnt_P4* GetBaseEnt30() = 0; // +0x30
};

struct IPhysProxyArg_P4
{
    virtual void A00() = 0;
    virtual IPhysProxyRenderable_P4* GetRenderable08() = 0; // +0x08
};

struct IPhysEntVTable550_P4
{
    virtual void F00() = 0; virtual void F01() = 0; virtual void F02() = 0; virtual void F03() = 0;
    virtual void F04() = 0; virtual void F05() = 0; virtual void F06() = 0; virtual void F07() = 0;
    virtual void F08() = 0; virtual void F09() = 0; virtual void F0A() = 0; virtual void F0B() = 0;
    virtual void F0C() = 0; virtual void F0D() = 0; virtual void F0E() = 0; virtual void F0F() = 0;
    virtual void F10() = 0; virtual void F11() = 0; virtual void F12() = 0; virtual void F13() = 0;
    virtual void F14() = 0; virtual void F15() = 0; virtual void F16() = 0; virtual void F17() = 0;
    virtual void F18() = 0; virtual void F19() = 0; virtual void F1A() = 0; virtual void F1B() = 0;
    virtual void F1C() = 0; virtual void F1D() = 0; virtual void F1E() = 0; virtual void F1F() = 0;
    virtual void F20() = 0; virtual void F21() = 0; virtual void F22() = 0; virtual void F23() = 0;
    virtual void F24() = 0; virtual void F25() = 0; virtual void F26() = 0; virtual void F27() = 0;
    virtual void F28() = 0; virtual void F29() = 0; virtual void F2A() = 0; virtual void F2B() = 0;
    virtual void F2C() = 0; virtual void F2D() = 0; virtual void F2E() = 0; virtual void F2F() = 0;
    virtual void F30() = 0; virtual void F31() = 0; virtual void F32() = 0; virtual void F33() = 0;
    virtual void F34() = 0; virtual void F35() = 0; virtual void F36() = 0; virtual void F37() = 0;
    virtual void F38() = 0; virtual void F39() = 0; virtual void F3A() = 0; virtual void F3B() = 0;
    virtual void F3C() = 0; virtual void F3D() = 0; virtual void F3E() = 0; virtual void F3F() = 0;
    virtual void F40() = 0; virtual void F41() = 0; virtual void F42() = 0; virtual void F43() = 0;
    virtual void F44() = 0; virtual void F45() = 0; virtual void F46() = 0; virtual void F47() = 0;
    virtual void F48() = 0; virtual void F49() = 0; virtual void F4A() = 0; virtual void F4B() = 0;
    virtual void F4C() = 0; virtual void F4D() = 0; virtual void F4E() = 0; virtual void F4F() = 0;
    virtual void F50() = 0; virtual void F51() = 0; virtual void F52() = 0; virtual void F53() = 0;
    virtual void F54() = 0; virtual void F55() = 0; virtual void F56() = 0; virtual void F57() = 0;
    virtual void F58() = 0; virtual void F59() = 0; virtual void F5A() = 0; virtual void F5B() = 0;
    virtual void F5C() = 0; virtual void F5D() = 0; virtual void F5E() = 0; virtual void F5F() = 0;
    virtual void F60() = 0; virtual void F61() = 0; virtual void F62() = 0; virtual void F63() = 0;
    virtual void F64() = 0; virtual void F65() = 0; virtual void F66() = 0; virtual void F67() = 0;
    virtual void F68() = 0; virtual void F69() = 0; virtual void F6A() = 0; virtual void F6B() = 0;
    virtual void F6C() = 0; virtual void F6D() = 0; virtual void F6E() = 0; virtual void F6F() = 0;
    virtual void F70() = 0; virtual void F71() = 0; virtual void F72() = 0; virtual void F73() = 0;
    virtual void F74() = 0; virtual void F75() = 0; virtual void F76() = 0; virtual void F77() = 0;
    virtual void F78() = 0; virtual void F79() = 0; virtual void F7A() = 0; virtual void F7B() = 0;
    virtual void F7C() = 0; virtual void F7D() = 0; virtual void F7E() = 0; virtual void F7F() = 0;
    virtual void F80() = 0; virtual void F81() = 0; virtual void F82() = 0; virtual void F83() = 0;
    virtual void F84() = 0; virtual void F85() = 0; virtual void F86() = 0; virtual void F87() = 0;
    virtual void F88() = 0; virtual void F89() = 0; virtual void F8A() = 0; virtual void F8B() = 0;
    virtual void F8C() = 0; virtual void F8D() = 0; virtual void F8E() = 0; virtual void F8F() = 0;
    virtual void F90() = 0; virtual void F91() = 0; virtual void F92() = 0; virtual void F93() = 0;
    virtual void F94() = 0; virtual void F95() = 0; virtual void F96() = 0; virtual void F97() = 0;
    virtual void F98() = 0; virtual void F99() = 0; virtual void F9A() = 0; virtual void F9B() = 0;
    virtual void F9C() = 0; virtual void F9D() = 0; virtual void F9E() = 0; virtual void F9F() = 0;
    virtual void FA0() = 0; virtual void FA1() = 0; virtual void FA2() = 0; virtual void FA3() = 0;
    virtual void FA4() = 0; virtual void FA5() = 0; virtual void FA6() = 0; virtual void FA7() = 0;
    virtual void FA8() = 0; virtual void FA9() = 0;
    virtual void OnDirtyFlag550() = 0; // +0x550
};

struct IPhysGetBasis288_P4
{
    virtual void B00() = 0; virtual void B01() = 0; virtual void B02() = 0; virtual void B03() = 0;
    virtual void B04() = 0; virtual void B05() = 0; virtual void B06() = 0; virtual void B07() = 0;
    virtual void B08() = 0; virtual void B09() = 0; virtual void B0A() = 0; virtual void B0B() = 0;
    virtual void B0C() = 0; virtual void B0D() = 0; virtual void B0E() = 0; virtual void B0F() = 0;
    virtual void B10() = 0; virtual void B11() = 0; virtual void B12() = 0; virtual void B13() = 0;
    virtual void B14() = 0; virtual void B15() = 0; virtual void B16() = 0; virtual void B17() = 0;
    virtual void B18() = 0; virtual void B19() = 0; virtual void B1A() = 0; virtual void B1B() = 0;
    virtual void B1C() = 0; virtual void B1D() = 0; virtual void B1E() = 0; virtual void B1F() = 0;
    virtual void B20() = 0; virtual void B21() = 0; virtual void B22() = 0; virtual void B23() = 0;
    virtual void B24() = 0; virtual void B25() = 0; virtual void B26() = 0; virtual void B27() = 0;
    virtual void B28() = 0; virtual void B29() = 0; virtual void B2A() = 0; virtual void B2B() = 0;
    virtual void B2C() = 0; virtual void B2D() = 0; virtual void B2E() = 0; virtual void B2F() = 0;
    virtual void B30() = 0; virtual void B31() = 0; virtual void B32() = 0; virtual void B33() = 0;
    virtual void B34() = 0; virtual void B35() = 0; virtual void B36() = 0; virtual void B37() = 0;
    virtual void B38() = 0; virtual void B39() = 0; virtual void B3A() = 0; virtual void B3B() = 0;
    virtual void B3C() = 0; virtual void B3D() = 0; virtual void B3E() = 0; virtual void B3F() = 0;
    virtual void B40() = 0; virtual void B41() = 0; virtual void B42() = 0; virtual void B43() = 0;
    virtual void B44() = 0; virtual void B45() = 0; virtual void B46() = 0; virtual void B47() = 0;
    virtual void B48() = 0; virtual void B49() = 0; virtual void B4A() = 0; virtual void B4B() = 0;
    virtual void B4C() = 0; virtual void B4D() = 0; virtual void B4E() = 0; virtual void B4F() = 0;
    virtual void B50() = 0;
    virtual void GetBasis288(Vector* pFwd, Vector* pRight, Vector* pUp) = 0; // +0x288
};

struct PhysCvarInt6C_P4
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

extern "C"
{
    extern f32 g_flInchesToMeters_P4;
    extern f32 g_flMetersToInches_P4;
    extern Vector g_vecGlobalOrigin_P4;
    extern s32 g_nViewportX_P4;
    extern s32 g_nViewportY_P4;
    extern s32 g_nViewportW_P4;
    extern s32 g_nViewportH_P4;
    extern PhysVTFImgFmt16_P4 g_PhysVTFFmts_P4[];
    extern u8 g_bSurfaceClipCursor_P4;
    extern u8 g_bSurfaceCursorLocked_P4;
    extern void* g_pSurfaceClipRect_P4;
    extern IPhysSurfaceCursor_P4* g_pSurfaceInput_P4;
    extern IPhysClientRender_P4 g_PhysClientRender_P4;
    extern IPhysSurfaceChild_P4 g_PhysSurfaceMgr_P4;
    extern Vector g_vecBasisFwd_P4;
    extern Vector g_vecBasisRight_P4;
    extern Vector g_vecBasisUp_P4;
    extern PhysCvarInt6C_P4* g_pPhysDirtyCvar_P4;
    extern s32 Phys_UniformGenerateRandom_P4(void* pStream);
    extern f32 Phys_Powf_P4(f32 x, f32 y);
    extern f32 Phys_GetFloatVal_P4(void* pObj);
    extern u64 Phys_Dispatch3Args_P4(void* a, void* b, void* c);
    extern u64 Phys_DispatchOther_P4(void* pObj);
}

// @decomp va=0x1405a9370 symbol=Phys_SetDirtyBit12_P4 status=cleaned name=Phys_SetDirtyBit12_P4 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_SetDirtyBit12_P4(IPhysEntVTable550_P4* pEnt)
{
    u32 nFlags = *(u32*)((u8*)pEnt + 0x3EC);
    if ((nFlags & 0x1000u) && g_pPhysDirtyCvar_P4->m_nInt6C != 0)
        return;
    *(u32*)((u8*)pEnt + 0x3EC) = nFlags | 0x1000u;
    pEnt->OnDirtyFlag550();
}

// @decomp va=0x1405a93a0 symbol=Phys_SetDirtyBit13_P4 status=cleaned name=Phys_SetDirtyBit13_P4 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_SetDirtyBit13_P4(IPhysEntVTable550_P4* pEnt)
{
    u32 nFlags = *(u32*)((u8*)pEnt + 0x3EC);
    if ((nFlags & 0x2000u) && g_pPhysDirtyCvar_P4->m_nInt6C != 0)
        return;
    *(u32*)((u8*)pEnt + 0x3EC) = nFlags | 0x2000u;
    pEnt->OnDirtyFlag550();
}



// ============================================================================
// Wave 4 Batch 5: Prong A compact physics/surface/client wrappers
// ============================================================================

struct IPhysClientVTable_P5
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V28(); virtual void V30(); virtual void V38();
    virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58();
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78();
    virtual void V80(); virtual void V88(); virtual void V90(); virtual void V98();
    virtual void VA0(); virtual void VA8(); virtual void VB0(); virtual void VB8();
    virtual void VC0(); virtual void VC8(); virtual void VD0(); virtual void VD8();
    virtual void VE0();
};

struct IPhysViewportSub_P5
{
    virtual void P00() = 0; virtual void P01() = 0; virtual void P02() = 0; virtual void P03() = 0;
    virtual void P04() = 0; virtual void P05() = 0; virtual void P06() = 0; virtual void P07() = 0;
    virtual void P08() = 0; virtual void P09() = 0; virtual void P0A() = 0; virtual void P0B() = 0;
    virtual void P0C() = 0; virtual void P0D() = 0; virtual void P0E() = 0; virtual void P0F() = 0;
    virtual void P10() = 0; virtual void P11() = 0; virtual void P12() = 0; virtual void P13() = 0;
    virtual void P14() = 0; virtual void P15() = 0; virtual void P16() = 0; virtual void P17() = 0;
    virtual void P18() = 0; virtual void P19() = 0;
    virtual void CallD0() = 0; // +0xD0
    virtual void P1B() = 0; virtual void P1C() = 0; virtual void P1D() = 0; virtual void P1E() = 0;
    virtual void P1F() = 0; virtual void P20() = 0; virtual void P21() = 0; virtual void P22() = 0;
    virtual void P23() = 0; virtual void P24() = 0; virtual void P25() = 0;
    virtual void Call130() = 0; // +0x130
    virtual void P27() = 0; virtual void P28() = 0; virtual void P29() = 0; virtual void P2A() = 0;
    virtual void P2B() = 0; virtual void P2C() = 0; virtual void P2D() = 0; virtual void P2E() = 0;
    virtual void Call178() = 0; // +0x178
};

struct IPhysCollisionObj_P5
{
    virtual void C00() = 0; virtual void C01() = 0; virtual void C02() = 0; virtual void C03() = 0;
    virtual void Call20(void* pArg1, bool bArg2) = 0; // +0x20
    virtual void C05() = 0; virtual void C06() = 0;
    virtual void Call38(void* pArg1, void* pArg2) = 0; // +0x38
};

struct IPhysParseObj_P5
{
    virtual void P00() = 0; virtual void P01() = 0; virtual void P02() = 0; virtual void P03() = 0;
    virtual void P04() = 0; virtual void P05() = 0; virtual void P06() = 0;
    virtual void Call38(s32 a, s32 b) = 0; // +0x38
};

struct PhysPrecacherObj_P5
{
    u8 m_Pad00[0x18];
    void (*m_pfnPrecache18)(void* pRes, bool bFlag); // +0x18
};

struct PhysPackedHdr_P5
{
    u32 m_nPad00;
    u16 m_wCount04;               // +0x04
};

struct PhysPackedParser_P5
{
    u64 m_nPad00;
    PhysPackedHdr_P5* m_pHdr08;   // +0x08
    u8 m_Pad10[0x18];
    s32 m_nPos28;                 // +0x28
};

struct PhysAppSystemEntry16_P5
{
    void* m_pSystem00;            // +0x00
    const char* m_pszName08;      // +0x08
};

struct PhysAppSystemList_P5
{
    u64 m_nPad00;
    PhysAppSystemEntry16_P5* m_pEntries08; // +0x08
};

extern "C"
{
    extern u8 g_PhysClientCoreRaw_P5[];
    extern IPhysClientVTable_P5* g_pPhysClientSub_P5;
    extern u8 g_PhysSurfaceCoreRaw_P5[];
    extern IPhysClientVTable_P5* g_pPhysSurfaceSub_P5;
    extern PhysCvarInt6C_P4* g_pPhysFlagCvarA_P5;
    extern PhysCvarInt6C_P4* g_pPhysFlagCvarB_P5;
    extern u8 g_bPhysFlagOut_P5;
    extern u32 g_nPhysDataOff_P5;
    extern void (*g_pfnSurfaceHook33_P5)(void* a, void* b, void* c);
    extern u8 g_PhysSurfPropsDefault_P5[];
    extern u8 g_PhysClientInit15Obj_P5[];
    extern s32 Phys_CheckActive66D190_P5();
    extern void Phys_DebugLog1E0860_P5(const char* pszFmt, void* pArg);
    extern void Phys_SurfacePost207_P5(void* pThis);
    extern void Phys_ClientInit15_P5(void* pObj);
    extern void Phys_EventFire9B520_P5(void* pEvent);
}

// @decomp va=0x1405baca0 symbol=CHLClient_Fwd17_P5 status=cleaned name=CHLClient::vfunc_17 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd17_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->VC0(); }

// @decomp va=0x1405bacc0 symbol=CHLClient_Fwd18_P5 status=cleaned name=CHLClient::vfunc_18 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd18_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->VC8(); }

// @decomp va=0x1405bace0 symbol=CHLClient_Fwd19_P5 status=cleaned name=CHLClient::vfunc_19 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd19_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->VD0(); }

// @decomp va=0x1405bad00 symbol=CHLClient_Fwd20_P5 status=cleaned name=CHLClient::vfunc_20 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd20_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->VE0(); }

// @decomp va=0x1405bad60 symbol=CHLClient_Fwd22_P5 status=cleaned name=CHLClient::vfunc_22 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd22_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V78(); }

// @decomp va=0x1405bad80 symbol=CHLClient_Fwd23_P5 status=cleaned name=CHLClient::vfunc_23 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd23_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V80(); }

// @decomp va=0x1405bada0 symbol=CHLClient_Fwd24_P5 status=cleaned name=CHLClient::vfunc_24 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd24_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V88(); }

// @decomp va=0x1405badc0 symbol=CHLClient_Fwd29_P5 status=cleaned name=CHLClient::vfunc_29 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd29_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V28(); }

// @decomp va=0x1405bb080 symbol=CHLClient_Fwd31_P5 status=cleaned name=CHLClient::vfunc_31 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd31_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V38(); }

// @decomp va=0x1405bb0a0 symbol=CHLClient_Fwd32_P5 status=cleaned name=CHLClient::vfunc_32 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd32_P5() { ((IPhysClientVTable_P5*)g_PhysClientCoreRaw_P5)->V40(); }

// @decomp va=0x1405bb0c0 symbol=CHLClient_Fwd33_P5 status=cleaned name=CHLClient::vfunc_33 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd33_P5() { g_pPhysClientSub_P5->V48(); }

// @decomp va=0x1405bb270 symbol=CHLClient_Fwd34_P5 status=cleaned name=CHLClient::vfunc_34 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Fwd34_P5() { g_pPhysClientSub_P5->V50(); }

// @decomp va=0x140549e50 symbol=CMatSystemSurface_Fwd188_P5 status=cleaned name=CMatSystemSurface::vfunc_188 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Fwd188_P5() { g_pPhysSurfaceSub_P5->V68(); }

// @decomp va=0x1405aa090 symbol=Phys_IsSystemReady_P5 status=cleaned name=Phys_IsSystemReady_P5 subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_IsSystemReady_P5()
{
    return Phys_CheckActive66D190_P5() != 0;
}

// @decomp va=0x1405b9520 symbol=Phys_SyncCvarFlag_P5 status=cleaned name=Phys_SyncCvarFlag_P5 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_SyncCvarFlag_P5()
{
    g_bPhysFlagOut_P5 = (g_pPhysFlagCvarA_P5->m_nInt6C != 0);
}

// @decomp va=0x1405aa320 symbol=Phys_ReadDynamicByte_P5 status=cleaned name=Phys_ReadDynamicByte_P5 subsys=physics
extern "C" DECOMP_NOINLINE u8 Phys_ReadDynamicByte_P5(u8* pObj)
{
    return (*(u8**)(pObj + 0x2240))[g_nPhysDataOff_P5];
}

// @decomp va=0x1405b9170 symbol=FullscreenViewport_Fwd273_P5 status=cleaned name=FullscreenViewport::vfunc_273 subsys=physics
extern "C" DECOMP_NOINLINE void FullscreenViewport_Fwd273_P5(u8* pThis)
{
    (*(IPhysViewportSub_P5**)(pThis + 0x2E8))->CallD0();
}

// @decomp va=0x1405b9190 symbol=FullscreenViewport_Fwd274_P5 status=cleaned name=FullscreenViewport::vfunc_274 subsys=physics
extern "C" DECOMP_NOINLINE void FullscreenViewport_Fwd274_P5(u8* pThis)
{
    (*(IPhysViewportSub_P5**)(pThis + 0x2E8))->Call178();
}

// @decomp va=0x1405b91c0 symbol=FullscreenViewport_Fwd4_P5 status=cleaned name=FullscreenViewport::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void FullscreenViewport_Fwd4_P5(u8* pThis)
{
    (*(IPhysViewportSub_P5**)(pThis + 0x18))->Call130();
}

// @decomp va=0x140589570 symbol=IVP_BetterDebugmanager_Log0_P5 status=cleaned name=IVP_BetterDebugmanager::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void IVP_BetterDebugmanager_Log0_P5(void* pThis, void* pUnused, void* pMsg)
{
    (void)pThis; (void)pUnused;
    Phys_DebugLog1E0860_P5("%s", pMsg);
}

// @decomp va=0x140595ac0 symbol=Phys_InitInlineBuf600_P5 status=cleaned name=Phys_InitInlineBuf600_P5 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_InitInlineBuf600_P5(u8* pObj)
{
    *(void**)(pObj + 0x618) = pObj + 0x600;
}

// @decomp va=0x140595eb0 symbol=CVPhysicsPackedParser_AtEnd2_P5 status=cleaned name=CVPhysicsPackedParser::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE bool CVPhysicsPackedParser_AtEnd2_P5(PhysPackedParser_P5* pThis)
{
    return pThis->m_nPos28 >= (s32)pThis->m_pHdr08->m_wCount04;
}

// @decomp va=0x1405b9000 symbol=Phys_IsCvarFlagEnabled_P5 status=cleaned name=Phys_IsCvarFlagEnabled subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_IsCvarFlagEnabled_P5()
{
    return g_pPhysFlagCvarB_P5->m_nInt6C != 0;
}

// @decomp va=0x1405b93d0 symbol=CClientDLLSharedAppSystems_GetSystem1_P5 status=cleaned name=CClientDLLSharedAppSystems::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* CClientDLLSharedAppSystems_GetSystem1_P5(PhysAppSystemList_P5* pThis, s32 nIdx)
{
    return pThis->m_pEntries08[nIdx].m_pSystem00;
}

// @decomp va=0x14058b410 symbol=CPhysCollideCompactSurface_GetSize3_P5 status=cleaned name=CPhysCollideCompactSurface::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE u32 CPhysCollideCompactSurface_GetSize3_P5(u8* pThis)
{
    return (*(u32*)(*(u8**)(pThis + 8) + 0x1C) >> 8) + 0x1C;
}

// @decomp va=0x14058c6f0 symbol=CPhysicsCollision_FwdCollide5_P5 status=cleaned name=CPhysicsCollision::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollision_FwdCollide5_P5(void* pThis, void* pArg1, IPhysCollisionObj_P5* pObj, bool bFlag)
{
    (void)pThis;
    pObj->Call20(pArg1, bFlag);
}

// @decomp va=0x1405a9340 symbol=Phys_OffsetPtr18_P5 status=cleaned name=Phys_OffsetPtr18 subsys=physics
extern "C" DECOMP_NOINLINE u8* Phys_OffsetPtr18_P5(u8* pObj)
{
    return pObj ? (pObj + 0x18) : 0;
}

// @decomp va=0x1405a9350 symbol=Phys_OffsetPtr10_P5 status=cleaned name=Phys_OffsetPtr10 subsys=physics
extern "C" DECOMP_NOINLINE u8* Phys_OffsetPtr10_P5(u8* pObj)
{
    return pObj ? (pObj + 0x10) : 0;
}

// @decomp va=0x1405a9360 symbol=Phys_OffsetPtr20_P5 status=cleaned name=Phys_OffsetPtr20 subsys=physics
extern "C" DECOMP_NOINLINE u8* Phys_OffsetPtr20_P5(u8* pObj)
{
    return pObj ? (pObj + 0x20) : 0;
}

// @decomp va=0x1405acd30 symbol=Phys_IsNotBit4_3EC_P5 status=cleaned name=Phys_IsNotBit4_3EC subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_IsNotBit4_3EC_P5(u8* pObj)
{
    return ((*(u32*)(pObj + 0x3EC) >> 4) & 1u) == 0;
}

// @decomp va=0x1405458b0 symbol=CMatSystemSurface_FwdHook33_P5 status=cleaned name=CMatSystemSurface::vfunc_33 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_FwdHook33_P5(void* pThis, void* pB, void* pA, void* pC)
{
    (void)pThis;
    g_pfnSurfaceHook33_P5(pA, pB, pC);
}

// @decomp va=0x140548e70 symbol=CMatSystemSurface_IsCursorVisible120_P5 status=cleaned name=CMatSystemSurface::vfunc_120 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_IsCursorVisible120_P5(u8* pThis)
{
    return (*(u8*)(pThis + 0x10140) >> 4) & 1u;
}

// @decomp va=0x140544bf0 symbol=CMatSystemSurface_GetScreenSize27_P5 status=cleaned name=CMatSystemSurface::vfunc_27 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetScreenSize27_P5(u8* pThis, s32* pW, s32* pH)
{
    *pW = *(s32*)(pThis + 0x40);
    *pH = *(s32*)(pThis + 0x44);
}

// @decomp va=0x140549790 symbol=CMatSystemSurface_MarkDirty207_P5 status=cleaned name=CMatSystemSurface::vfunc_207 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_MarkDirty207_P5(u8* pThis)
{
    *(u8*)(pThis + 0xB0) = 1;
    Phys_SurfacePost207_P5(pThis);
}

// @decomp va=0x1405933d0 symbol=CVPhysicsParse_Reset8_P5 status=cleaned name=CVPhysicsParse::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsParse_Reset8_P5(IPhysParseObj_P5* pThis)
{
    pThis->Call38(0, 0);
}

// @decomp va=0x14059cde0 symbol=Phys_CompareKey8_P5 status=cleaned name=Phys_CompareKey8_P5 subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_CompareKey8_P5(u8* pA, u8* pB)
{
    return *(u64*)(pA + 8) < *(u64*)(pB + 8);
}

// @decomp va=0x1405accf0 symbol=Phys_HasFlag1A0C_Bit4_P5 status=cleaned name=Phys_HasFlag1A0C_Bit4 subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_HasFlag1A0C_Bit4_P5(u8* pObj)
{
    return (*(u32*)(pObj + 0x1A0C) >> 4) & 1u;
}

// @decomp va=0x1405acd00 symbol=Phys_HasFlag1A0C_Bit5_P5 status=cleaned name=Phys_HasFlag1A0C_Bit5 subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_HasFlag1A0C_Bit5_P5(u8* pObj)
{
    return (*(u32*)(pObj + 0x1A0C) >> 5) & 1u;
}

// @decomp va=0x1405acd20 symbol=Phys_HasFlag1A0C_Bit7_P5 status=cleaned name=Phys_HasFlag1A0C_Bit7_P5 subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_HasFlag1A0C_Bit7_P5(u8* pObj)
{
    return (*(u32*)(pObj + 0x1A0C) >> 7) & 1u;
}

// @decomp va=0x1405babf0 symbol=CHLClient_Init15_P5 status=cleaned name=CHLClient::vfunc_15 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_Init15_P5()
{
    Phys_ClientInit15_P5(g_PhysClientInit15Obj_P5);
}

// @decomp va=0x14059c150 symbol=CEventSystem_Dispatch10_P5 status=cleaned name=CEventSystem::vfunc_10 subsys=physics
extern "C" DECOMP_NOINLINE void CEventSystem_Dispatch10_P5(void* pThis, void* pEvent)
{
    (void)pThis;
    if (pEvent)
    {
        Phys_EventFire9B520_P5(pEvent);
    }
}


// ============================================================================
// Wave 4 Batch 6: Large call-chain Physics, Qhull & Surface routines (105..351B)
// ============================================================================

struct QhullFacetObj_P6
{
    void* m_pNext00;              // +0x00
    u8 m_Pad08[0x10];
    void** m_ppNormal18;          // +0x18
    u64 m_nPad20;
    void** m_ppCenter28;          // +0x28
    u8 m_Pad30[0x10];
    void* m_pSet40;               // +0x40
    void* m_pSet48;               // +0x48
    void* m_pSet50;               // +0x50
    void* m_pSet58;               // +0x58
    void* m_pSet60;               // +0x60
    u32 m_nPad68;
    u32 m_nId6C;                  // +0x6C
};

struct QhullMemState_P6
{
    u8 m_Pad00[0x1E0];
    s32 m_nFacetSlot1E0;          // +0x1E0
};

struct SurfaceCharDrawInfo_P6
{
    s32 m_nX00;                   // +0x00
    s32 m_nY04;                   // +0x04
    u8* m_pVerts08;               // +0x08
    s32 m_nTexId10;               // +0x10
    u32 m_nPad14;
    s32 m_nAdv18;                 // +0x18
    s32 m_nOff1C;                 // +0x1C
    u8 m_Pad20[0x0E];
    u8 m_bValid2E;                // +0x2E
    u8 m_bHasVerts2F;             // +0x2F
};

struct SurfaceVert16_P6
{
    u64 a, b;
};

struct AimTargetNode16_P6
{
    void* m_pEnt00;               // +0x00
    u16 m_wPrev08;                // +0x08
    u16 m_wNext0A;                // +0x0A
    u32 m_nPad0C;
};
static_assert(sizeof(AimTargetNode16_P6) == 0x10, "AimTargetNode16_P6");

struct AimTargetList_P6
{
    u8 m_Pad00[0x20];
    AimTargetNode16_P6* m_pNodes20; // +0x20
    u8 m_Pad28[0x10];
    u16 m_wHead38;                // +0x38
    u16 m_wTail3A;                // +0x3A
    u16 m_wPad3C;
    u16 m_wCount3E;               // +0x3E
};

struct IAimTargetEnt_P6
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0; virtual void E0E() = 0; virtual void E0F() = 0;
    virtual void E10() = 0; virtual void E11() = 0; virtual void E12() = 0; virtual void E13() = 0;
    virtual void E14() = 0; virtual void E15() = 0; virtual void E16() = 0; virtual void E17() = 0;
    virtual void E18() = 0; virtual void E19() = 0; virtual void E1A() = 0; virtual void E1B() = 0;
    virtual void E1C() = 0; virtual void E1D() = 0; virtual void E1E() = 0; virtual void E1F() = 0;
    virtual void E20() = 0; virtual void E21() = 0; virtual void E22() = 0; virtual void E23() = 0;
    virtual void E24() = 0; virtual void E25() = 0; virtual void E26() = 0; virtual void E27() = 0;
    virtual void E28() = 0; virtual void E29() = 0; virtual void E2A() = 0; virtual void E2B() = 0;
    virtual void E2C() = 0; virtual void E2D() = 0; virtual void E2E() = 0; virtual void E2F() = 0;
    virtual void E30() = 0; virtual void E31() = 0; virtual void E32() = 0; virtual void E33() = 0;
    virtual void E34() = 0; virtual void E35() = 0; virtual void E36() = 0; virtual void E37() = 0;
    virtual void E38() = 0; virtual void E39() = 0; virtual void E3A() = 0; virtual void E3B() = 0;
    virtual void E3C() = 0; virtual void E3D() = 0; virtual void E3E() = 0; virtual void E3F() = 0;
    virtual void E40() = 0; virtual void E41() = 0; virtual void E42() = 0; virtual void E43() = 0;
    virtual void E44() = 0; virtual void E45() = 0; virtual void E46() = 0; virtual void E47() = 0;
    virtual void E48() = 0; virtual void E49() = 0; virtual void E4A() = 0; virtual void E4B() = 0;
    virtual void E4C() = 0; virtual void E4D() = 0; virtual void E4E() = 0; virtual void E4F() = 0;
    virtual void E50() = 0; virtual void E51() = 0; virtual void E52() = 0; virtual void E53() = 0;
    virtual void E54() = 0; virtual void E55() = 0; virtual void E56() = 0; virtual void E57() = 0;
    virtual void E58() = 0; virtual void E59() = 0; virtual void E5A() = 0; virtual void E5B() = 0;
    virtual void E5C() = 0; virtual void E5D() = 0; virtual void E5E() = 0; virtual void E5F() = 0;
    virtual void E60() = 0; virtual void E61() = 0; virtual void E62() = 0; virtual void E63() = 0;
    virtual void E64() = 0; virtual void E65() = 0; virtual void E66() = 0; virtual void E67() = 0;
    virtual void E68() = 0; virtual void E69() = 0; virtual void E6A() = 0; virtual void E6B() = 0;
    virtual void E6C() = 0; virtual void E6D() = 0; virtual void E6E() = 0; virtual void E6F() = 0;
    virtual void E70() = 0; virtual void E71() = 0; virtual void E72() = 0; virtual void E73() = 0;
    virtual void E74() = 0; virtual void E75() = 0; virtual void E76() = 0; virtual void E77() = 0;
    virtual void E78() = 0; virtual void E79() = 0; virtual void E7A() = 0; virtual void E7B() = 0;
    virtual void E7C() = 0; virtual void E7D() = 0; virtual void E7E() = 0; virtual void E7F() = 0;
    virtual void E80() = 0; virtual void E81() = 0; virtual void E82() = 0; virtual void E83() = 0;
    virtual void E84() = 0; virtual void E85() = 0; virtual void E86() = 0; virtual void E87() = 0;
    virtual void E88() = 0; virtual void E89() = 0; virtual void E8A() = 0; virtual void E8B() = 0;
    virtual void E8C() = 0; virtual void E8D() = 0; virtual void E8E() = 0; virtual void E8F() = 0;
    virtual void E90() = 0; virtual void E91() = 0; virtual void E92() = 0; virtual void E93() = 0;
    virtual void E94() = 0; virtual void E95() = 0; virtual void E96() = 0; virtual void E97() = 0;
    virtual void E98() = 0; virtual void E99() = 0; virtual void E9A() = 0; virtual void E9B() = 0;
    virtual void E9C() = 0; virtual void E9D() = 0; virtual void E9E() = 0; virtual void E9F() = 0;
    virtual void EA0() = 0; virtual void EA1() = 0; virtual void EA2() = 0; virtual void EA3() = 0;
    virtual void EA4() = 0; virtual void EA5() = 0; virtual void EA6() = 0; virtual void EA7() = 0;
    virtual void EA8() = 0; virtual void EA9() = 0; virtual void EAA() = 0; virtual void EAB() = 0;
    virtual void EAC() = 0; virtual void EAD() = 0; virtual void EAE() = 0; virtual void EAF() = 0;
    virtual void EB0() = 0; virtual void EB1() = 0; virtual void EB2() = 0; virtual void EB3() = 0;
    virtual void EB4() = 0; virtual void EB5() = 0; virtual void EB6() = 0; virtual void EB7() = 0;
    virtual void EB8() = 0; virtual void EB9() = 0; virtual void EBA() = 0; virtual void EBB() = 0;
    virtual void EBC() = 0; virtual void EBD() = 0; virtual void EBE() = 0; virtual void EBF() = 0;
    virtual void EC0() = 0; virtual void EC1() = 0; virtual void EC2() = 0; virtual void EC3() = 0;
    virtual void EC4() = 0; virtual void EC5() = 0; virtual void EC6() = 0; virtual void EC7() = 0;
    virtual void EC8() = 0; virtual void EC9() = 0; virtual void ECA() = 0; virtual void ECB() = 0;
    virtual void ECC() = 0; virtual void ECD() = 0; virtual void ECE() = 0; virtual void ECF() = 0;
    virtual void ED0() = 0; virtual void ED1() = 0; virtual void ED2() = 0; virtual void ED3() = 0;
    virtual void ED4() = 0; virtual void ED5() = 0; virtual void ED6() = 0; virtual void ED7() = 0;
    virtual void ED8() = 0; virtual void ED9() = 0; virtual void EDA() = 0; virtual void EDB() = 0;
    virtual void EDC() = 0;
    virtual bool IsValidAimTarget6E0() = 0; // +0x6E0
};

struct IPhysTexName00_P6
{
    virtual const char* GetName00() = 0;
};

struct IPhysMatVar350_P6
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0;
    virtual void M0C() = 0; virtual void M0D() = 0; virtual void M0E() = 0; virtual void M0F() = 0;
    virtual void M10() = 0; virtual void M11() = 0; virtual void M12() = 0; virtual void M13() = 0;
    virtual void M14() = 0; virtual void M15() = 0; virtual void M16() = 0; virtual void M17() = 0;
    virtual void M18() = 0; virtual void M19() = 0; virtual void M1A() = 0; virtual void M1B() = 0;
    virtual void M1C() = 0; virtual void M1D() = 0; virtual void M1E() = 0; virtual void M1F() = 0;
    virtual void M20() = 0; virtual void M21() = 0; virtual void M22() = 0; virtual void M23() = 0;
    virtual void M24() = 0; virtual void M25() = 0; virtual void M26() = 0; virtual void M27() = 0;
    virtual void M28() = 0; virtual void M29() = 0; virtual void M2A() = 0; virtual void M2B() = 0;
    virtual void M2C() = 0; virtual void M2D() = 0; virtual void M2E() = 0; virtual void M2F() = 0;
    virtual void M30() = 0; virtual void M31() = 0; virtual void M32() = 0; virtual void M33() = 0;
    virtual void M34() = 0; virtual void M35() = 0; virtual void M36() = 0; virtual void M37() = 0;
    virtual void M38() = 0; virtual void M39() = 0; virtual void M3A() = 0; virtual void M3B() = 0;
    virtual void M3C() = 0; virtual void M3D() = 0; virtual void M3E() = 0; virtual void M3F() = 0;
    virtual void M40() = 0; virtual void M41() = 0; virtual void M42() = 0; virtual void M43() = 0;
    virtual void M44() = 0; virtual void M45() = 0; virtual void M46() = 0; virtual void M47() = 0;
    virtual void M48() = 0; virtual void M49() = 0; virtual void M4A() = 0; virtual void M4B() = 0;
    virtual void M4C() = 0; virtual void M4D() = 0; virtual void M4E() = 0; virtual void M4F() = 0;
    virtual void M50() = 0; virtual void M51() = 0; virtual void M52() = 0; virtual void M53() = 0;
    virtual void M54() = 0; virtual void M55() = 0; virtual void M56() = 0; virtual void M57() = 0;
    virtual void M58() = 0; virtual void M59() = 0; virtual void M5A() = 0; virtual void M5B() = 0;
    virtual void M5C() = 0; virtual void M5D() = 0; virtual void M5E() = 0; virtual void M5F() = 0;
    virtual void M60() = 0; virtual void M61() = 0; virtual void M62() = 0; virtual void M63() = 0;
    virtual void M64() = 0; virtual void M65() = 0; virtual void M66() = 0; virtual void M67() = 0;
    virtual void M68() = 0; virtual void M69() = 0; virtual void M6A() = 0; virtual void M6B() = 0;
    virtual void M6C() = 0; virtual void M6D() = 0; virtual void M6E() = 0; virtual void M6F() = 0;
    virtual void M70() = 0; virtual void M71() = 0; virtual void M72() = 0; virtual void M73() = 0;
    virtual void M74() = 0; virtual void M75() = 0; virtual void M76() = 0; virtual void M77() = 0;
    virtual void M78() = 0; virtual void M79() = 0; virtual void M7A() = 0; virtual void M7B() = 0;
    virtual void M7C() = 0; virtual void M7D() = 0; virtual void M7E() = 0; virtual void M7F() = 0;
    virtual void M80() = 0; virtual void M81() = 0; virtual void M82() = 0; virtual void M83() = 0;
    virtual void M84() = 0; virtual void M85() = 0; virtual void M86() = 0; virtual void M87() = 0;
    virtual void M88() = 0; virtual void M89() = 0; virtual void M8A() = 0; virtual void M8B() = 0;
    virtual void M8C() = 0; virtual void M8D() = 0; virtual void M8E() = 0; virtual void M8F() = 0;
    virtual void M90() = 0; virtual void M91() = 0; virtual void M92() = 0; virtual void M93() = 0;
    virtual void M94() = 0; virtual void M95() = 0; virtual void M96() = 0; virtual void M97() = 0;
    virtual void M98() = 0; virtual void M99() = 0; virtual void M9A() = 0; virtual void M9B() = 0;
    virtual void M9C() = 0; virtual void M9D() = 0; virtual void M9E() = 0; virtual void M9F() = 0;
    virtual void MA0() = 0; virtual void MA1() = 0; virtual void MA2() = 0; virtual void MA3() = 0;
    virtual void MA4() = 0; virtual void MA5() = 0; virtual void MA6() = 0; virtual void MA7() = 0;
    virtual void MA8() = 0; virtual void MA9() = 0;
    virtual IPhysTexName00_P6* GetTexture350(u16 wIdx) = 0; // +0x350
};

extern "C"
{
    extern s32 g_qhTraceLevel_P6;
    extern void* g_qhLogFile_P6;
    extern QhullFacetObj_P6* g_qhTraceFacet_P6;
    extern QhullFacetObj_P6* g_qhNewFacet_P6;
    extern s32 g_qhFreelistCount_P6;
    extern s32 g_qhNormalSize_P6;
    extern s32 g_qhCenterSize_P6;
    extern s32 g_qhCenterSizeAlt_P6;
    extern s32 g_qhCenterMode_P6;
    extern s32* g_qhSizeTable_P6;
    extern void** g_qhFreeLists_P6;
    extern QhullMemState_P6* g_qhMemState_P6;
    extern s32 g_qhAbortCheckA_P6;
    extern s32 g_qhAbortCheckB_P6;
    extern s32 g_qhAbortCheckC_P6;
    extern s32 g_qhAbortCheckD_P6;
    extern f64 g_qhMaxDist_P6;
    extern u8 g_qhJmpBuf_P6[];
    extern void Qh_Fprintf_P6(void* pFile, const char* pszFmt, ...);
    [[noreturn]] extern void Qh_Longjmp_P6(void* pBuf, s32 nVal);
    extern void Qh_RemoveFacet_P6(QhullFacetObj_P6* pFacet);
    extern void Qh_SetFree_P6(void** ppSet);
    extern void Phys_SurfaceBindTex_P6(u8* pSurf, s32 nTexId);
    extern bool Phys_SurfaceEmitQuad_P6(SurfaceVert16_P6* pA, SurfaceVert16_P6* pB);
    extern void Phys_SurfaceFlushBatch_P6(u8* pSurf);
    extern u16 Phys_AimListAlloc_P6(void* pList);
    extern void Phys_AimListInitNode_P6(void* pList, u16 wIdx);
    extern s32 Phys_Stricmp_P6(const char* a, const char* b);
    extern void Phys_AnimTexBaseOnBind_P6(u8* pThis, void* pArg);
}

// ============================================================================
// Wave 4 Batch 7: Cat1 Physics, IVP, Surface & ProcessUtils routines
// ============================================================================

struct PhysDListNode10_P7
{
    u8 m_Pad00[0x10];
    PhysDListNode10_P7* m_pPrev10; // +0x10
    PhysDListNode10_P7* m_pNext18; // +0x18
};

struct PhysDListNode08_P7
{
    u64 m_nPad00;
    PhysDListNode08_P7* m_pPrev08; // +0x08
    PhysDListNode08_P7* m_pNext10; // +0x10
};

struct PhysDListOwner_P7
{
    u8 m_Pad00[0x18];
    void* m_pHead18;              // +0x18
    void* m_pTail20;              // +0x20
    u64 m_nPad28;
    u64 m_nCount30;               // +0x30
    u64 m_nPad38;
    u8 m_Sentinel40[8];           // +0x40
};

#pragma pack(push, 2)
struct PhysLinkedElem10_P7
{
    u8 m_Data00[6];
    u16 m_wPrev06;                // +0x06
    u16 m_wNext08;                // +0x08
};
static_assert(sizeof(PhysLinkedElem10_P7) == 0x0A, "PhysLinkedElem10_P7");

struct PhysMultiHead10_P7
{
    u16 m_wHead00;                // +0x00
    u16 m_wTail02;                // +0x02
    u16 m_wCount04;               // +0x04
    u16 m_wPad06;
    u16 m_wPad08;
};
static_assert(sizeof(PhysMultiHead10_P7) == 0x0A, "PhysMultiHead10_P7");
#pragma pack(pop)

struct PhysLinkedList_P7
{
    PhysLinkedElem10_P7* m_pElems00; // +0x00
    u16 m_wCap08;                    // +0x08
    u8 m_Pad0A[0x0E];
    u16 m_wHead18;                   // +0x18
    u16 m_wTail1A;                   // +0x1A
    u16 m_wPad1C;
    u16 m_wCount1E;                  // +0x1E
    u16 m_wPad20;
    u16 m_wMaxIdx22;                 // +0x22
};

struct PhysMultiElem16_P7
{
    u64 m_nData00;
    u16 m_wPrev08;                // +0x08
    u16 m_wNext0A;                // +0x0A
    u32 m_nPad0C;
};
static_assert(sizeof(PhysMultiElem16_P7) == 0x10, "PhysMultiElem16_P7");

struct PhysMultiList_P7
{
    PhysMultiElem16_P7* m_pElems00; // +0x00
    u8 m_Pad08[0x10];
    PhysMultiHead10_P7* m_pHeads18; // +0x18
    u8 m_Pad20[0x28];
    u16* m_pListIdMap48;            // +0x48
    u32 m_nPad50;
    s32 m_nCap54;                   // +0x54
};

struct IPhysSurfaceInput120_P7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void GetCursorPos120(s32* pX, s32* pY) = 0; // +0x120
    virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0;
    virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0;
    virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0; virtual void V30() = 0;
    virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0;
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0;
    virtual void GetScreenBounds1C8(s32* pW, s32* pH) = 0; // +0x1C8
};

struct IPhysProcStream_P7
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void ReadAll20(void* pOutBuf, u64 nMax) = 0; // +0x20
};

struct IPhysProcess_P7
{
    virtual void Release00() = 0; // +0x00
    virtual void P01() = 0; virtual void P02() = 0;
    virtual s32 WaitAndGetCode18() = 0; // +0x18
    virtual void P04() = 0;
    virtual IPhysProcStream_P7* GetOutput28() = 0; // +0x28
};

struct IPhysProcessUtils_P7
{
    virtual void U00() = 0; virtual void U01() = 0; virtual void U02() = 0; virtual void U03() = 0;
    virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0; virtual void U07() = 0;
    virtual void U08() = 0;
    virtual IPhysProcess_P7* StartProcess48(const char* pszCmd, bool bCapture, const char* pszWorkDir) = 0; // +0x48
};

struct IPhysTraceEngine_P7
{
    virtual void T00() = 0; virtual void T01() = 0; virtual void T02() = 0;
    virtual void TraceRay18(void* pRay, u32 nMask, void* pFilter, void* pTrace) = 0; // +0x18
};

struct PhysCompactNode_P7
{
    s32 m_nChildOff00;            // +0x00
    s32 m_nLeafOff04;             // +0x04
    u8 m_Pad08[0x14];
    u8 m_Left1C[1];               // +0x1C
};

struct PhysLedgeVec_P7
{
    s32 m_nCap00;                 // +0x00
    s32 m_nCount04;               // +0x04
    void** m_ppData08;            // +0x08
};

extern "C"
{
    extern bool Phys_DListCheckA_P7(PhysDListOwner_P7* pOwner, PhysDListNode10_P7* pNode, void* pSent);
    extern bool Phys_DListCheckB_P7(PhysDListOwner_P7* pOwner, PhysDListNode08_P7* pNode, void* pSent);
    extern IPhysSurfaceInput120_P7* g_pPhysSurfaceInput_P7;
    extern s32 g_nPhysDataMapOff_P7;
    extern s32 g_nPhysDataMapStride_P7;
    extern f32 g_flPhysTraceNegOne_P7;
    extern IPhysTraceEngine_P7* g_pPhysTraceEngine_P7;
    extern PhysCvarInt6C_P4* g_pPhysTraceDebugCvar_P7;
    extern void Phys_InitRay229510_P7(void* pRay, void* pStart, void* pEnd, void* pMin, void* pMax, void* pExt);
    extern void Phys_DebugDrawTrace_P7(void* pTrace, void* pEnd);
    extern void Phys_LedgeVecGrow_P7(PhysLedgeVec_P7* pVec);
}

// ============================================================================
// Wave 4 Batch 8: Straight-Line Surface, VPhysicsParser & VTF Routines
// ============================================================================

struct IPhysMatRenderCtx_P8
{
    virtual void R00() = 0;
    virtual void Release08() = 0; // +0x08
    virtual void R02() = 0; virtual void R03() = 0; virtual void R04() = 0; virtual void R05() = 0;
    virtual void R06() = 0; virtual void R07() = 0; virtual void R08() = 0; virtual void R09() = 0;
    virtual void R0A() = 0; virtual void R0B() = 0; virtual void R0C() = 0; virtual void R0D() = 0;
    virtual void R0E() = 0; virtual void R0F() = 0; virtual void R10() = 0; virtual void R11() = 0;
    virtual void R12() = 0;
    virtual void BindMat98(void* pMat, void* pProxy) = 0; // +0x98
    virtual void R14() = 0; virtual void R15() = 0; virtual void R16() = 0; virtual void R17() = 0;
    virtual void R18() = 0; virtual void R19() = 0; virtual void R1A() = 0; virtual void R1B() = 0;
    virtual void R1C() = 0; virtual void R1D() = 0; virtual void R1E() = 0; virtual void R1F() = 0;
    virtual void R20() = 0; virtual void R21() = 0; virtual void R22() = 0; virtual void R23() = 0;
    virtual void R24() = 0; virtual void R25() = 0; virtual void R26() = 0; virtual void R27() = 0;
    virtual void R28() = 0; virtual void R29() = 0; virtual void R2A() = 0; virtual void R2B() = 0;
    virtual void R2C() = 0; virtual void R2D() = 0; virtual void R2E() = 0; virtual void R2F() = 0;
    virtual void R30() = 0; virtual void R31() = 0; virtual void R32() = 0; virtual void R33() = 0;
    virtual void R34() = 0; virtual void R35() = 0; virtual void R36() = 0; virtual void R37() = 0;
    virtual void R38() = 0;
    virtual void PopMatrix1C8(s32 nMode) = 0; // +0x1C8
    virtual void R3A() = 0; virtual void R3B() = 0; virtual void R3C() = 0; virtual void R3D() = 0;
    virtual void R3E() = 0; virtual void R3F() = 0; virtual void R40() = 0; virtual void R41() = 0;
    virtual void R42() = 0; virtual void R43() = 0; virtual void R44() = 0; virtual void R45() = 0;
    virtual void R46() = 0; virtual void R47() = 0; virtual void R48() = 0; virtual void R49() = 0;
    virtual void R4A() = 0; virtual void R4B() = 0; virtual void R4C() = 0; virtual void R4D() = 0;
    virtual void R4E() = 0; virtual void R4F() = 0; virtual void R50() = 0; virtual void R51() = 0;
    virtual void R52() = 0; virtual void R53() = 0; virtual void R54() = 0; virtual void R55() = 0;
    virtual void R56() = 0; virtual void R57() = 0; virtual void R58() = 0; virtual void R59() = 0;
    virtual void R5A() = 0; virtual void R5B() = 0; virtual void R5C() = 0; virtual void R5D() = 0;
    virtual void R5E() = 0; virtual void R5F() = 0; virtual void R60() = 0; virtual void R61() = 0;
    virtual void R62() = 0; virtual void R63() = 0; virtual void R64() = 0; virtual void R65() = 0;
    virtual void R66() = 0; virtual void R67() = 0; virtual void R68() = 0; virtual void R69() = 0;
    virtual void R6A() = 0; virtual void R6B() = 0; virtual void R6C() = 0; virtual void R6D() = 0;
    virtual void R6E() = 0; virtual void R6F() = 0; virtual void R70() = 0; virtual void R71() = 0;
    virtual void R72() = 0; virtual void R73() = 0; virtual void R74() = 0; virtual void R75() = 0;
    virtual void R76() = 0; virtual void R77() = 0; virtual void R78() = 0; virtual void R79() = 0;
    virtual void R7A() = 0; virtual void R7B() = 0; virtual void R7C() = 0; virtual void R7D() = 0;
    virtual void R7E() = 0; virtual void R7F() = 0; virtual void R80() = 0; virtual void R81() = 0;
    virtual void R82() = 0; virtual void R83() = 0; virtual void R84() = 0; virtual void R85() = 0;
    virtual void R86() = 0; virtual void R87() = 0; virtual void R88() = 0; virtual void R89() = 0;
    virtual void R8A() = 0; virtual void R8B() = 0; virtual void R8C() = 0; virtual void R8D() = 0;
    virtual void R8E() = 0; virtual void R8F() = 0;
    virtual void PopScissor480() = 0; // +0x480
};

struct IPhysMatSys3F0_P8
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0;
    virtual void GetWindowSize60(void* pWin, s32* pW, s32* pH) = 0; // +0x60
    virtual void* GetFontMgr68(const char* pszName) = 0; // +0x68
    virtual void M0E() = 0; virtual void M0F() = 0;
    virtual void M10() = 0; virtual void M11() = 0; virtual void M12() = 0; virtual void M13() = 0;
    virtual void M14() = 0; virtual void M15() = 0; virtual void M16() = 0; virtual void M17() = 0;
    virtual void M18() = 0; virtual void M19() = 0; virtual void M1A() = 0; virtual void M1B() = 0;
    virtual void M1C() = 0; virtual void M1D() = 0; virtual void M1E() = 0; virtual void M1F() = 0;
    virtual void M20() = 0; virtual void M21() = 0; virtual void M22() = 0; virtual void M23() = 0;
    virtual void M24() = 0; virtual void M25() = 0; virtual void M26() = 0; virtual void M27() = 0;
    virtual void M28() = 0; virtual void M29() = 0; virtual void M2A() = 0; virtual void M2B() = 0;
    virtual void M2C() = 0; virtual void M2D() = 0; virtual void M2E() = 0; virtual void M2F() = 0;
    virtual void M30() = 0; virtual void M31() = 0; virtual void M32() = 0; virtual void M33() = 0;
    virtual void M34() = 0; virtual void M35() = 0; virtual void M36() = 0; virtual void M37() = 0;
    virtual void M38() = 0; virtual void M39() = 0; virtual void M3A() = 0; virtual void M3B() = 0;
    virtual void M3C() = 0; virtual void M3D() = 0; virtual void M3E() = 0; virtual void M3F() = 0;
    virtual void M40() = 0;
    virtual void PrecacheSound208(const char* pszName, s32 nZero) = 0; // +0x208
    virtual void M42() = 0; virtual void M43() = 0; virtual void M44() = 0; virtual void M45() = 0;
    virtual void M46() = 0; virtual void M47() = 0; virtual void M48() = 0; virtual void M49() = 0;
    virtual void M4A() = 0; virtual void M4B() = 0; virtual void M4C() = 0; virtual void M4D() = 0;
    virtual void M4E() = 0; virtual void M4F() = 0; virtual void M50() = 0; virtual void M51() = 0;
    virtual void M52() = 0; virtual void M53() = 0; virtual void M54() = 0; virtual void M55() = 0;
    virtual void M56() = 0; virtual void M57() = 0; virtual void M58() = 0; virtual void M59() = 0;
    virtual void M5A() = 0; virtual void M5B() = 0; virtual void M5C() = 0; virtual void M5D() = 0;
    virtual void M5E() = 0; virtual void M5F() = 0; virtual void M60() = 0; virtual void M61() = 0;
    virtual void M62() = 0; virtual void M63() = 0; virtual void M64() = 0; virtual void M65() = 0;
    virtual void M66() = 0; virtual void M67() = 0; virtual void M68() = 0; virtual void M69() = 0;
    virtual void M6A() = 0; virtual void M6B() = 0; virtual void M6C() = 0; virtual void M6D() = 0;
    virtual void M6E() = 0; virtual void M6F() = 0; virtual void M70() = 0; virtual void M71() = 0;
    virtual void M72() = 0; virtual void M73() = 0; virtual void M74() = 0; virtual void M75() = 0;
    virtual void M76() = 0; virtual void M77() = 0; virtual void M78() = 0; virtual void M79() = 0;
    virtual void M7A() = 0; virtual void M7B() = 0; virtual void M7C() = 0; virtual void M7D() = 0;
    virtual void M7E() = 0;
    virtual IPhysMatRenderCtx_P8* GetRenderCtx3F0() = 0; // +0x3F0
};

struct IPhysParseHandler_P8
{
    virtual void H00() = 0;
    virtual void SetDefaults08(void* pOut) = 0; // +0x08
};

struct IPhysFlagBitObj_P8
{
    virtual void F00() = 0; virtual void F01() = 0; virtual void F02() = 0; virtual void F03() = 0;
    virtual void F04() = 0; virtual void F05() = 0; virtual void F06() = 0; virtual void F07() = 0;
    virtual void F08() = 0; virtual void F09() = 0; virtual void F0A() = 0; virtual void F0B() = 0;
    virtual void F0C() = 0; virtual void F0D() = 0; virtual void F0E() = 0; virtual void F0F() = 0;
    virtual void F10() = 0;
    virtual void SetFlags88(u16 wFlags) = 0; // +0x88
    virtual u16 GetFlags90() = 0; // +0x90
};

struct IPhysSurfPost58_P8
{
    virtual void P00(); virtual void P01(); virtual void P02(); virtual void P03();
    virtual void P04(); virtual void P05(); virtual void P06(); virtual void P07();
    virtual void P08(); virtual void P09(); virtual void P0A();
    virtual void PostEvent58(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f); // +0x58
};

struct PhysSurfProp120_P8
{
    u8 m_Data[0x78];
};
static_assert(sizeof(PhysSurfProp120_P8) == 0x78, "PhysSurfProp120_P8");

struct PhysSurfPropsTbl_P8
{
    u8 m_Pad00[0x70];
    PhysSurfProp120_P8* m_pProps70; // +0x70
    u8 m_Pad78[0x10];
    s32 m_nCount88;                 // +0x88
    u8 m_Pad8C[0x140];
    s32 m_nDefaultIdx1CC;           // +0x1CC
};

extern "C"
{
    extern IPhysMatSys3F0_P8* g_pPhysMatSys3F0_P8;
    extern IPhysMatSys3F0_P8* g_pPhysFontSys_P8;
    extern IPhysMatSys3F0_P8* g_pPhysSoundSys_P8;
    extern void Phys_SurfaceRestoreViewport_P8(u8* pThis, s32 a, s32 b, s32 c, s32 d, u8 bFlag);
    extern void* Phys_FontGetMaterial_P8(void* pFontMgr, s32 nB, s32 nA);
    extern u8* Phys_VTFGetResource_P8(u8* pThis, s32 nType);
    extern s32 Phys_VTFCalcImageSize_P8(s32 w, s32 h, s32 d, s32 nFmt, s32 nMip, u64 nZero);
    extern void Phys_MemSet_P8(void* pDst, s32 nVal, u64 nSize);
    extern void Phys_MemCpy_P8(void* pDst, const void* pSrc, u64 nSize);
    extern void Phys_ParseSection_P8(void* pThis, void* pOut, void* pKey, void* pUnused, void* pHandler);
    extern void* g_PhysParseWrapperVt_P8[];
    extern void Phys_BaseClientEntCtor_P8(u8* pThis);
    extern void* g_PhysEntVt0_P8[]; extern void* g_PhysEntVt1_P8[]; extern void* g_PhysEntVt2_P8[];
    extern void* g_PhysEntVt3_P8[]; extern void* g_PhysEntVt4_P8[];
    extern u8 g_PhysSoundDict_P8[];
    extern u16* Phys_SoundDictFind_P8(void* pDict, u16* pOut, const char* pszName);
    extern void Phys_SoundDictInsert_P8(void* pDict, u16* pOut, const char* pszName);
    extern u32 g_nPhysSurfaceFlags_P8;
    extern u8* g_pPhysSurfaceFont_P8;
    extern void (*g_pfnPhysSurfaceDrawStr_P8)(const char* pszA, const char* pszB);
    extern u8 g_PhysSurfPostRaw_P8[];
}

// @decomp va=0x1405b8f00 symbol=C_PhysEntity_Ctor_P8 status=cleaned name=C_PhysEntity_Ctor_P8 subsys=physics
extern "C" DECOMP_NOINLINE u8* C_PhysEntity_Ctor_P8(u8* pThis)
{
    Phys_BaseClientEntCtor_P8(pThis);
    *(void* volatile*)(pThis) = g_PhysEntVt0_P8;
    *(void* volatile*)(pThis + 0x10) = g_PhysEntVt1_P8;
    *(void* volatile*)(pThis + 0x18) = g_PhysEntVt2_P8;
    *(void* volatile*)(pThis + 0x20) = g_PhysEntVt3_P8;
    *(void* volatile*)(pThis + 0x28) = g_PhysEntVt4_P8;
    *(volatile u32*)(pThis + 0xA00) = 0xFFFFFFFFu;
    return pThis;
}




// ============================================================================
// Wave 4 Batch 9: Physics Hash/List/Compact Routines
// ============================================================================

struct PhysDListNode_P9
{
    u8 m_Pad00[0x10];
    PhysDListNode_P9* m_pPrev10;
    PhysDListNode_P9* m_pNext18;
};

struct PhysDList_P9
{
    u8 m_Pad00[0x18];
    PhysDListNode_P9* m_pHead18;
    PhysDListNode_P9* m_pTail20;
    u64 m_nPad28;
    u64 m_nCount30;
    u64 m_nPad38;
    u8 m_Lock40[8];
};

struct PhysHashSlot32_P9
{
    u64 m_nKey00;
    u64 m_nPad08;
    u8* m_pVal10;
    u64 m_nPad18;
};
static_assert(sizeof(PhysHashSlot32_P9) == 0x20, "PhysHashSlot32_P9");

struct PhysHashTable_P9
{
    u8 m_Pad0000[0x1000];
    PhysHashSlot32_P9 m_aSlots1000[0x40000];
};

struct PhysWalkNode_P9
{
    PhysWalkNode_P9* m_pNext00;
    u64 m_nPad08;
    void* m_pData10;
};

struct PhysVec3_P9
{
    f32 x, y, z;
};

struct PhysClipRect32_P9
{
    u8 m_Pad00[0x10];
    s32 m_x0;
    s32 m_y0;
    s32 m_x1;
    s32 m_y1;
};
static_assert(sizeof(PhysClipRect32_P9) == 0x20, "PhysClipRect32_P9");

struct PhysSurfaceClip_P9
{
    u8 m_Pad00[0xF0];
    PhysClipRect32_P9* m_pStackF0;
    u8 m_PadF8[0x10];
    s32 m_nDepth108;
};

struct PhysCollideParams_P9
{
    u32 m_nFlags00;
    u16 m_wPad04;
    u16 m_wPad06;
    f32 m_flScale08;
    u32 m_nPad0C;
    u64 m_nUser10;
};

struct IPhysConCmd_P9
{
    virtual void V00() = 0;
    virtual bool IsCommand08() = 0;
};

struct IPhysClientLookup_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0;
    virtual const char* LookupBind1A8(s32 nCode, s32 nSlot) = 0; // +0x1A8
};

struct IPhysSurfCursor_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void* GetActivePanel38() = 0; // +0x38
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void SetCursor60(void* pWin, void* pCur) = 0; // +0x60
    virtual void V0D() = 0;
    virtual void V0E() = 0;
    virtual void V0F() = 0;
};

struct IPhysVGuiPanel38_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void OnFocus38() = 0; // +0x38
};

struct IPhysStringTable40_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual s32 AddString40(s32 bServer, const char* pszStr, s32 nLen, void* pUserData) = 0; // +0x40
};

struct IPhysEntGet288_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0;
    virtual void GetBasis288(PhysVec3_P9* pFwd, PhysVec3_P9* pRight, PhysVec3_P9* pUp) = 0; // +0x288
};

struct IPhysFwdSlot_P9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0;
    virtual void Fwd30() = 0; // +0x30
    virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void V0B() = 0; virtual void V0C() = 0;
    virtual void Fwd68() = 0; // +0x68
    virtual void V0E() = 0;
    virtual void Fwd78() = 0; // +0x78
};

extern "C"
{
    extern void* g_IVPHashVt0_P9[];
    extern void* g_IVPHashVt1_P9[];
    extern void* g_IVPHashVt2_P9[];
    extern void* g_IVPGameSysVt_P9[];
    extern void IVP_VHashDtor_P9(void* pThis);
    extern void Phys_FreeMem24_P9(void* pMem, u64 nSize);
    extern bool Phys_DListCheck_P9(PhysDList_P9* pList, PhysDListNode_P9* pNode, void* pLock);
    extern void* g_pPhysMemHdr_P9;
    extern s32 g_nPhysMemExtra_P9;
    extern PhysWalkNode_P9* g_pPhysMemList_P9;
    extern s32 Phys_CalcMemSize_P9(void* pHdr);
    extern void* Phys_AllocBlock_P9(s32 nSize);
    extern void Phys_InitBlock_P9(void* pBlk, void* pUnused, s32 nSize);
    extern void Phys_CopyBlockEntry_P9(void* pBlk, void* pData, PhysWalkNode_P9* pNode);
    extern PhysHashTable_P9 g_PhysHashTable_P9;
    extern f32 g_flPhysDefaultScale_P9;
    extern void* Phys_CreateCollideEx_P9(void* a, void* b, void* c, PhysCollideParams_P9* pParams);
    extern IPhysConCmd_P9* Phys_FindConBase_P9(void* pMap, const char* pszName);
    extern u8 g_PhysBindMgrRaw_P9[];
    extern u8 g_bPhysCursorEnabled_P9;
    extern u8 g_bPhysCursorVisible_P9;
    extern IPhysSurfCursor_P9* g_pPhysPlatformWin_P9;
    extern void* g_pPhysActiveCursor_P9;
    extern IPhysStringTable40_P9* g_pPhysModelStringTable_P9;
    extern u8 g_PhysVGuiMgrRaw_P9[];
    extern void* Phys_DispatchType3_P9(void* a, void* b, void* c);
    extern void* Phys_DispatchTypeOther_P9(void* pObj);
    extern PhysVec3_P9 g_vecPhysTmpFwd_P9;
    extern PhysVec3_P9 g_vecPhysTmpRight_P9;
    extern PhysVec3_P9 g_vecPhysTmpUp_P9;
    extern f32 Phys_GetCurSpeed_P9(void* pEnt);
    extern f32 g_flPhysSpeedThresh_P9;
    extern PhysVec3_P9 g_vecPhysOrigin_P9;
    extern u8 g_PhysClientObj30_P9[];
    extern u8 g_PhysSurfObj78_P9[];
    extern u8 g_PhysSurfObj68_P9[];
}

// @decomp va=0x1405a94e0 symbol=Phys_GetEntHandleOrInvalid_P9 status=cleaned name=Phys_GetEntHandleOrInvalid subsys=physics
extern "C" DECOMP_NOINLINE u32* Phys_GetEntHandleOrInvalid_P9(u8* pEnt, u32* pOut)
{
    *pOut = 0xFFFFFFFFu;
    if (pEnt)
        *pOut = *(u32*)(pEnt + 8);
    else
        *pOut = 0xFFFFFFFFu;
    return pOut;
}

// @decomp va=0x1405aa300 symbol=Phys_IsBelowSpeedThresh_P9 status=cleaned name=C_Player::IsInAirSlowMo subsys=physics
extern "C" DECOMP_NOINLINE bool Phys_IsBelowSpeedThresh_P9(void* pEnt)
{
    return g_flPhysSpeedThresh_P9 > Phys_GetCurSpeed_P9(pEnt);
}


// ============================================================================
// Wave 4 Batch 10: Compact Physics Helpers & Hash Lookup
// ============================================================================

struct IPhysCollideGet38_P10
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void Call38(void* pArg) = 0; // +0x38
};

// @decomp va=0x14058d400 symbol=CPhysicsCollision_Fwd10_P10 status=cleaned name=CPhysicsCollision::vfunc_10 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsCollision_Fwd10_P10(void* pThis, IPhysCollideGet38_P10* pCollide, void* pArg)
{
    (void)pThis;
    pCollide->Call38(pArg);
}

// ============================================================================
// Wave 4 Batch 11: Unrolled CRC32 Physics Hash Functions (780B)
// ============================================================================

extern "C"
{
    extern u32 g_aPhysCrc32Table_P11[256];
    extern void* Phys_HashInsertPtr_P11(void* pHash, u64 nKey, void* pVal, u32 nCrc);
    extern void* Phys_HashFindEntry_P11(void* pHash, const u8* pKey, u32 nCrc);
}



// ============================================================================
// Wave 4 Batch 12: Clean br=0 MatSystemSurface EndDraw
// ============================================================================

struct IPhysRenderCtx_P12
{
    virtual void V00() = 0;
    virtual void Release08() = 0;                             // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void BindMaterial98(void* pMat, void* pProxy) = 0; // +0x98
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void PopMatrix1C8(s32 nMode) = 0;                 // +0x1C8
    virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0; virtual void V41() = 0;
    virtual void V42() = 0; virtual void V43() = 0; virtual void V44() = 0; virtual void V45() = 0;
    virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0;
    virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0;
    virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0;
    virtual void V52() = 0; virtual void V53() = 0; virtual void V54() = 0; virtual void V55() = 0;
    virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0;
    virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0;
    virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0;
    virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0;
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0; virtual void V79() = 0;
    virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0; virtual void V7D() = 0;
    virtual void V7E() = 0; virtual void V7F() = 0; virtual void V80() = 0; virtual void V81() = 0;
    virtual void V82() = 0; virtual void V83() = 0; virtual void V84() = 0; virtual void V85() = 0;
    virtual void V86() = 0; virtual void V87() = 0; virtual void V88() = 0; virtual void V89() = 0;
    virtual void V8A() = 0; virtual void V8B() = 0; virtual void V8C() = 0; virtual void V8D() = 0;
    virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void PopRenderTarget480() = 0;                    // +0x480
};

struct IPhysMatSys_P12
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0;
    virtual IPhysRenderCtx_P12* GetRenderContext3F0() = 0;    // +0x3F0
};

extern "C"
{
    extern IPhysMatSys_P12* g_pPhysMatSystem_P12;
    extern void Phys_RestoreViewport_P12(u8* pSurf, s32 x, s32 y, s32 w, s32 h, u8 bFlag);
}



// ============================================================================
// Wave 4 Batch 13: Clean Physics, Client, VTF & MatSystemSurface Helpers
// ============================================================================

#include <stdarg.h>
#include <intrin.h>

struct PhysConVar_P13
{
    u8 m_Pad00[0x6C];
    s32 m_nIntVal6C;              // +0x6C
};

struct PhysJobEntry64_P13
{
    u64 m_q00;
    void* m_pfn08;                // +0x08
    u8 m_nSlot10;                 // +0x10
    u8 m_nZero11;                 // +0x11
    u16 m_wZero12;                // +0x12
    u32 m_nOne14;                 // +0x14
    u32 m_nZero18;                // +0x18
    u32 m_nZero1C;                // +0x1C
    u64 m_qSeq20;                 // +0x20
    u64 m_qZero28;                // +0x28
    u8 m_Pad30[0x10];
};
static_assert(sizeof(PhysJobEntry64_P13) == 0x40, "PhysJobEntry64_P13");

struct IPhysTraceSys_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void TraceRay18(void* pRay, u32 nMask, void* pFilter, void* pTrace) = 0; // +0x18
};

struct IPhysModelInfo_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0;
    virtual void* FindOrLoadModel68(const char* pszName) = 0; // +0x68
};

struct IPhysMatBindCtx_P13
{
    virtual void V00() = 0;
    virtual void Release08() = 0;                             // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void BindMaterial98(void* pMat, void* pProxy) = 0; // +0x98
};

struct IPhysMatSys3F0_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0;
    virtual IPhysMatBindCtx_P13* GetRenderContext3F0() = 0;   // +0x3F0
};

struct IPhysFlags90_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0;
    virtual void SetFlags88(u16 wFlags) = 0;                  // +0x88
    virtual u16 GetFlags90() = 0;                             // +0x90
};

struct IPhysViewport74_P13
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14();
    virtual void StepA8(f32 flDt);                            // +0xA8
    virtual void StepB0(f32 flDt);                            // +0xB0
};

struct IPhysVTF59_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0;
    virtual void Clear1D0(s32 nZero) = 0;                     // +0x1D0
};

struct IPhysFontMgr58_P13
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A();
    virtual s32 SetFontGlyph58(void* a1, void* a2, void* a3, s32 a4, s32 a5, s32 a6); // +0x58
};

struct IPhysCmd40_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void Exec40(s32 nZero, const char* pszCmd, s32 nNegOne, void* pNull) = 0; // +0x40
};

struct IPhysCollide288_P13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0;
    virtual void Query288(void* pA, void* pB, void* pC) = 0;  // +0x288
};

struct PhysRayBuf_P13
{
    u8 m_Pad00[0x50];
    u64 m_q50;
    u64 m_q58;
    u32 m_n60;
    u32 m_n64;
};

struct PhysFilter_P13
{
    void* m_pVtable00;
    u32 m_nZero08;
    u32 m_nPad0C;
    void* m_pEnt10;
    void* m_pExtra18;
    u32 m_nGroup20;
    u32 m_nPad24;
};

struct PhysCollideInit_P13
{
    u32 m_n00;
    u16 m_w04;
    u16 m_wPad06;
    f32 m_fl08;
    u32 m_nPad0C;
    u64 m_q10;
};

extern "C"
{
    extern void Phys_ClientStepA_P13();
    extern void Phys_ClientStepB_P13();
    extern void* g_pPhysClientCtx_P13;
    extern u8 g_PhysClientData_P13[];
    extern void Phys_ClientBind_P13(void* pCtx, void* pData);
    extern void Phys_ClientLog_P13(void* pCtx, const char* pszTag);
    extern PhysConVar_P13* g_pPhysAsyncCvar_P13;
    extern u8 g_nPhysJobSlot_P13;
    extern u32 Phys_AllocJobSlot_P13();
    extern void Phys_JobEntryFn_P13();
    extern PhysJobEntry64_P13 g_aPhysJobPool_P13[];
    extern void Phys_QueueJob_P13(u8 nSlot, u32 nJobId);
    extern void Phys_WakeJob_P13(u8 nSlot, s32 nCount);
    extern u32 g_nPhysLastJobHandle_P13;
    extern u8 Phys_RunSyncTick_P13(void* pCtx);
    extern u8 g_bPhysSyncResult_P13;

    extern void Phys_InitRay_P13(PhysRayBuf_P13* pRay, void* pStart, void* pEnd, void* pMins, void* pMaxs, void* pExtra);
    extern void* g_PhysFilterVt_P13[];
    extern IPhysTraceSys_P13* g_pPhysTraceSys_P13;
    extern PhysConVar_P13* g_pPhysDebugTraceCvar_P13;
    extern void Phys_DrawDebugTrace_P13(void* pTrace, void* pEnd);

    extern IPhysModelInfo_P13* g_pPhysModelInfo_P13;
    extern void* Phys_GetModelMaterial_P13(void* pModel, s32 nSkin, s32 nIdx);
    extern IPhysMatSys3F0_P13* g_pPhysMatSys3F0_P13;

    extern u64* Phys_GetFmtOpts_P13();
    extern s32 Phys_VfprintfCore_P13(u64 nOpts, void* pFile, const char* pszFmt, void* pLocale, va_list ap);

    extern IPhysViewport74_P13 g_PhysViewportObj_P13;
    extern f32 g_flPhysCollideEps_P13;
    extern void* Phys_CreateCollideCore_P13(void* pThis, void* pA, void* pB, PhysCollideInit_P13* pCfg);
    extern IPhysFontMgr58_P13 g_PhysFontMgr_P13;
    extern IPhysCmd40_P13* g_pPhysCmdSys_P13;

    extern u8 g_PhysQueryBufA_P13[64];
    extern u8 g_PhysQueryBufB_P13[64];
    extern u8 g_PhysQueryBufC_P13[64];
}



// ============================================================================
// Wave 4 Batch 15: Tight-Block Physics, VTF, SurfaceProps & QHull Routines
// ============================================================================

struct PhysSurfPropEntry120_P15
{
    u8 m_Pad00[0x10];
    u16 m_wSym10;
    u8 m_Pad12[0x66];
};
static_assert(sizeof(PhysSurfPropEntry120_P15) == 0x78, "PhysSurfPropEntry120_P15");

struct IVTFTexture54_P15
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0;
    virtual bool IsCubeMapF8() = 0;                           // +0xF8
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0;
    virtual void FilterCube168(s32 nMode) = 0;                // +0x168
    virtual void V2E() = 0;
    virtual void FixupCube178() = 0;                          // +0x178
    virtual void GenMips180() = 0;                            // +0x180
    virtual void GenNormal188() = 0;                          // +0x188
    virtual void GenReflect190() = 0;                         // +0x190
    virtual void ConvertFmt198() = 0;                         // +0x198
    virtual void Finalize1A0() = 0;                           // +0x1A0
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0;
    virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0;
    virtual void V3D() = 0;
    virtual void SyncFaces1F0() = 0;                          // +0x1F0

    u8 m_Pad08[0xFC];
    u32 m_nFlags104;                                          // +0x104
};

struct PhysRBNode12_P15
{
    s32 m_nLeft00;
    s32 m_nRight04;
    s32 m_nParent08;
};

struct PhysQHullVertex_P15
{
    void* m_pPoint00;
    u8* m_pOwnerA08;
    u8* m_pOwnerB10;
    u32 m_nFlags18;
};

struct PhysQHullNode_P15
{
    PhysQHullNode_P15* m_pNext00;
    u64 m_q08;
    void* m_pData10;
};

extern "C"
{
    __declspec(dllimport) void __stdcall Phys_DeleteCritSec_P15(void* pCs);

    extern const char* Phys_LookupSymName_P15(u8* pSymTable, u16* pSym);
    extern void* g_PhysPoolVtA_P15[];
    extern void* g_PhysPoolVtB_P15[];
    extern void Phys_PoolCleanupA_P15(u8* pSub);
    extern void Phys_PoolCleanupB_P15(u8* pSub);
    extern void (*g_pfnPhysLeakWarn_P15)(const char* pszFmt, s32 nLeaks);

    extern void Phys_FPrintf_P15(void* pFile, const char* pszFmt, ...);
    extern void Phys_PrintPoint_P15(void* pFile, const char* pszFmt, void* pPoint);

    extern PhysRBNode12_P15* Phys_RBGetNode_P15(void* pTree, s32 nIdx);

    extern void* g_pQHullHeadA_P15;
    extern s32 g_nQHullExtra_P15;
    extern PhysQHullNode_P15* g_pQHullList_P15;
    extern s32 QHull_CountList_P15(void* pList);
    extern void* QHull_AllocSet_P15(s32 nCount);
    extern void QHull_InitSet_P15(void* pSet, s32 nCount);
    extern void QHull_AppendSet_P15(void* pSet, void* pData, PhysQHullNode_P15* pNode);
}

