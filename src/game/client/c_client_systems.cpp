#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"

// ---------------------------------------------------------------------------
// Source Engine client systems: ClientModeShared, C_BaseAnimating,
// C_BaseEntity, C_PointCamera, ConVar & Team helpers
// ---------------------------------------------------------------------------

#define CCS_VFPAD8(n) \
    virtual void pad_##n##_0() = 0; virtual void pad_##n##_1() = 0; \
    virtual void pad_##n##_2() = 0; virtual void pad_##n##_3() = 0; \
    virtual void pad_##n##_4() = 0; virtual void pad_##n##_5() = 0; \
    virtual void pad_##n##_6() = 0; virtual void pad_##n##_7() = 0;

class IVGuiSurface_CCS
{
public:
    CCS_VFPAD8(0) CCS_VFPAD8(1) CCS_VFPAD8(2) CCS_VFPAD8(3) CCS_VFPAD8(4)
    CCS_VFPAD8(5)
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void GetScreenSize(s32& wide, s32& tall) = 0; // +0x1a8
};

class IBaseEntScript_CCS
{
public:
    CCS_VFPAD8(0) CCS_VFPAD8(1) CCS_VFPAD8(2) CCS_VFPAD8(3) CCS_VFPAD8(4)
    CCS_VFPAD8(5) CCS_VFPAD8(6) CCS_VFPAD8(7) CCS_VFPAD8(8) CCS_VFPAD8(9)
    CCS_VFPAD8(10)
    virtual void vf2c0() = 0;
    virtual void ChangeTeam(s32 nTeam) = 0; // +0x2c8
    virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    CCS_VFPAD8(12) CCS_VFPAD8(13) CCS_VFPAD8(14)
    virtual bool IsClientOnly() = 0; // +0x3c0

    u8 pad_08[0x518];
    u8 m_bClientCreated; // +0x520
};

struct C_PointCamera_CCS
{
    u8 pad_00[0xa80];
    u64 m_uMonitorState; // +0xa80
};

struct ConVarParent_CCS
{
    u8 pad_00[0x58];
    const char* m_pszString; // +0x58
};

extern "C" {
extern IVGuiSurface_CCS* g_pSurface_CCS;
extern u32 g_nCvarFlags_CCS_141742E58;
extern u32 g_nCvarFlags_CCS_141742478;
extern u32 g_nCvarFlags_CCS_141840448;
extern ConVarParent_CCS* g_pCvarParent_CCS_141742E68;
extern ConVarParent_CCS* g_pCvarParent_CCS_141742488;
extern ConVarParent_CCS* g_pCvarParent_CCS_141840458;

void Anim_Shutdown1_CCS(u8* pEnt, bool bFlag);
void Anim_Shutdown2_CCS(u8* pEnt);
void Anim_BaseRelease_CCS(u8* pNet);
void Camera_MonitorOp1_CCS(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx);
void Camera_MonitorOp2_CCS(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx);
void Camera_MonitorOp3_CCS(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx);
}

static const char s_szNeverAsString_CCS[] = "FCVAR_NEVER_AS_STRING";
static const char s_szEmptyStr_CCS[] = "";

extern "C" {

#pragma float_control(precise, on)
// @decomp va=0x1405ce070 symbol=ClientModeShared_GetDeathMessageStartHeight status=cleaned name=ClientModeShared::GetDeathMessageStartHeight subsys=client_entities
DECOMP_NOINLINE s32 ClientModeShared_GetDeathMessageStartHeight(void* pThis)
{
    (void)pThis;
    s32 tall, wide;
    g_pSurface_CCS->GetScreenSize(wide, tall);
    return (s32)(((f64)(f32)tall / 1080.0) * 90.0);
}
#pragma float_control(precise, off)

// @decomp va=0x1405fccc0 symbol=C_BaseAnimating_FakeRelease status=cleaned name=C_BaseAnimating::FakeRelease subsys=client_entities
DECOMP_NOINLINE void C_BaseAnimating_FakeRelease(u8* pThis)
{
    Anim_Shutdown1_CCS(pThis - 0x18, true);
    Anim_Shutdown2_CCS(pThis - 0x18);
    Anim_BaseRelease_CCS(pThis);
}

// @decomp va=0x140621d00 symbol=C_BaseEntity_ChangeTeam_Script status=cleaned name=C_BaseEntity::ChangeTeam_Script subsys=client_entities
DECOMP_NOINLINE void C_BaseEntity_ChangeTeam_Script(IBaseEntScript_CCS* pThis, s32 nTeam)
{
    if (!pThis)
    {
        DevWarning_8ddb70("IsClientOnly called on a null entity.\n");
    }
    else if (pThis->m_bClientCreated)
    {
        goto do_change;
    }
    if (!pThis->IsClientOnly())
    {
        DevWarning_8ddb70("May not SetTeam() on a server-created entity on the client");
        return;
    }
do_change:
    pThis->ChangeTeam(nTeam);
}

// @decomp va=0x1406861a0 symbol=ConVar_GetString_6861a0 status=cleaned name=sub_1406861a0 subsys=client_entities
DECOMP_NOINLINE const char* ConVar_GetString_6861a0()
{
    if (g_nCvarFlags_CCS_141742E58 & 0x1000u)
        return s_szNeverAsString_CCS;
    const char* s = g_pCvarParent_CCS_141742E68->m_pszString;
    return s ? s : s_szEmptyStr_CCS;
}

// @decomp va=0x1406861d0 symbol=ConVar_GetString_6861d0 status=cleaned name=sub_1406861d0 subsys=client_entities
DECOMP_NOINLINE const char* ConVar_GetString_6861d0()
{
    if (g_nCvarFlags_CCS_141742478 & 0x1000u)
        return s_szNeverAsString_CCS;
    const char* s = g_pCvarParent_CCS_141742488->m_pszString;
    return s ? s : s_szEmptyStr_CCS;
}

// @decomp va=0x140686200 symbol=ConVar_GetString_686200 status=cleaned name=sub_140686200 subsys=client_entities
DECOMP_NOINLINE const char* ConVar_GetString_686200()
{
    if (g_nCvarFlags_CCS_141840448 & 0x1000u)
        return s_szNeverAsString_CCS;
    const char* s = g_pCvarParent_CCS_141840458->m_pszString;
    return s ? s : s_szEmptyStr_CCS;
}

// @decomp va=0x1406900f0 symbol=C_PointCamera_MonitorOp1_6900f0 status=cleaned name=sub_1406900f0 subsys=client_entities
DECOMP_NOINLINE void C_PointCamera_MonitorOp1_6900f0(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx)
{
    if ((u32)idx <= 12u)
    {
        pThis->m_uMonitorState = 0;
        Camera_MonitorOp1_CCS(pThis, a2, a3, idx);
        return;
    }
    DevWarning_8ddb70("Invalid easing type selected. Expects values between 0 and %i\n", 12);
}

// @decomp va=0x140690120 symbol=C_PointCamera_MonitorOp2_690120 status=cleaned name=sub_140690120 subsys=client_entities
DECOMP_NOINLINE void C_PointCamera_MonitorOp2_690120(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx)
{
    if ((u32)idx <= 12u)
    {
        pThis->m_uMonitorState = 0;
        Camera_MonitorOp2_CCS(pThis, a2, a3, idx);
        return;
    }
    DevWarning_8ddb70("Invalid easing type selected. Expects values between 0 and %i\n", 12);
}

// @decomp va=0x140690150 symbol=C_PointCamera_MonitorOp3_690150 status=cleaned name=sub_140690150 subsys=client_entities
DECOMP_NOINLINE void C_PointCamera_MonitorOp3_690150(C_PointCamera_CCS* pThis, void* a2, void* a3, s32 idx)
{
    if ((u32)idx <= 12u)
    {
        pThis->m_uMonitorState = 0;
        Camera_MonitorOp3_CCS(pThis, a2, a3, idx);
        return;
    }
    DevWarning_8ddb70("Invalid easing type selected. Expects values between 0 and %i\n", 12);
}

// @decomp va=0x1406cfc20 symbol=Team_GetCount_6cfc20 status=cleaned name=sub_1406cfc20 subsys=client_entities
DECOMP_NOINLINE s32 Team_GetCount_6cfc20(u8* pThis, s32 nTeam)
{
    if (nTeam == 2)
        return *(s32*)(pThis + 0xa14);
    if (nTeam == 3)
        return *(s32*)(pThis + 0xa10);
    DevWarning_8ddb70("Cannot get count for team %d.", nTeam);
    return 0;
}

// @decomp va=0x1406cfc60 symbol=Team_GetCount_6cfc60 status=cleaned name=sub_1406cfc60 subsys=client_entities
DECOMP_NOINLINE s32 Team_GetCount_6cfc60(u8* pThis, s32 nTeam)
{
    if (nTeam == 2)
        return *(s32*)(pThis + 0xa1c);
    if (nTeam == 3)
        return *(s32*)(pThis + 0xa18);
    DevWarning_8ddb70("Cannot get count for team %d.", nTeam);
    return 0;
}

// @decomp va=0x1406cfca0 symbol=Team_GetCount_6cfca0 status=cleaned name=sub_1406cfca0 subsys=client_entities
DECOMP_NOINLINE s32 Team_GetCount_6cfca0(u8* pThis, s32 nTeam)
{
    if (nTeam == 2)
        return *(s32*)(pThis + 0xa24);
    if (nTeam == 3)
        return *(s32*)(pThis + 0xa20);
    DevWarning_8ddb70("Cannot get count for team %d.", nTeam);
    return 0;
}

}
