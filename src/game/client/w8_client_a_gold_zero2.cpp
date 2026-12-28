#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entity projection, bounds, particle, shadow, and input ops
// ---------------------------------------------------------------------------

struct Vec3GZ2
{
    float x, y, z;
};

struct Mat4x4GZ2
{
    float m[4][4];
};

struct Mat3x4GZ2
{
    float m[3][4];
};

struct GlobalVarsGZ2
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ConVarFltGZ2
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct PartBoundsGZ2
{
    u8      pad_00[0x44];
    Vec3GZ2 m_origin; // +0x44
    u8      pad_50[0x104];
    u8      m_bValid; // +0x154
    u8      pad_155[0x03];
    Vec3GZ2 m_mins;   // +0x158
    Vec3GZ2 m_maxs;   // +0x164
};

struct Interp623GZ2
{
    u8  pad_00[0x8d8];
    u16 m_hSlots[1]; // +0x8d8
};

struct SlotPool623GZ2
{
    volatile s32 m_nCount;     // +0x00
    volatile s32 m_nGen;       // +0x04
    void*        m_pEnts[32768]; // +0x08
};

struct InputCmdBufGZ2
{
    u8    pad_00[0xf8];
    s32*  m_pCmds; // +0xf8
};

struct InputGZ2
{
    u8 m_pad[0xe30];
};

struct PartSys211OwnerGZ2
{
    u8    pad_00[0x1a0];
    float m_flLifetime; // +0x1a0
};

struct PartSys211DataGZ2
{
    u8                  pad_00[0x70];
    float               m_flMaxEnd; // +0x70
    float               m_flStart;  // +0x74
    u8                  pad_78[0x20];
    PartSys211OwnerGZ2* m_pOwner;   // +0x98
};

struct PartSys211GZ2
{
    u8               pad_00[0xab8];
    PartSys211DataGZ2* m_pData; // +0xab8
};

struct PartTime211GZ2
{
    u8    pad_00[0x250];
    float m_flCurTime; // +0x250
};

struct ShadowMgrGZ2
{
    u8  pad_00[0x1d0];
    u8* m_pEntries; // +0x1d0
};

struct ShadowEntryGZ2
{
    u8  pad_00[0x0c];
    u32 m_nFlags;    // +0x0c
    u8  pad_10[0x130];
};

struct DissolvePhysGZ2;
struct DissolvePhysVtblGZ2
{
    u8   pad_00[0x148];
    void (*GetVel)(DissolvePhysGZ2* pThis, Vec3GZ2* pLin, Vec3GZ2* pAng); // +0x148
};
struct DissolvePhysGZ2
{
    DissolvePhysVtblGZ2* vtbl;
};

struct ScaleBlock61BGZ2
{
    u8    pad_00[0x04];
    float m_flOut[3];  // +0x04
    u8    pad_10[0x38];
    s32   m_nBase[3];  // +0x48
    float m_flOff[3];  // +0x54
};

struct Ent61BBaseGZ2;
struct Ent61BBaseVtblGZ2
{
    u8   pad_00[0x4b0];
    bool (*IsActive)(Ent61BBaseGZ2* pThis); // +0x4b0
};
struct Ent61BBaseGZ2
{
    Ent61BBaseVtblGZ2* vtbl;
};

struct Ent61BGZ2
{
    u8               pad_00[0xc8];
    ScaleBlock61BGZ2* m_pB;    // +0xc8
    ScaleBlock61BGZ2* m_pA;    // +0xd0
    u8               pad_d8[0x2c8];
    s32              m_nScale; // +0x3a0
};

struct BreakSrc638GZ2;
struct BreakSrc638VtblGZ2
{
    u8   pad_00[0x4b8];
    bool (*Fn4B8)(BreakSrc638GZ2* pThis); // +0x4b8
};
struct BreakSrc638GZ2
{
    BreakSrc638VtblGZ2* vtbl;
};

struct BreakDst638GZ2
{
    u8    pad_00[0xa50];
    float m_flNextTime; // +0xa50
};

struct HashReg617GZ2;
struct HashReg617VtblGZ2
{
    s32 (*Register)(HashReg617GZ2* pThis, void* pEnt); // +0x00
};
struct HashReg617GZ2
{
    HashReg617VtblGZ2* vtbl;
};

struct Ent617GZ2
{
    u8  pad_00[0x7ac];
    s32 m_nRegId; // +0x7ac
};

struct IModelInfo619GZ2;
struct IModelInfo619VtblGZ2
{
    u8  pad_00[0x60];
    s32 (*GetModelType)(IModelInfo619GZ2* pThis, void* pModel); // +0x60
};
struct IModelInfo619GZ2
{
    IModelInfo619VtblGZ2* vtbl;
};

struct Ent619GZ2
{
    u8    pad_00[0x48];
    void* m_pModel; // +0x48
    u8    pad_50[0x39c];
    u8    m_nFlags; // +0x3ec
};

struct Rend5EEGZ2;
struct Rend5EEVtblGZ2
{
    u8   pad_00[0xe0];
    bool (*GetMat)(Rend5EEGZ2* pThis, s32 idx, Mat3x4GZ2* pOut); // +0xe0
};
struct Rend5EEGZ2
{
    Rend5EEVtblGZ2* vtbl;
};

struct Ent5EEGZ2;
struct Ent5EEVtblGZ2
{
    u8       pad_00[0x40];
    Vec3GZ2* (*GetOrigin)(Ent5EEGZ2* pThis); // +0x40
};
struct Ent5EEGZ2
{
    Ent5EEVtblGZ2* vtbl;
    u8             pad_08[0x08];
    Rend5EEGZ2     m_Rend; // +0x10
};

struct Ent772SubGZ2
{
    u8    pad_00[0x2220];
    void* m_p2220; // +0x2220
};

struct Ent772GZ2;
struct Ent772VtblGZ2
{
    u8            pad_00[0x550];
    Ent772SubGZ2* (*GetSub)(Ent772GZ2* pThis); // +0x550
};
struct Ent772GZ2
{
    Ent772VtblGZ2* vtbl;
};

struct ISurf772GZ2;
struct ISurf772VtblGZ2
{
    u8   pad_00[0x338];
    void (*PlaySound)(ISurf772GZ2* pThis, const char* pszName); // +0x338
};
struct ISurf772GZ2
{
    ISurf772VtblGZ2* vtbl;
};

struct IGamemode772GZ2;
struct IGamemode772VtblGZ2
{
    u8   pad_00[0x5e8];
    void (*Fn5E8)(IGamemode772GZ2* pThis, void* pArg); // +0x5e8
};
struct IGamemode772GZ2
{
    IGamemode772VtblGZ2* vtbl;
};

struct IPanelOwner5CDGZ2;
struct IPanelOwner5CDVtblGZ2
{
    void* (*GetPanel)(IPanelOwner5CDGZ2* pThis); // +0x00
};
struct IPanelOwner5CDGZ2
{
    IPanelOwner5CDVtblGZ2* vtbl;
};

struct Panel5CDGZ2;
struct Panel5CDVtblGZ2
{
    u8   pad_00[0x130];
    void (*SetVisible)(Panel5CDGZ2* pThis, bool bVis); // +0x130
    u8   pad_138[0x48];
    void (*SetEnabled)(Panel5CDGZ2* pThis, bool bEn);  // +0x180
};
struct Panel5CDGZ2
{
    Panel5CDVtblGZ2* vtbl;
};

struct ClientMode5CDGZ2
{
    u8           pad_00[0x10];
    Panel5CDGZ2* m_pPanel; // +0x10
};

struct LinkPageList6E6GZ2
{
    u8  pad_00[0xa94];
    s32 m_nSlots[64]; // +0xa94
    s32 m_nCount;     // +0xb94
};

struct LinkPage6E6GZ2;
struct LinkPage6E6VtblGZ2
{
    u8   pad_00[0x20];
    void (*Fn20)(LinkPage6E6GZ2* pThis, s32 zero); // +0x20
};
struct LinkPage6E6GZ2
{
    LinkPage6E6VtblGZ2* vtbl;
    u8                  pad_08[0x9e0];
    s32                 m_nIdx; // +0x9e8
};

struct LinkPageBase6E6GZ2
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
};

extern "C"
{
    extern float               g_flMinEps_6C3;
    extern Vec3GZ2             g_vecZero_735;
    extern SlotPool623GZ2      g_SlotPools_623[];
    extern u8                  g_EntState_5C8[];
    extern volatile s32        g_nDirtyCount_5C8;
    extern PartTime211GZ2*     g_pPartTime_643;
    extern ConVarFltGZ2*       g_pGravity_632;
    extern GlobalVarsGZ2*      g_pGlobals_GZ2;
    extern HashReg617GZ2       g_HashReg_617;
    extern IModelInfo619GZ2*   g_pModelInfo_619;
    extern ISurf772GZ2*        g_pSurf_772;
    extern IGamemode772GZ2*    g_pGame_772;
    extern const char          g_szSound_772[];
    extern IPanelOwner5CDGZ2*  g_pPanelOwner_5CD;
    extern LinkPageList6E6GZ2* g_pLinkList_6E6;
}

extern "C" {

#pragma float_control(pop)

// @decomp va=0x140623950 symbol=RemoveFromSlotPool_623950 status=cleaned name=sub_140623950 subsys=client_entities
void RemoveFromSlotPool_623950(Interp623GZ2* pThis, s32 poolIdx)
{
    u16 h = pThis->m_hSlots[poolIdx];
    if (h == 0xffff)
        return;
    g_SlotPools_623[poolIdx].m_pEnts[h] = nullptr;
    _InterlockedIncrement(reinterpret_cast<volatile long*>(&g_SlotPools_623[poolIdx].m_nGen));
    pThis->m_hSlots[poolIdx] = 0xffff;
}

// @decomp va=0x1405cffd0 symbol=CClientShadowMgr_vfunc14_W8 status=cleaned name=CClientShadowMgr::vfunc_14 subsys=client_entities
void CClientShadowMgr_vfunc14_W8(ShadowMgrGZ2* pThis, u16 h, s32 mode)
{
    ShadowEntryGZ2* pE = reinterpret_cast<ShadowEntryGZ2*>(pThis->m_pEntries + static_cast<u64>(h) * 0x140);
    if (mode != 0)
    {
        pE->m_nFlags |= 0x10u;
        u32 f = pE->m_nFlags;
        if (mode == 2)
            pE->m_nFlags = f | 0x30u;
        else
            pE->m_nFlags = f & ~0x20u;
    }
    else
    {
        pE->m_nFlags &= ~0x20u;
        pE->m_nFlags &= ~0x10u;
    }
}

// @decomp va=0x14061b790 symbol=UpdateScalePair_61B790 status=cleaned name=shared_vfunc_61b790 subsys=client_entities
void UpdateScalePair_61B790(Ent61BGZ2* pThis)
{
    Ent61BBaseGZ2* pBase = reinterpret_cast<Ent61BBaseGZ2*>(reinterpret_cast<u8*>(pThis) - 0x18);
    if (!pBase->vtbl->IsActive(pBase))
        return;
    ScaleBlock61BGZ2* pA = pThis->m_pA;
    s32 s = pThis->m_nScale;
    pA->m_flOut[0] = static_cast<float>(pA->m_nBase[0] * s - 0x10000) + pA->m_flOff[0];
    pA->m_flOut[1] = static_cast<float>(pA->m_nBase[1] * s - 0x10000) + pA->m_flOff[1];
    pA->m_flOut[2] = static_cast<float>(pA->m_nBase[2] * s - 0x10000) + pA->m_flOff[2];
    ScaleBlock61BGZ2* pB = pThis->m_pB;
    pB->m_flOut[0] = static_cast<float>(pB->m_nBase[0] * s - 0x10000) + pB->m_flOff[0];
    pB->m_flOut[1] = static_cast<float>(pB->m_nBase[1] * s - 0x10000) + pB->m_flOff[1];
    pB->m_flOut[2] = static_cast<float>(pB->m_nBase[2] * s - 0x10000) + pB->m_flOff[2];
}

// @decomp va=0x140638400 symbol=CBreakableSurface_vfunc142_W8 status=cleaned name=C_BreakableSurface::vfunc_142 subsys=client_entities
void CBreakableSurface_vfunc142_W8(BreakDst638GZ2* pThis, BreakSrc638GZ2* pSrc)
{
    if (!pSrc->vtbl->Fn4B8(pSrc))
        pThis->m_flNextTime = g_pGlobals_GZ2->curtime + 1000.0f;
}

// @decomp va=0x140619e90 symbol=CheckModelType_619E90 status=cleaned name=shared_vfunc_619e90 subsys=client_entities
bool CheckModelType_619E90(const Ent619GZ2* pThis)
{
    if ((pThis->m_nFlags & 0x30) != 0)
        return false;
    s32 t = g_pModelInfo_619->vtbl->GetModelType(g_pModelInfo_619, pThis->m_pModel);
    return (t == 1 || t == 3);
}

// @decomp va=0x140772770 symbol=PlaySubSound_772770 status=cleaned name=sub_140772770 subsys=client_entities
void PlaySubSound_772770(Ent772GZ2* pEnt)
{
    Ent772SubGZ2* pSub = (!pEnt) ? nullptr : pEnt->vtbl->GetSub(pEnt);
    g_pSurf_772->vtbl->PlaySound(g_pSurf_772, g_szSound_772);
    g_pGame_772->vtbl->Fn5E8(g_pGame_772, pSub->m_p2220);
}

// @decomp va=0x1405cdb00 symbol=ClientModeFullscreen_vfunc7_W8 status=cleaned name=ClientModeFullscreen::vfunc_7 subsys=client_entities
void ClientModeFullscreen_vfunc7_W8(ClientMode5CDGZ2* pThis)
{
    if (g_pPanelOwner_5CD->vtbl->GetPanel(g_pPanelOwner_5CD))
        pThis->m_pPanel->vtbl->SetEnabled(pThis->m_pPanel, false);
    pThis->m_pPanel->vtbl->SetVisible(pThis->m_pPanel, false);
}

} // extern "C"
