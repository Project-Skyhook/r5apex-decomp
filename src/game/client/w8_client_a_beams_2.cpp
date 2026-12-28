#include "tier0/platform.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine CViewRenderBeams methods (batch 2)
// ---------------------------------------------------------------------------

struct IMemAlloc_B2W8;
struct IMemAllocVtbl_B2W8
{
    u8   pad_00[0x28];
    void (*Free)(IMemAlloc_B2W8* pThis, void* pMem); // +0x28
};
struct IMemAlloc_B2W8
{
    IMemAllocVtbl_B2W8* vtbl;
};

extern "C" IMemAlloc_B2W8* CreateGlobalMemAlloc();
static IMemAlloc_B2W8* g_pMemAlloc;

struct Vec3B2W8
{
    float x, y, z;
};

struct BeamGlobalsB2W8
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct BeamTrailPoolB2W8
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10
    s32   m_nSize;            // +0x18
};

struct BeamBaseVtblB2W8
{
    u8   pad_00[0x08];
    void (*Destroy)(void* pThis, s32 bFree); // +0x08
};

struct BeamObjB2W8
{
    BeamBaseVtblB2W8* vtbl;       // +0x00
    u8    pad_08[0x10];
    u16   m_hRender;              // +0x18
    u16   pad_1a;
    u32   pad_1c;
    u64   m_u20;                  // +0x20
    u64   m_u28;                  // +0x28
    u64   m_u30;                  // +0x30
    u64   m_u38;                  // +0x38
    u8    pad_40[0x08];
    BeamObjB2W8* m_pNextFree;     // +0x48
    u64   m_u50;                  // +0x50
    s32   m_nFlags;               // +0x54
    u32   pad_58;
    Vec3B2W8 m_vecStart;          // +0x5c
    Vec3B2W8 m_vecEnd;            // +0x68
    u8    pad_74[0x54];
    Vec3B2W8 m_vecDelta;          // +0xc8
    u8    pad_d4[0x10];
    float m_flDie;                // +0xe4
    float m_flLife;               // +0xe8
    float m_flWidth;              // +0xec
    float m_flEndWidth;           // +0xf0
    float m_flFadeLength;         // +0xf4
    float m_flAmplitude;          // +0xf8
    float m_flStartFrame;         // +0xfc
    float m_flRed;                // +0x100
    float m_flGreen;              // +0x104
    float m_flBlue;               // +0x108
    float m_flBrightness;         // +0x10c
    float m_flSpeed;              // +0x110
    float m_flFrameRate;          // +0x114
    float m_flFrame;              // +0x118
    s32   m_nSegments;            // +0x11c
    s32   m_nAttachCount;         // +0x120
    u8    pad_124[0x24];
    const void* m_pModel;         // +0x148 (Wait: +0x148 is s32 m_nModelIndex? Check!)
    u8    pad_14c[0x24];
    s32   m_nModelIndex;          // +0x170
    s32   m_nHaloIndex;           // +0x174
    float m_flHaloScale;          // +0x178
    s32   m_nFrameCount;          // +0x17c
    u8    pad_180[0x1f8];
    u64   m_u388;                 // +0x388
    u8    pad_390[0x08];
    u8    m_b398;                 // +0x398
    u8    pad_399[0x03];
    float m_fl39C;                // +0x39c
};

struct BeamObjSetupB2W8
{
    u8       pad_00[0x50];
    s32      m_nType;         // +0x50
    s32      m_nFlags;        // +0x54
    u32      pad_58;
    Vec3B2W8 m_vecStart;      // +0x5c
    Vec3B2W8 m_vecEnd;        // +0x68
    u8       pad_74[0x5c];
    Vec3B2W8 m_vecDelta;      // +0xd0
    float    m_flStartTime;   // +0xdc -> wait check exact off!
    float    m_flPadE0;       // +0xe0
    float    m_flDie;         // +0xe4
    float    m_flLife;        // +0xe8
    float    m_flWidth;       // +0xec
    float    m_flEndWidth;    // +0xf0
    float    m_flFadeLength;  // +0xf4
    float    m_flAmplitude;   // +0xf8
    float    m_flSpeed;       // +0xfc
    float    m_flRed;         // +0x100
    float    m_flGreen;       // +0x104
    float    m_flBlue;        // +0x108
    float    m_flBrightness;  // +0x10c
    float    m_flSpeed2;      // +0x110
    float    m_flFrameRate;   // +0x114
    float    m_flFrame;       // +0x118
    s32      m_nSegments;     // +0x11c
    s32      m_nAttachCount;  // +0x120
    u8       pad_124[0x24];
    s32      m_nModelIndex;   // +0x148
    u8       pad_14c[0x24];
    s32      m_nModelIdx170;  // +0x170
    s32      m_nHaloIdx174;   // +0x174
    float    m_flHaloScale;   // +0x178
    s32      m_nFrameCount;   // +0x17c
};

#pragma pack(push, 4)
struct BeamInfoB2W8
{
    s32         m_nType;         // +0x00
    u32         pad_04;
    void*       m_pStartEnt;     // +0x08
    s32         m_nStartAttach;  // +0x10
    void*       m_pEndEnt;       // +0x14
    s32         m_nEndAttach;    // +0x1c -> WAIT check 0x20!
};

struct BeamInfoFullB2W8
{
    s32         m_nType;         // +0x00
    u32         pad_04;
    void*       m_pStartEnt;     // +0x08
    s32         m_nStartAttach;  // +0x10
    u32         pad_14;
    void*       m_pEndEnt;       // +0x18
    s32         m_nEndAttach;    // +0x20
    Vec3B2W8    m_vecStart;      // +0x24
    Vec3B2W8    m_vecEnd;        // +0x30
    s32         m_nModelIndex;   // +0x3c
    const void* m_pModel;        // +0x40
    s32         m_nHaloIndex;    // +0x48
    u32         pad_4c;
    const void* m_pHalo;         // +0x50
    float       m_flHaloScale;   // +0x58
    float       m_flLife;        // +0x5c
    float       m_flWidth;       // +0x60
    float       m_flEndWidth;    // +0x64
    float       m_flFadeLength;  // +0x68
    float       m_flAmplitude;   // +0x6c
    float       m_flBrightness;  // +0x70
    float       m_flSpeed;       // +0x74
    s32         m_nStartFrame;   // +0x78
    float       m_flFrameRate;   // +0x7c
    float       m_flRed;         // +0x80
    float       m_flGreen;       // +0x84
    float       m_flBlue;        // +0x88
    u8          m_bRenderable;   // +0x8c
    u8          pad_8d[0x03];
    s32         m_nSegments;     // +0x90
    s32         m_nFlags;        // +0x94
    Vec3B2W8    m_vecCenter;     // +0x98
    float       m_flStartRadius; // +0xa4
    float       m_flEndRadius;   // +0xa8
};
#pragma pack(pop)

struct EntSlotB2W8
{
    u8    pad_00[0x08];
    void* m_pEnt; // +0x08
    u8    pad_10[0x10];
};

struct EntObjVtblB2W8
{
    u8    pad_00[0x30];
    void* (*GetClientEntity)(void* pThis); // +0x30
};

struct EntObjB2W8
{
    EntObjVtblB2W8* vtbl;
};

struct ModelInfoVtblB2W8
{
    u8  pad_00[0x58];
    s32 (*GetModelFrameCount)(void* pThis, const void* pModel); // +0x58
};

struct ModelInfoB2W8
{
    ModelInfoVtblB2W8* vtbl;
};

struct CViewRenderBeamsB2W8;
struct CViewRenderBeamsVtblB2W8
{
    u8 pad_00[0x40];
    void* (*CreateBeamEntPoint)(void* pThis, BeamInfoFullB2W8* pInfo); // +0x40
    u8 pad_48[0x28];
    void* (*CreateBeamEnts)(void* pThis, BeamInfoFullB2W8* pInfo);     // +0x70
    u8 pad_78[0x28];
    void* (*CreateBeamRing)(void* pThis, BeamInfoFullB2W8* pInfo);     // +0xa0
};

struct CViewRenderBeamsB2W8
{
    CViewRenderBeamsVtblB2W8* vtbl;
    u8              pad_08[0x08];
    BeamObjB2W8*    m_pFreeBeams;    // +0x10
    s32             m_nFreeCount;    // +0x18
    u32             pad_1c;
    BeamTrailPoolB2W8 m_TrailPool;   // +0x20
};

extern "C"
{
    extern BeamGlobalsB2W8* g_pGlobals_B2W8;
    extern ModelInfoB2W8*   g_pModelInfo_B2W8;
    extern EntSlotB2W8      g_EntSlots_B2W8[];
    extern Vec3B2W8         g_vecOrigin_B2W8;

    void Beam_Cleanup_76BA10(void* pSub);
    void Beam_RemoveHandle_5C8910(void* pThis, u16 h);
    void Beam_ReleaseHandle_5C8870(void* pThis, u16 h);
    BeamObjSetupB2W8* Beam_Alloc_76A5E0(CViewRenderBeamsB2W8* pThis);
    void Beam_SetAttachment_76BAC0(CViewRenderBeamsB2W8* pThis, BeamObjSetupB2W8* pBeam, void* pEnt, s32 nAttach, void* pNull);
}

extern "C" {

// @decomp va=0x14076a070 symbol=CViewRenderBeams_vfunc1_W8 status=cleaned name=CViewRenderBeams::vfunc_1 subsys=client_entities
void CViewRenderBeams_vfunc1_W8(CViewRenderBeamsB2W8* pThis)
{
    void* pMem = pThis->m_TrailPool.m_pMemory;
    if (pMem)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->vtbl->Free(g_pMemAlloc, pMem);
        pThis->m_TrailPool.m_nAllocationCount = 0;
        pThis->m_TrailPool.m_pMemory = nullptr;
        pThis->m_TrailPool.m_nGrowSize = 0;
        pThis->m_TrailPool.m_nSize = 0;
    }
}

} // extern "C"
