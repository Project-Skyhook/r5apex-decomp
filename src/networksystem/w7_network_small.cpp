// Source Network System: Comparator, ray init, client lookup, bitbuffer write, bitset scan, cone test, flag scan

#include "tier0/platform.h"
#include <emmintrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct SortItem_W7
{
    u8          m_pad00[0x08];
    s32         m_nVal08;     // +0x08
    char        m_szName0C[0x85]; // +0x0C
    u8          m_bFlag91;    // +0x91
    u8          m_bFlag92;    // +0x92
    u8          m_pad93[5];
    s32         m_nPriority98;// +0x98
    u8          m_pad9C[0x0C];
    s64         m_nKeyA8;     // +0xA8
};

struct Vec3N_W7
{
    f32 x, y, z;
};

struct SimpleTrace_W7
{
    f32 m_Start[3];    // +0x00
    f32 m_pad0C;       // +0x0C
    f32 m_End[3];      // +0x10
    f32 m_pad1C;       // +0x1C
    f32 m_Plane[3];    // +0x20
    f32 m_pad2C;       // +0x2C
    f32 m_Frac;        // +0x30
    u32 m_pad34;       // +0x34
    u16 m_Flags;       // +0x38
};

#pragma pack(push, 1)
struct NetAddr_W7
{
    u32 m_nType;     // +0x00
    u64 m_qIp04;     // +0x04 (unaligned)
    u64 m_qIp0C;     // +0x0C
    u16 m_wPort14;   // +0x14
    u8  m_pad16;
    u8  m_bFlag17;   // +0x17
};

struct NetChanAddr_W7
{
    u8  m_pad00[0x1AB0];
    u32 m_nType;     // +0x1AB0
    u64 m_qIp04;     // +0x1AB4
    u64 m_qIp0C;     // +0x1ABC
    u16 m_wPort14;   // +0x1AC4
    u8  m_pad16;
    u8  m_bFlag17;   // +0x1AC7
};
#pragma pack(pop)

struct NetClientSlot_W7
{
    u8              m_pad00[0x3A0];
    NetChanAddr_W7* m_pChan3A0;     // +0x3A0
    u8              m_pad3A8[0x08];
    s32             m_nSignon3B0;   // +0x3B0
    u8              m_pad3B4[0x1EC];
    u8              m_bFake5A0;     // +0x5A0
    u8              m_pad5A1[0x1A];
    s32             m_nState5BC;    // +0x5BC
    u8              m_pad5C0[0x56];
    u8              m_Data616[1];   // +0x616
    u8              m_pad617[0x4A4C0 - 0x617];
};

struct NetServer_W7
{
    u8               m_pad00[0x3BC];
    s32              m_nMaxClients3BC; // +0x3BC
    u8               m_pad3C0[0x40];
    NetClientSlot_W7 m_Clients[1];     // +0x400
};

struct BFWriteN_W7
{
    u32* m_pData;       // +0x00
    s32  m_nDataBytes;  // +0x08
    s32  m_nDataBits;   // +0x0C
    s32  m_iCurBit;     // +0x10
};

struct SlotFlagServer_W7
{
    u8  m_pad00[0x3BC];
    s32 m_nMaxClients3BC; // +0x3BC
    u8  m_pad3C0[0x35C];
    u8  m_bActive71C;     // +0x71C
    u8  m_pad71D[0x93];
    s32 m_nState7B0;      // +0x7B0
    u8  m_pad7B4[0x204];
    s32 m_nTeam9B8;       // +0x9B8
};

struct SlotFlagCvar_W7
{
    u8  m_pad00[0x6C];
    s32 m_nVal6C;
};

struct IHandleObj_W7
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void Stop(s32 reason) = 0; // +0x78
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0;
    virtual void Release() = 0; // +0xF0
};

struct IHandleFactory_W7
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
    virtual void v112() = 0;
    virtual IHandleObj_W7* CreateObj(void* arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) = 0; // +0x388
};

struct TileViewPanel_W7
{
    virtual bool IsValid() = 0; // placeholder
    u8  m_pad08[0x284];
    s32 m_nTileW28C;  // +0x28C
    s32 m_nTileH290;  // +0x290
    s32 m_nCols294;   // +0x294
    s32 m_nRows298;   // +0x298
    s32 m_pad29C;     // +0x29C
    s32 m_nOffset2A0; // +0x2A0
    s32 m_nCount2A4;  // +0x2A4
};

struct ITileView_W7
{
    u8 m_pad00[0x28C];
    s32 m_nTileW28C;  // +0x28C
    s32 m_nTileH290;  // +0x290
    s32 m_nCols294;   // +0x294
    s32 m_nRows298;   // +0x298
    s32 m_pad29C;     // +0x29C
    s32 m_nOffset2A0; // +0x2A0
    s32 m_nCount2A4;  // +0x2A4
    virtual bool CheckReady7B8() = 0;
};

struct PropDef193_W7
{
    u8  m_pad00[0x08];
    s32 m_nType; // +0x08
};

struct PropSlot193_W7
{
    PropDef193_W7* m_pDef;    // +0x00
    s64            m_nOffset; // +0x08
    u64            m_pad10;
    u64            m_pad18;
};

// Externals
extern "C" int V_stricmp_W7(const char* s1, const char* s2);
extern f32              g_flDefNormX_W7;
extern f32              g_flDefNormY_W7;
extern f32              g_flDefNormZ_W7;
extern s32              g_nState45C_W7;
extern s32              g_nState460_W7;
extern s32              g_nState464_W7;
extern s32              g_nState468_W7;
extern s32              g_nState46C_W7;
extern s32              g_nState470_W7;
extern s32              g_nState474_W7;
extern s32              g_nState478_W7;
extern s32              g_nState47C_W7;
extern bool             g_bDirtyCA62_W7;
extern u32              g_BitWriteMasksN_W7[32][33];
extern NetClientSlot_W7 g_Clients193_W7[];
extern PropSlot193_W7   g_PropSlots193_W7[];
extern SlotFlagCvar_W7* g_pFlagCvar_W7;
extern IHandleFactory_W7* g_pHandleFactory_W7;

extern "C" {

// @decomp va=0x140302440 symbol=Bitset_IsAnySet64 status=matched name=sub_140302440 subsys=network
bool Bitset_IsAnySet64(const u64* pWords, u32 numBits)
{
    u32 numWords = (numBits + 63) >> 6;
    u64 acc = 0;
    for (u32 i = 0; i < numWords; ++i)
        acc |= pWords[i];
    return acc != 0;
}

} // extern "C"
