// Source Engine Core: Bitbuffer, ray init, string compare, char conversion, client queries, bounds math

#include "tier0/platform.h"
#include <cstring>
#include <xmmintrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct ConsoleNode_W7
{
    const char*     m_pszName; // +0x00
    ConsoleNode_W7* m_pNext;   // +0x08
};

struct ConsoleOwner_W7
{
    u8              m_pad00[0x30];
    ConsoleNode_W7* m_pHead; // +0x30
};

struct ICmdLine_W7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual const char* ParmValue(const char* name, const char* def = nullptr) = 0; // +0x20
};

struct CUtlCharConv_W7
{
    u8          m_pad00[0x20];
    s64         m_nCount;          // +0x20
    u8          m_pad28[0x08];
    s8          m_cChars[0x100];   // +0x30
    const char* m_pStrings[256];   // +0x130 (Wait: offset +0x138 = idx*16 + 0x138, stride 16!)
};

struct CharConvItem_W7
{
    const char* m_pLen00; // +0x00
    const char* m_pStr08; // +0x08
};

struct CUtlCharConversion_W7
{
    u8              m_pad00[0x20];
    s64             m_nCount;        // +0x20
    u8              m_pad28[0x08];
    s8              m_cMap[0x100];   // +0x30
    CharConvItem_W7 m_Items[128];    // +0x130 (m_pStr08 at +0x138)
};

struct IRenderCtx_W7
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void SetMode(s32 mode) = 0; // +0x1C8
};

struct IMatSys_W7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0;
    virtual IRenderCtx_W7* GetRenderContext() = 0; // +0x3F0
};

struct ColorVec_W7
{
    f32 x, y, z;
    u8  m_bSkip; // +0x0C
};

struct BigPoolAlloc_W7
{
    u8    m_pad00[0x18004];
    u8    m_bFlag;    // +0x18004
    u8    m_pad05[3];
    void* m_pBufA;    // +0x18008
    void* m_pBufB;    // +0x18010
    u32   m_nCount;   // +0x18018
};

struct AllocTable_W7
{
    void* (*Alloc)(AllocTable_W7*, u64, u32);
};

struct ClientEntSlot_W7
{
    u8  m_pad00[0x18D2C];
    s32 m_nTick;      // +0x18D2C
    f32 m_vecPos[3];  // +0x18D30
    s32 m_nVal3C;     // +0x18D3C
    s32 m_nVal40;     // +0x18D40
    s32 m_nVal44;     // +0x18D44
    u8  m_pad48[0x34A28 - 0x18D48];
};

struct EngineSlotMgr_W7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0;
    virtual s32 GetCurrentSlot() = 0; // +0x28
    ClientEntSlot_W7 m_Slots[1];
};

struct Ray_W7
{
    f32  m_Start[3];        // +0x00
    s32  m_pad0C;           // +0x0C
    f32  m_Delta[3];        // +0x10
    s32  m_pad1C;           // +0x1C
    f32  m_StartOffset[3];  // +0x20
    s32  m_pad2C;           // +0x2C
    f32  m_Extents[3];      // +0x30
    s32  m_pad3C;           // +0x3C
    f32  m_WorldAxis[3];    // +0x40
    s32  m_pad4C;           // +0x4C (wait: +0x48 is 1.0f, +0x4C is 0)
    u64  m_pad50;           // +0x50
    s32  m_pad58;           // +0x58
    bool m_IsRay;           // +0x5C
    bool m_IsSwept;         // +0x5D
    u8   m_pad5E[2];
    u64  m_pad60;           // +0x60
};

struct Vec2_W7
{
    f32 x, y;
};

struct BFWrite_W7
{
    u32* m_pData;       // +0x00
    s32  m_nDataBytes;  // +0x08
    s32  m_nDataBits;   // +0x0C
    s32  m_iCurBit;     // +0x10
    bool m_bOverflow;   // +0x14
};

struct FilterHdr_W7
{
    u8  m_pad00[0xA0];
    u32 m_nCount; // +0xA0
};

struct FilterSrc_W7
{
    u8           m_pad00[0x08];
    FilterHdr_W7* m_pHdr; // +0x08
    u8           m_pad10[0x38];
    u32          m_nMasks[1]; // +0x48
};

struct FilterDst_W7
{
    u8  m_Indices[0x100]; // +0x00
    u32 m_nCount;         // +0x100
    u32 m_nBits[8];       // +0x104
};

struct Table352_W7
{
    u8    m_pad00[0x28];
    s64   m_nIdx; // +0x28
};

struct Slot352_W7
{
    Table352_W7* m_pTable; // +0x00
    u64          m_nOff08; // +0x08
    u64          m_pad10;
    u64          m_pad18;
};

struct Ent352Bucket_W7
{
    u8     m_pad00[0x20738];
    void** m_ppArray; // +0x20738
    u64    m_nCount;  // +0x20740
    u8     m_pad08[0x28 - 0x20748 + 0x20738];
};

// Externals
extern bool            g_bCmdInit_W7;
extern bool            g_bNoOrigin_W7;
extern bool            g_bCmdLineReady_W7;
extern ICmdLine_W7*    g_pCmdLine_W7;
extern s32             g_nFlag16A8_W7;
extern bool            g_bFlag1690_W7;
extern void*           g_pObj16B0_W7;
extern bool            g_bFlag1695_W7;
extern s32             g_nState9DDC_W7;
extern bool            g_bFlag30D8_W7;
extern bool            g_bFlag31D8_W7;
extern s32             g_nValA128_W7;
extern IMatSys_W7*     g_pMatSys_W7;
extern __m128          g_IdentityMat_W7[4];
extern f32             g_vecLastColor_W7[3];
extern BigPoolAlloc_W7* g_pBigPool_W7;
extern AllocTable_W7   g_AllocTable_W7;
extern EngineSlotMgr_W7* g_pEngineSlotMgr_W7;
extern u32             g_BitWriteMasks_W7[32][33];
extern Slot352_W7      g_Slots352_W7[];
extern u8              g_Buckets352_W7[];

// ============================================================================
// Matched Functions
// ============================================================================

static inline int LocalStrICmp_W7(const char* s1, const char* s2)
{
    for (;;)
    {
        unsigned char c1 = (unsigned char)*s1;
        unsigned char c2 = (unsigned char)*s2;
        if (c1 != c2)
        {
            if (c2 == 0)
                return (int)c1 - (int)c2;
            int l1 = (c1 >= 'A' && c1 <= 'Z') ? (c1 + 32) : c1;
            int l2 = (c2 >= 'A' && c2 <= 'Z') ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

extern "C" {

// @decomp va=0x140294870 symbol=BigPool_GetOrAlloc status=matched name=sub_140294870 subsys=engine_core
void BigPool_GetOrAlloc(u32 idx, u8* pOwner)
{
    BigPoolAlloc_W7* pPool = g_pBigPool_W7;
    if (!pPool)
    {
        pPool = (BigPoolAlloc_W7*)g_AllocTable_W7.Alloc(&g_AllocTable_W7, 0x18020, 8);
        pPool->m_bFlag = 0;
        pPool->m_nCount = 0x2800;
        pPool->m_pBufA = g_AllocTable_W7.Alloc(&g_AllocTable_W7, 0x208000, 16);
        pPool->m_pBufB = g_AllocTable_W7.Alloc(&g_AllocTable_W7, 0xA000, 4);
        g_pBigPool_W7 = pPool;
    }
    *(BigPoolAlloc_W7**)(pOwner + (u64)idx * 24 + 0x10060) = pPool;
}

} // extern "C"
