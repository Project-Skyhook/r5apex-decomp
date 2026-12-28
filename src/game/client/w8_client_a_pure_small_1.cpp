#include "tier0/platform.h"
#include <stdarg.h>

// ---------------------------------------------------------------------------
// Source Engine client entity, proxy, prediction, and message helper methods
// ---------------------------------------------------------------------------

struct Vec3PS1
{
    float x, y, z;
};

struct GlobalVarsPS1
{
    u8    pad_00[0x10];
    s32   framecount;        // +0x10
    u8    pad_14[0x0c];
    float interpolation_amt; // +0x20
    u8    pad_24[0x0c];
    float interval_per_tick; // +0x30
    u8    pad_34[0x0c];
    s32   tickcount;         // +0x40
    float fl44;              // +0x44
};

struct GlobalStatePS1
{
    u8  pad_00[0x40];
    u32 m_arr40[1]; // +0x40
};

struct ICascadeMgrPS1;
struct ICascadeMgrVtblPS1
{
    u8   pad_00[0x1e8];
    void (*Fn1E8)(ICascadeMgrPS1* pThis, u8 flag); // +0x1e8
};
struct ICascadeMgrPS1
{
    ICascadeMgrVtblPS1* vtbl;
};

struct LightEntPS1;
struct LightEntVtblPS1
{
    u8   pad_00[0x328];
    void (*Fn328)(LightEntPS1* pThis); // +0x328
};
struct LightEntPS1
{
    LightEntVtblPS1* vtbl;
    u8               pad_08[0x34];
    u16              m_w3C;   // +0x3c
    u8               pad_3e[0x3ae];
    s32              m_n3EC;  // +0x3ec
    u8               pad_3f0[0xe8];
    s32              m_n4D8;  // +0x4d8
    u8               pad_4dc[0x2d0];
    s32              m_n7AC;  // +0x7ac
    u8               pad_7b0[0x27d];
    u8               m_bA2D;  // +0xa2d
};

struct Obj618PS1
{
    u8    pad_00[0x2b8];
    float m_a2B8[2]; // +0x2b8
    float m_a2C0[2]; // +0x2c0
    float m_a2C8[2]; // +0x2c8
    float m_a2D0[2]; // +0x2d0
    float m_a2D8[2]; // +0x2d8
    float m_a2E0[2]; // +0x2e0
    s32   m_n2E8;    // +0x2e8
    u8    pad_2ec[0x08];
    s32   m_n2F4;    // +0x2f4
    u8    pad_2f8[0x08];
    float m_a300[2]; // +0x300
    u8    pad_308[0x18];
    s32   m_n320;    // +0x320
    u8    pad_324[0x5c];
    u8    m_b380;    // +0x380
};

struct Obj67CPS1
{
    u8    pad_00[0x2f94];
    float m_a2F94[3]; // +0x2f94
    float m_a2FA0[3]; // +0x2fa0
};

struct Sub61CPS1;
struct Sub61CVtblPS1
{
    u8         pad_00[0x48];
    const u16* (*GetId)(Sub61CPS1* pThis); // +0x48
};
struct Sub61CPS1
{
    Sub61CVtblPS1* vtbl;
};

struct Ent61CPS1
{
    u8         pad_00[0x98];
    u8*        m_p98;     // +0x98
    u8         pad_a0[0x6c0];
    Sub61CPS1  m_Sub760;  // +0x760
};

struct ITest61CVtblPS1
{
    u8   pad_00[0x308];
    bool (*IsEnabled)(void* pThis); // +0x308
};
struct ITest61CPS1
{
    ITest61CVtblPS1* vtbl;
};

struct Color8PS1
{
    u8 pad_00[0x40];
    u8 r, g, b;
};

struct Ent619PS1;
struct Ent619VtblPS1
{
    u8       pad_00[0x40];
    Vec3PS1* (*GetMins)(Ent619PS1* pThis);                                    // +0x40
    Vec3PS1* (*GetMaxs)(Ent619PS1* pThis);                                    // +0x48
    u8       pad_50[0x120];
    void     (*Fn170)(Ent619PS1* pThis, Vec3PS1* pMins, Vec3PS1* pMaxs);      // +0x170
};
struct Ent619PS1
{
    Ent619VtblPS1* vtbl;
};

struct MsgCharsPS1;
struct MsgCharsVtblPS1
{
    u8   pad_00[0x18];
    void (*Fn18)(MsgCharsPS1* pThis, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, s32 f, const char* fmt, va_list va); // +0x18
    u8   pad_20[0x08];
    void (*Fn28)(MsgCharsPS1* pThis, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, const char* fmt, va_list va); // +0x28
};
struct MsgCharsPS1
{
    MsgCharsVtblPS1* vtbl;
};

struct IRandPS1;
struct IRandVtblPS1
{
    u8    pad_00[0x10];
    float (*RandomFloat)(IRandPS1* pThis, float flMin, float flMax); // +0x10
};
struct IRandPS1
{
    IRandVtblPS1* vtbl;
};

struct RopePS1
{
    u8       pad_00[0xb78];
    Vec3PS1* m_pNodes; // +0xb78
    s32      m_nNodes; // +0xb80
};

struct Node616PS1
{
    u8  pad_00[0x9dc];
    s32 m_nIdx; // +0x9dc
};

struct ConVarIntPS1
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct ConVarFltPS1
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct EntHandleEntryPS1
{
    u8* m_pEnt;
    s32 m_Serial;
    u8  pad_0c[0x14];
};

struct BaseHandlePS1
{
    union
    {
        u32 m_Index;
        struct
        {
            u16 m_nEntry;
            u16 m_nSerial;
        };
    };
};

struct Pair71BPS1
{
    s32 m_nKey; // +0x00
    s32 m_nVal; // +0x04
};

struct AudioEnt6E5PS1
{
    u8    pad_00[0xa19];
    u8    m_bA19;  // +0xa19
    u8    pad_a1a[0x0e];
    float m_flA28; // +0xa28
};

struct IAudio1PS1;
struct IAudio1VtblPS1
{
    u8   pad_00[0x80];
    void (*Fn80)(IAudio1PS1* pThis, u8 flag); // +0x80
};
struct IAudio1PS1
{
    IAudio1VtblPS1* vtbl;
};

struct IAudio2PS1;
struct IAudio2VtblPS1
{
    u8   pad_00[0x78];
    void (*Fn78)(IAudio2PS1* pThis, float val); // +0x78
};
struct IAudio2PS1
{
    IAudio2VtblPS1* vtbl;
};

struct Renderable63FPS1;
struct Renderable63FVtblPS1
{
    u8   pad_00[0xd8];
    void (*GetAttachment)(Renderable63FPS1* pThis, s32 idx, Vec3PS1* pPos, Vec3PS1* pAng); // +0xd8
};
struct Renderable63FPS1
{
    Renderable63FVtblPS1* vtbl;
};

struct TurretPS1;
struct TurretVtblPS1
{
    u8       pad_00[0x48];
    Vec3PS1* (*GetAngles)(TurretPS1* pThis); // +0x48
};
struct TurretPS1
{
    TurretVtblPS1*   vtbl;
    u8               pad_08[0x08];
    Renderable63FPS1 m_Renderable; // +0x10
    u8               pad_18[0x1a34];
    s32              m_nAttachment; // +0x1a4c
};

struct Ent6DEPS1;
struct Ent6DEVtblPS1
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(Ent6DEPS1* pThis, float flTime); // +0x3a0
};
struct Ent6DEPS1
{
    Ent6DEVtblPS1* vtbl;
    u8             pad_08[0x12c];
    Vec3PS1        m_vec134; // +0x134
    u8             pad_140[0x8d0];
    Vec3PS1        m_vecA10; // +0xa10
};

struct IMat747PS1;
struct IMat747VtblPS1
{
    u8    pad_00[0x350];
    void* (*GetVar)(IMat747PS1* pThis, u16 h); // +0x350
    u8    pad_358[0x58];
    void  (*SetVar)(IMat747PS1* pThis, u16 h, s32 val); // +0x3b0
};
struct IMat747PS1
{
    IMat747VtblPS1* vtbl;
};

struct IRenderable747PS1;
struct IRenderable747VtblPS1
{
    u8    pad_00[0x30];
    void* (*Fn30)(IRenderable747PS1* pThis); // +0x30
};
struct IRenderable747PS1
{
    IRenderable747VtblPS1* vtbl;
};

struct IUnknownEnt747PS1;
struct IUnknownEnt747VtblPS1
{
    u8                 pad_00[0x08];
    IRenderable747PS1* (*GetRenderable)(IUnknownEnt747PS1* pThis); // +0x08
};
struct IUnknownEnt747PS1
{
    IUnknownEnt747VtblPS1* vtbl;
};

struct ToggleProxyPS1
{
    u8          pad_00[0x08];
    IMat747PS1* m_pMat; // +0x08
    u16         m_hVar; // +0x10
    u16         m_hOut; // +0x12
};

extern "C"
{
    extern GlobalVarsPS1*     g_pGlobals_PS1;
    extern GlobalStatePS1*    g_pState_PS1;
    extern ICascadeMgrPS1*    g_pCascadeMgr_PS1;
    extern LightEntPS1*       g_pLastCascade_PS1;
    extern u64                g_BitSet_61CED0[];
    extern Vec3PS1            g_ColorOut_736E00;
    extern IRandPS1*          g_pRand_6BD9B0;
    extern Node616PS1**       g_ppNodes_616820;
    extern s32                g_nNodes_616820;
    extern ConVarFltPS1*      g_pCvarFlt_737840;
    extern ConVarIntPS1*      g_pCvarInt_737840;
    extern float              g_flStart_737840;
    extern float              g_flCur_737840;
    extern BaseHandlePS1      g_hLocal_71B950;
    extern EntHandleEntryPS1  g_EntList_71B950[];
    extern s32                g_nPairs_71B5E0;
    extern Pair71BPS1         g_Pairs_71B5E0[];
    extern ConVarIntPS1*      g_pCvar_6E54B0;
    extern AudioEnt6E5PS1*    g_pAudioEnt_6E54B0;
    extern IAudio1PS1*        g_pAudio1_6E54B0;
    extern IAudio2PS1*        g_pAudio2_6E54B0;
    extern ConVarFltPS1*      g_pCvar_6DE510;
}

extern "C" {

// @decomp va=0x140618890 symbol=UpdateSlot_618890 status=cleaned name=sub_140618890 subsys=client_entities
#pragma float_control(precise, on, push)
void UpdateSlot_618890(Obj618PS1* pThis, s32 idx, float flVal)
{
    float flThr = pThis->m_a2C8[idx];
    pThis->m_a2D0[idx] = pThis->m_a2B8[idx];
    if (flVal >= flThr)
    {
        pThis->m_a2D8[idx] = pThis->m_a2C0[idx];
        pThis->m_a2E0[idx] = flThr;
        pThis->m_a300[idx] = flThr;
        pThis->m_n2F4 = 0;
        pThis->m_n2E8 = 0;
        pThis->m_n320 = 0;
        pThis->m_b380 = (pThis->m_a2D0[idx] > 0.0f);
    }
}
#pragma float_control(pop)

// @decomp va=0x14061ced0 symbol=MarkBit_61CED0 status=cleaned name=shared_vfunc_61ced0 subsys=client_entities
void MarkBit_61CED0(ITest61CPS1* pThis, s32 unused, Ent61CPS1* pEnt)
{
    if (pEnt->m_p98 && pEnt->m_p98[0x1a9] && pThis->vtbl->IsEnabled(pThis))
    {
        u16 id = *pEnt->m_Sub760.vtbl->GetId(&pEnt->m_Sub760);
        u64 bit = 1ULL << (id & 0x3f);
        u64* pWord = &g_BitSet_61CED0[id >> 6];
        *pWord = (*pWord & ~bit) | bit;
    }
}

#pragma float_control(pop)

// @decomp va=0x140619ed0 symbol=GetBoundsForward_619ED0 status=cleaned name=sub_140619ed0 subsys=client_entities
void GetBoundsForward_619ED0(Ent619PS1* pThis, Vec3PS1* pMins, Vec3PS1* pMaxs)
{
    const Vec3PS1* pA = pThis->vtbl->GetMins(pThis);
    pMins->x = pA->x;
    pMins->y = pA->y;
    pMins->z = pA->z;
    const Vec3PS1* pB = pThis->vtbl->GetMaxs(pThis);
    pMaxs->x = pB->x;
    pMaxs->y = pB->y;
    pMaxs->z = pB->z;
    pThis->vtbl->Fn170(pThis, pMins, pMaxs);
}

#pragma float_control(pop)

// @decomp va=0x1406e54b0 symbol=UpdateAudio_6E54B0 status=cleaned name=sub_1406e54b0 subsys=client_entities
void UpdateAudio_6E54B0()
{
    if (!g_pCvar_6E54B0->m_nVal)
        return;
    AudioEnt6E5PS1* pEnt = g_pAudioEnt_6E54B0;
    if (!pEnt)
        return;
    g_pAudio1_6E54B0->vtbl->Fn80(g_pAudio1_6E54B0, pEnt->m_bA19);
    g_pAudio2_6E54B0->vtbl->Fn78(g_pAudio2_6E54B0, pEnt->m_flA28);
}

// @decomp va=0x140747a30 symbol=CBaseToggleTextureProxy_vfunc1_W8 status=cleaned name=CBaseToggleTextureProxy::vfunc_1 subsys=client_entities
void CBaseToggleTextureProxy_vfunc1_W8(ToggleProxyPS1* pThis, IUnknownEnt747PS1* pEnt)
{
    if (!pEnt)
        return;
    if (!pThis->m_pMat->vtbl->GetVar(pThis->m_pMat, pThis->m_hVar))
        return;
    IRenderable747PS1* pRend = pEnt->vtbl->GetRenderable(pEnt);
    if (!pRend->vtbl->Fn30(pRend))
        return;
    pThis->m_pMat->vtbl->SetVar(pThis->m_pMat, pThis->m_hOut, 0);
}

} // extern "C"