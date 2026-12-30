#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client entity descriptors, deleting dtors, & field accessors
// ---------------------------------------------------------------------------

extern "C" {
extern u8 g_ClientDesc_14132C030[];
extern u8 g_ClientDesc_1413ABF98[];
extern u8 g_ClientDesc_1413AD750[];
extern u8 g_ClientDesc_1413AD768[];
extern u8 g_ClientDesc_1413AD980[];
extern u8 g_ClientDesc_1413BE8C0[];
extern u8 g_ClientDesc_141401A10[];
extern u8 g_ClientDesc_1414043B0[];
extern u8 g_ClientDesc_141405020[];
extern u8 g_ClientDesc_141405A80[];
extern u8 g_ClientDesc_141405AA8[];
extern u8 g_ClientDesc_1414064D8[];
extern u8 g_ClientDesc_141408200[];
extern u8 g_ClientDesc_1414099E0[];
extern u8 g_ClientDesc_141409B10[];
extern u8 g_ClientDesc_14140C890[];
extern u8 g_ClientDesc_14140C950[];
extern u8 g_ClientDesc_14140CA20[];
extern u8 g_ClientDesc_14140CA50[];
extern u8 g_ClientDesc_14140CFA8[];
extern u8 g_ClientDesc_14140D328[];
extern u8 g_ClientDesc_14140D3D8[];
extern u8 g_ClientDesc_14140F270[];
extern u8 g_ClientDesc_141419410[];
extern u8 g_ClientDesc_141431E60[];
extern u8 g_ClientDesc_141444670[];
extern u8 g_ClientDesc_141444890[];
extern u8 g_ClientDesc_141459710[];
extern u8 g_ClientDesc_141459988[];
extern u8 g_ClientDesc_141459998[];
extern u8 g_ClientDesc_14147C510[];
extern u8 g_ClientDesc_14147C548[];
extern u8 g_ClientDesc_14147C618[];
extern u8 g_ClientDesc_14147EF58[];
extern u8 g_ClientDesc_14147EF68[];
extern u8 g_ClientDesc_14147EF98[];
extern u8 g_ClientDesc_14147EFB0[];
extern u8 g_ClientDesc_14147EFD8[];
extern u8 g_ClientDesc_14147EFF0[];
extern u8 g_ClientDesc_14147F268[];
extern u8 g_ClientDesc_14147F630[];
extern u8 g_ClientDesc_14147F6C0[];
extern u8 g_ClientDesc_14147F710[];
extern u8 g_ClientDesc_14147F730[];
extern u8 g_ClientDesc_14147F740[];
extern u8 g_ClientDesc_14147F808[];
extern u8 g_ClientDesc_14147F918[];
extern u8 g_ClientDesc_14147FA30[];
extern u8 g_ClientDesc_14147FA58[];
extern u8 g_ClientDesc_14147FAA8[];
extern u8 g_ClientDesc_1414809F8[];
extern u8 g_ClientDesc_141480A90[];
extern u8 g_ClientDesc_14171F490[];
extern u8 g_ClientDesc_14171F4D0[];
extern u8 g_ClientDesc_14171F510[];
extern u8 g_ClientDesc_14171F550[];
extern u8 g_ClientDesc_14171F590[];
extern u8 g_ClientDesc_14171F5D0[];
extern u8 g_ClientDesc_14171F670[];
extern u8 g_ClientDesc_14171F6B0[];
extern u8 g_ClientDesc_14171F6F0[];
extern u8 g_ClientDesc_14171F740[];
extern u8 g_ClientDesc_14171F780[];
extern u8 g_ClientDesc_14171F7C0[];
extern u8 g_ClientDesc_14171F800[];
extern u8 g_ClientDesc_14171F840[];
extern u8 g_ClientDesc_14171F880[];
extern u8 g_ClientDesc_14171F8E0[];
extern u8 g_ClientDesc_14171F920[];
extern u8 g_ClientDesc_14171F960[];
extern u8 g_ClientDesc_14171F9A0[];
extern u8 g_ClientDesc_14171F9E0[];
extern u8 g_ClientDesc_14171FA60[];
extern u8 g_ClientDesc_14171FAA0[];
extern u8 g_ClientDesc_14171FAE0[];
extern u8 g_ClientDesc_14171FB30[];
extern u8 g_ClientDesc_14171FB70[];
extern u8 g_ClientDesc_14171FBB0[];
extern u8 g_ClientDesc_14171FBF0[];
extern u8 g_ClientDesc_14171FC30[];
extern u8 g_ClientDesc_14171FC70[];
extern u8 g_ClientDesc_14171FD00[];
extern u8 g_ClientDesc_14171FDB0[];
extern u8 g_ClientDesc_14171FE50[];
extern u8 g_ClientDesc_14171FE90[];
extern u8 g_ClientDesc_1417227B0[];
extern u8 g_ClientDesc_141722980[];
extern u8 g_ClientDesc_141722A00[];
extern u8 g_ClientDesc_141722A80[];
extern u8 g_ClientDesc_141722C00[];
extern u8 g_ClientDesc_141722E20[];
extern u8 g_ClientDesc_141722E60[];
extern u8 g_ClientDesc_141723560[];
extern u8 g_ClientDesc_1417235A0[];
extern u8 g_ClientDesc_1417235E0[];
extern u8 g_ClientDesc_141723620[];
extern u8 g_ClientDesc_141739FB8[];
extern u8 g_ClientDesc_14173A058[];
extern u8 g_ClientDesc_14173A0F8[];
extern u8 g_ClientDesc_14173A418[];
extern u8 g_ClientDesc_14173A4B8[];
extern u8 g_ClientDesc_14173A558[];
extern u8 g_ClientDesc_14173A698[];
extern u8 g_ClientDesc_14173A9B8[];
extern u8 g_ClientDesc_14173AF58[];
extern u8 g_ClientDesc_14173B4F8[];
extern u8 g_ClientDesc_14173B698[];
extern u8 g_ClientDesc_14173B918[];
extern u8 g_ClientDesc_14173BEF8[];
extern u8 g_ClientDesc_14173C218[];
extern u8 g_ClientDesc_14173C5D8[];
extern u8 g_ClientDesc_14173C678[];
extern u8 g_ClientDesc_14173CA18[];
extern u8 g_ClientDesc_14173CB58[];
extern u8 g_ClientDesc_14173CE18[];
extern u8 g_ClientDesc_14173D428[];
extern u8 g_ClientDesc_14173D608[];
extern u8 g_ClientDesc_14173E3B8[];
extern u8 g_ClientDesc_14173E638[];
extern u8 g_ClientDesc_14173E818[];
extern u8 g_ClientDesc_14173EA98[];
extern u8 g_ClientDesc_14173EB08[];
extern u8 g_ClientDesc_14173EE68[];
extern u8 g_ClientDesc_14173F2C8[];
extern u8 g_ClientDesc_14173F4A8[];
extern u8 g_ClientDesc_14173F5E8[];
extern u8 g_ClientDesc_14173F908[];
extern u8 g_ClientDesc_14173FD38[];
extern u8 g_ClientDesc_14173FFB8[];
extern u8 g_ClientDesc_141740198[];
extern u8 g_ClientDesc_1417402D8[];
extern u8 g_ClientDesc_1417404B8[];
extern u8 g_ClientDesc_1417405F8[];
extern u8 g_ClientDesc_141740698[];
extern u8 g_ClientDesc_141740818[];
extern u8 g_ClientDesc_141740FB8[];
extern u8 g_ClientDesc_141741488[];
extern u8 g_ClientDesc_141741708[];
extern u8 g_ClientDesc_141742868[];
extern u8 g_ClientDesc_141742AE8[];
extern u8 g_ClientDesc_141743068[];
extern u8 g_ClientDesc_1417439C8[];
extern u8 g_ClientDesc_141743E28[];
extern u8 g_ClientDesc_141744E38[];
extern u8 g_ClientDesc_141747198[];
extern u8 g_ClientDesc_141747238[];
extern u8 g_ClientDesc_141807FE8[];
extern u8 g_ClientDesc_141808428[];
extern u8 g_ClientDesc_141808668[];
extern u8 g_ClientDesc_141808788[];
extern u8 g_ClientDesc_1418088C8[];
extern u8 g_ClientDesc_141808968[];
extern u8 g_ClientDesc_141808BC8[];
extern u8 g_ClientDesc_141808D08[];
extern u8 g_ClientDesc_141842F98[];
extern u8 g_ClientDesc_141843738[];
extern u8 g_ClientDesc_14186FEB8[];
extern u8 g_ClientDesc_141870078[];
extern u8 g_ClientDesc_141870258[];
extern u8 g_ClientDesc_1418702F8[];
extern u8 g_ClientDesc_141870548[];
extern u8 g_ClientDesc_1418714E8[];
extern u8 g_ClientDesc_141871878[];
extern u8 g_ClientDesc_141871918[];
extern u8 g_ClientDesc_141871E18[];
extern u8 g_ClientDesc_141872458[];
extern u8 g_ClientDesc_141872958[];
extern u8 g_ClientDesc_141873F78[];
extern u8 g_ClientDesc_1418740B8[];
extern u8 g_ClientDesc_141874158[];
extern u8 g_ClientDesc_141874AC8[];
extern u8 g_ClientDesc_141874C08[];
extern u8 g_ClientDesc_141874F78[];
extern u8 g_ClientDesc_141875158[];
extern u8 g_ClientDesc_141875308[];
extern u8 g_ClientDesc_141876638[];
extern u8 g_ClientDesc_1418766D8[];
extern u8 g_ClientDesc_141876958[];
extern u8 g_ClientDesc_141876B38[];
extern u8 g_ClientDesc_141876D08[];
extern u8 g_ClientDesc_141876E48[];
extern u8 g_ClientDesc_141F10970[];
extern u8 g_ClientDesc_141F11F50[];
extern u8 g_ClientDesc_141F1D1D0[];
extern u8 g_ClientDesc_141F1F350[];
extern u8 g_ClientDesc_141F1F790[];
extern u8 g_ClientDesc_141F23E90[];
extern u8 g_ClientDesc_141F257B0[];
extern u8 g_ClientDesc_141F25C90[];
extern u8 g_ClientDesc_141F29420[];
extern u8 g_ClientDesc_141F29640[];
extern u8 g_ClientDesc_141F29760[];
extern u8 g_ClientDesc_141F2BCF0[];
extern u8 g_ClientDesc_141F2E810[];
extern u8 g_ClientDesc_141F2F8C0[];
extern u8 g_ClientDesc_141F309D0[];
extern u8 g_ClientDesc_141F30CF0[];
extern u8 g_ClientDesc_141F336F0[];
extern u8 g_ClientDesc_1421B3FA8[];
extern u8 g_ClientDesc_1422B4510[];
extern u8 g_ClientDesc_1422B7D40[];
extern u8 g_ClientDesc_1422C6130[];
extern u8 g_ClientDesc_1422CAD90[];
extern u8 g_ClientDesc_1422CFC50[];
extern u8 g_ClientDesc_1422D5120[];
extern u8 g_ClientDesc_1422D7400[];
extern u8 g_ClientDesc_1422D7C90[];
extern u8 g_ClientDesc_14231FF90[];
extern u8 g_ClientDesc_1423204B0[];
extern u8 g_ClientDesc_142327230[];
extern u8 g_ClientDesc_142327830[];
extern u8 g_ClientDesc_14232B680[];
extern u8 g_ClientDesc_142331230[];
extern u8 g_ClientDesc_1423321E0[];
extern u8 g_ClientDesc_167215070[];
extern void* g_Vtable1_141324A78;
extern void* g_Vtable1_141329A98;
extern void* g_Vtable1_14132A030;
extern void* g_Vtable1_1413CB420;
extern void* g_Vtable1_1413CB5F0;
extern void* g_Vtable1_1413E7598;
extern void* g_Vtable1_1413F2178;
extern void* g_Vtable1_1413FA310;
extern void* g_Vtable1_141401200;
extern void* g_Vtable1_141426CB8;
extern void* g_Vtable2_1413E8A00;
extern void* g_pClientGlobal_141300308;
extern void* g_pClientGlobal_141300328;
extern u32 g_uClientGlobal_14D4EA6C8;
extern u8 g_bClientGlobal_CEA;

void OperatorDelete_14117FCF0(void* pMem, u64 nSize);
void* VGui_GetPanelMgr_140489E10();
void* VGui_FindPanel_140489AF0(void* pMgr, const char* pszName);
void Script_ReportBoundsErr_1408DDB70(const char* fmt, s32 idx, s32 maxCount);
void* Client_GetSubObj_1407861B0();
void Client_ActionSubObj_1409A1370(void* pObj);
void Client_ActionSubObj_1409A18B0(void* pObj);
void Client_ActionSubObj_1409ACE00(void* pObj);
void Client_ActionSubObj_1409AD2F0(void* pObj);
void Client_ActionSubObj_1409ADC20(void* pObj);
void Client_ActionSubObj_1409AEA80(void* pObj);
}

extern "C" {

// @decomp va=0x1405c0bd0 symbol=ClientEnt_lea_global_5c0bd0 status=cleaned name=CHLClient::vfunc_60 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5c0bd0() { return g_ClientDesc_141F10970; }

// @decomp va=0x1405c2290 symbol=ClientEnt_get_gu32_5c2290 status=cleaned name=CHLClient::vfunc_112 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_gu32_5c2290() { return g_uClientGlobal_14D4EA6C8; }

// @decomp va=0x1405c59b0 symbol=ClientEnt_lea_global_5c59b0 status=cleaned name=sub_1405c59b0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5c59b0() { return g_ClientDesc_1421B3FA8; }

// @decomp va=0x1405c5ec0 symbol=ClientEnt_lea_member_5c5ec0 status=cleaned name=CClientEntityList::vfunc_11 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_5c5ec0(u8* pThis) { return pThis + 0x38; }

// @decomp va=0x1405c5f20 symbol=ClientEnt_set_u32_5c5f20 status=cleaned name=CClientEntityList::vfunc_9 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_5c5f20(u8* pThis, u32 v) { *(u32*)(pThis + 0x2c) = v; }

// @decomp va=0x1405c5f30 symbol=ClientEnt_get_u32_5c5f30 status=cleaned name=CClientEntityList::vfunc_8 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_5c5f30(u8* pThis) { return *(u32*)(pThis + 0x34); }

// @decomp va=0x1405ce130 symbol=ClientEnt_vgui_find_5ce130 status=cleaned name=FullscreenViewport::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_5ce130()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "FullscreenViewport");
}

// @decomp va=0x1405ce1c0 symbol=ClientEnt_lea_global_5ce1c0 status=cleaned name=sub_1405ce1c0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5ce1c0() { return g_ClientDesc_1413AD750; }

// @decomp va=0x1405ce300 symbol=ClientEnt_lea_global_5ce300 status=cleaned name=sub_1405ce300 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5ce300() { return g_ClientDesc_1413AD768; }

// @decomp va=0x1405cf0f0 symbol=ClientEnt_lea_global_5cf0f0 status=cleaned name=CClientShadowMgr::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5cf0f0() { return g_ClientDesc_1413AD980; }

// @decomp va=0x1405d30f0 symbol=ClientEnt_dtor1_5d30f0 status=cleaned name=CEffectsList::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_5d30f0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413CB420;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 8208);
    return pThis;
}

// @decomp va=0x1405d4730 symbol=ClientEnt_get_f32_5d4730 status=cleaned name=CViewRender::vfunc_25 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_5d4730(u8* pThis) { return *(f32*)(pThis + 0xf2158); }

// @decomp va=0x1405d7390 symbol=ClientEnt_dtor1_5d7390 status=cleaned name=shared_vfunc_5d7390 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_5d7390(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 40);
    return pThis;
}

// @decomp va=0x1405da3d0 symbol=ClientEnt_dtor1_5da3d0 status=cleaned name=shared_vfunc_5da3d0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_5da3d0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 32);
    return pThis;
}

// @decomp va=0x1405db050 symbol=ClientEnt_lea_global_5db050 status=cleaned name=C_AI_BaseNPC::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5db050() { return g_ClientDesc_141741708; }

// @decomp va=0x1405db810 symbol=ClientEnt_lea_global_5db810 status=cleaned name=C_NPC_Drone::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5db810() { return g_ClientDesc_141F257B0; }

// @decomp va=0x1405dda40 symbol=ClientEnt_lea_member_5dda40 status=cleaned name=shared_vfunc_5dda40 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_5dda40(u8* pThis) { return pThis + 0x19eb; }

// @decomp va=0x1405ddaa0 symbol=ClientEnt_get_u32_5ddaa0 status=cleaned name=sub_1405ddaa0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_5ddaa0(u8* pThis) { return *(u32*)(pThis + 0x1a38); }

// @decomp va=0x1405ddb50 symbol=ClientEnt_lea_global_5ddb50 status=cleaned name=C_TitanSoul::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5ddb50() { return g_ClientDesc_141F309D0; }

// @decomp va=0x1405dfbb0 symbol=ClientEnt_lea_global_5dfbb0 status=cleaned name=C_TitanSoul::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5dfbb0() { return g_ClientDesc_14173BEF8; }

// @decomp va=0x1405e0e10 symbol=ClientEnt_lea_global_5e0e10 status=cleaned name=C_AmbientGeneric::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e0e10() { return g_ClientDesc_14173E818; }

// @decomp va=0x1405e3010 symbol=ClientEnt_lea_global_5e3010 status=cleaned name=C_AmbientGeneric::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e3010() { return g_ClientDesc_141F29420; }

// @decomp va=0x1405e3c40 symbol=ClientEnt_lea_global_5e3c40 status=cleaned name=C_AnimationLayer::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e3c40() { return g_ClientDesc_14171FC30; }

// @decomp va=0x1405e4c70 symbol=ClientEnt_lea_global_5e4c70 status=cleaned name=PredictedAnimEventData_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e4c70() { return g_ClientDesc_14171FAA0; }

// @decomp va=0x1405e51e0 symbol=ClientEnt_lea_global_5e51e0 status=cleaned name=shared_vfunc_5e51e0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e51e0() { return g_ClientDesc_141740698; }

// @decomp va=0x1405e6670 symbol=ClientEnt_lea_global_5e6670 status=cleaned name=shared_vfunc_5e6670 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e6670() { return g_ClientDesc_14171F550; }

// @decomp va=0x1405e7600 symbol=ClientEnt_lea_global_5e7600 status=cleaned name=C_ClientRagdoll::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e7600() { return g_ClientDesc_14171FBB0; }

// @decomp va=0x1405e8480 symbol=ClientEnt_lea_global_5e8480 status=cleaned name=shared_vfunc_5e8480 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5e8480() { return g_ClientDesc_141F2E810; }

// @decomp va=0x1405fad30 symbol=ClientEnt_get_f32_5fad30 status=cleaned name=sub_1405fad30 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_5fad30(u8* pThis) { return *(f32*)(pThis + 0xf0c); }

// @decomp va=0x1405fad90 symbol=ClientEnt_lea_global_5fad90 status=cleaned name=C_BoneFollower::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5fad90() { return g_ClientDesc_14173A058; }

// @decomp va=0x1405fd4d0 symbol=ClientEnt_lea_global_5fd4d0 status=cleaned name=C_BaseAnimatingOverlay::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5fd4d0() { return g_ClientDesc_14173F2C8; }

// @decomp va=0x1405ffdc0 symbol=ClientEnt_lea_global_5ffdc0 status=cleaned name=C_BaseAnimatingOverlay::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_5ffdc0() { return g_ClientDesc_14171F6F0; }

// @decomp va=0x140602430 symbol=ClientEnt_lea_member_602430 status=cleaned name=C_CombatWeaponClone::vfunc_230 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_602430(u8* pThis) { return pThis + 0x1304; }

// @decomp va=0x140602a50 symbol=ClientEnt_lea_global_602a50 status=cleaned name=C_BaseCombatCharacter::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_602a50() { return g_ClientDesc_14173B918; }

// @decomp va=0x140604850 symbol=ClientEnt_lea_global_604850 status=cleaned name=WeaponInventory_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_604850() { return g_ClientDesc_14171FC70; }

// @decomp va=0x140604860 symbol=ClientEnt_lea_global_604860 status=cleaned name=shared_vfunc_604860 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_604860() { return g_ClientDesc_14171F740; }

// @decomp va=0x140605dd0 symbol=ClientEnt_lea_global_605dd0 status=cleaned name=C_BaseCombatCharacter::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_605dd0() { return g_ClientDesc_1422B4510; }

// @decomp va=0x14060a0a0 symbol=ClientEnt_lea_global_60a0a0 status=cleaned name=shared_vfunc_60a0a0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_60a0a0() { return g_ClientDesc_141740818; }

// @decomp va=0x14060a650 symbol=ClientEnt_get_u32_60a650 status=cleaned name=sub_14060a650 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_60a650(u8* pThis) { return *(u32*)(pThis + 0x950); }

// @decomp va=0x14060a660 symbol=ClientEnt_get_u32_60a660 status=cleaned name=sub_14060a660 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_60a660(u8* pThis) { return *(u32*)(pThis + 0x94c); }

// @decomp va=0x14060a670 symbol=ClientEnt_lea_global_60a670 status=cleaned name=shared_vfunc_60a670 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_60a670() { return g_ClientDesc_141F30CF0; }

// @decomp va=0x140614b00 symbol=ClientEnt_lea_global_614b00 status=cleaned name=C_SkyCamera::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_614b00() { return g_ClientDesc_14173FD38; }

// @decomp va=0x140614c60 symbol=ClientEnt_lea_global_614c60 status=cleaned name=shared_vfunc_614c60 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_614c60() { return g_ClientDesc_14171FA60; }

// @decomp va=0x140619cb0 symbol=ClientEnt_set_f32_619cb0 status=cleaned name=sub_140619cb0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_619cb0(u8* pThis, f32 v) { *(f32*)(pThis + 0x2f0) = v; }

// @decomp va=0x140619cc0 symbol=ClientEnt_set_f32_619cc0 status=cleaned name=sub_140619cc0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_619cc0(u8* pThis, f32 v) { *(f32*)(pThis + 0x2f4) = v; }

// @decomp va=0x140619dd0 symbol=ClientEnt_set_f32_619dd0 status=cleaned name=sub_140619dd0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_619dd0(u8* pThis, f32 v) { *(f32*)(pThis + 0x2f8) = v; }

// @decomp va=0x140619e10 symbol=ClientEnt_get_f32_619e10 status=cleaned name=sub_140619e10 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_619e10(u8* pThis) { return *(f32*)(pThis + 0x2f8); }

// @decomp va=0x140619e20 symbol=ClientEnt_get_f32_619e20 status=cleaned name=sub_140619e20 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_619e20(u8* pThis) { return *(f32*)(pThis + 0x2fc); }

// @decomp va=0x14061a3c0 symbol=ClientEnt_bit_get_61a3c0 status=cleaned name=sub_14061a3c0 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_61a3c0(u8* pThis)
{
    return (*(u32*)(pThis + 0x98) >> 15) & 1;
}

// @decomp va=0x14061a3d0 symbol=ClientEnt_bit_get_61a3d0 status=cleaned name=sub_14061a3d0 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_61a3d0(u8* pThis)
{
    return (*(u32*)(pThis + 0x394) >> 8) & 1;
}

// @decomp va=0x14061d430 symbol=ClientEnt_get_f32_61d430 status=cleaned name=shared_vfunc_61d430 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_61d430(u8* pThis) { return *(f32*)(pThis + 0x7ac); }

// @decomp va=0x14061e1b0 symbol=ClientEnt_get_z16_61e1b0 status=cleaned name=shared_vfunc_61e1b0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z16_61e1b0(u8* pThis) { return *(u16*)(pThis + 0x7a0); }

// @decomp va=0x14061e380 symbol=ClientEnt_get_u32_61e380 status=cleaned name=shared_vfunc_61e380 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_61e380(u8* pThis) { return *(u32*)(pThis + 0x3f0); }

// @decomp va=0x14061e470 symbol=ClientEnt_get_u32_61e470 status=cleaned name=sub_14061e470 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_61e470(u8* pThis) { return *(u32*)(pThis + 0x3f4); }

// @decomp va=0x14061e480 symbol=ClientEnt_get_u32_61e480 status=cleaned name=sub_14061e480 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_61e480(u8* pThis) { return *(u32*)(pThis + 0x3f8); }

// @decomp va=0x14061e490 symbol=ClientEnt_get_u32_61e490 status=cleaned name=sub_14061e490 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_61e490(u8* pThis) { return *(u32*)(pThis + 0x3fc); }

// @decomp va=0x14061f260 symbol=ClientEnt_lea_member_61f260 status=cleaned name=sub_14061f260 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_61f260(u8* pThis) { return pThis + 0x158; }

// @decomp va=0x1406231a0 symbol=ClientEnt_lea_global_6231a0 status=cleaned name=shared_vfunc_6231a0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6231a0() { return g_ClientDesc_14171FAE0; }

// @decomp va=0x1406243d0 symbol=ClientEnt_get_z8_6243d0 status=cleaned name=shared_vfunc_6243d0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_6243d0(u8* pThis) { return *(u8*)(pThis + 0x969); }

// @decomp va=0x1406255f0 symbol=ClientEnt_bit_get_6255f0 status=cleaned name=shared_vfunc_6255f0 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_6255f0(u8* pThis)
{
    return (*(u32*)(pThis + 0x3ec) >> 14) & 1;
}

// @decomp va=0x140625ce0 symbol=ClientEnt_lea_global_625ce0 status=cleaned name=C_BaseTempEntity::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_625ce0() { return g_ClientDesc_141740FB8; }

// @decomp va=0x140625dc0 symbol=ClientEnt_dtor2_625dc0 status=cleaned name=C_BaseTempEntity::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_625dc0(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 40);
    return pThis;
}

// @decomp va=0x140625e20 symbol=ClientEnt_lea_global_625e20 status=cleaned name=C_BaseToggle::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_625e20() { return g_ClientDesc_14173FFB8; }

// @decomp va=0x140625ed0 symbol=ClientEnt_lea_global_625ed0 status=cleaned name=shared_vfunc_625ed0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_625ed0() { return g_ClientDesc_14171F590; }

// @decomp va=0x140626020 symbol=ClientEnt_lea_global_626020 status=cleaned name=C_BaseButton::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_626020() { return g_ClientDesc_141741488; }

// @decomp va=0x14062b730 symbol=ClientEnt_lea_global_62b730 status=cleaned name=C_BreakableProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_62b730() { return g_ClientDesc_14173B4F8; }

// @decomp va=0x14062b8f0 symbol=ClientEnt_lea_global_62b8f0 status=cleaned name=C_ColorCorrection::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_62b8f0() { return g_ClientDesc_1417404B8; }

// @decomp va=0x14062e5a0 symbol=ClientEnt_get_ptr_62e5a0 status=cleaned name=C_CombatWeaponClone::vfunc_193 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_get_ptr_62e5a0(u8* pThis) { return *(void**)(pThis + 0x1338); }

// @decomp va=0x14062f310 symbol=ClientEnt_lea_global_62f310 status=cleaned name=C_DynamicLight::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_62f310() { return g_ClientDesc_141740198; }

// @decomp va=0x14062f810 symbol=ClientEnt_lea_global_62f810 status=cleaned name=C_DynamicLight::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_62f810() { return g_ClientDesc_141F11F50; }

// @decomp va=0x140631090 symbol=ClientEnt_lea_global_631090 status=cleaned name=C_EnvWind::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_631090() { return g_ClientDesc_14173A9B8; }

// @decomp va=0x140631380 symbol=ClientEnt_lea_global_631380 status=cleaned name=C_EntityDissolve::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_631380() { return g_ClientDesc_14173EB08; }

// @decomp va=0x1406327e0 symbol=ClientEnt_lea_global_6327e0 status=cleaned name=C_CascadeLight::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6327e0() { return g_ClientDesc_14173AF58; }

// @decomp va=0x140632d00 symbol=ClientEnt_lea_global_632d00 status=cleaned name=C_CascadeLight::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_632d00() { return g_ClientDesc_141F1D1D0; }

// @decomp va=0x140635c60 symbol=ClientEnt_lea_global_635c60 status=cleaned name=C_FogController::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_635c60() { return g_ClientDesc_14171F7C0; }

// @decomp va=0x140635fb0 symbol=ClientEnt_lea_global_635fb0 status=cleaned name=C_FogVolume::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_635fb0() { return g_ClientDesc_14171F9E0; }

// @decomp va=0x140638300 symbol=ClientEnt_lea_global_638300 status=cleaned name=C_BreakableSurface::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_638300() { return g_ClientDesc_14171F6B0; }

// @decomp va=0x140638440 symbol=ClientEnt_lea_global_638440 status=cleaned name=C_BreakableSurface::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_638440() { return g_ClientDesc_14173D428; }

// @decomp va=0x14063af00 symbol=ClientEnt_lea_global_63af00 status=cleaned name=C_FuncBrush::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63af00() { return g_ClientDesc_14173EE68; }

// @decomp va=0x14063afb0 symbol=ClientEnt_lea_global_63afb0 status=cleaned name=C_FuncBrushLightweight::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63afb0() { return g_ClientDesc_14173CB58; }

// @decomp va=0x14063beb0 symbol=ClientEnt_lea_global_63beb0 status=cleaned name=C_FuncMoveLinear::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63beb0() { return g_ClientDesc_14173C678; }

// @decomp va=0x14063d440 symbol=ClientEnt_lea_global_63d440 status=cleaned name=C_TEGibEvent::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63d440() { return g_ClientDesc_14173F4A8; }

// @decomp va=0x14063d450 symbol=ClientEnt_dtor2_63d450 status=cleaned name=C_TEGibEvent::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_63d450(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 56);
    return pThis;
}

// @decomp va=0x14063d560 symbol=ClientEnt_lea_global_63d560 status=cleaned name=C_MovieDisplay::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63d560() { return g_ClientDesc_14173B698; }

// @decomp va=0x14063ddb0 symbol=ClientEnt_lea_global_63ddb0 status=cleaned name=C_NPC_Drone::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63ddb0() { return g_ClientDesc_14173C5D8; }

// @decomp va=0x14063e9c0 symbol=ClientEnt_get_z8_63e9c0 status=cleaned name=sub_14063e9c0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_63e9c0(u8* pThis) { return *(u8*)(pThis + 0x1a80); }

// @decomp va=0x14063eab0 symbol=ClientEnt_lea_global_63eab0 status=cleaned name=C_NPC_Dropship::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63eab0() { return g_ClientDesc_14173C218; }

// @decomp va=0x14063ebc0 symbol=ClientEnt_lea_global_63ebc0 status=cleaned name=C_NPC_Dropship::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63ebc0() { return g_ClientDesc_141F25C90; }

// @decomp va=0x14063ee10 symbol=ClientEnt_get_z8_63ee10 status=cleaned name=sub_14063ee10 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_63ee10(u8* pThis) { return *(u8*)(pThis + 0x1ad9); }

// @decomp va=0x14063ee20 symbol=ClientEnt_get_z8_63ee20 status=cleaned name=C_NPC_Titan::vfunc_271 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_63ee20(u8* pThis) { return *(u8*)(pThis + 0x1ad8); }

// @decomp va=0x14063ee30 symbol=ClientEnt_lea_member_63ee30 status=cleaned name=C_NPC_Titan::vfunc_272 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_63ee30(u8* pThis) { return pThis + 0x1a48; }

// @decomp va=0x14063ef60 symbol=ClientEnt_lea_global_63ef60 status=cleaned name=C_NPC_Titan::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63ef60() { return g_ClientDesc_14173E638; }

// @decomp va=0x14063f820 symbol=ClientEnt_lea_global_63f820 status=cleaned name=C_NPC_Titan::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63f820() { return g_ClientDesc_141F29640; }

// @decomp va=0x14063fa70 symbol=ClientEnt_get_u32_63fa70 status=cleaned name=sub_14063fa70 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_63fa70(u8* pThis) { return *(u32*)(pThis + 0x1a40); }

// @decomp va=0x14063fc60 symbol=ClientEnt_lea_global_63fc60 status=cleaned name=C_NPC_SentryTurret::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_63fc60() { return g_ClientDesc_14173A4B8; }

// @decomp va=0x140640110 symbol=ClientEnt_lea_global_640110 status=cleaned name=C_NPC_SentryTurret::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_640110() { return g_ClientDesc_14171F840; }

// @decomp va=0x140640120 symbol=ClientEnt_lea_global_640120 status=cleaned name=C_NPC_SentryTurret::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_640120() { return g_ClientDesc_141F29760; }

// @decomp va=0x140640cc0 symbol=ClientEnt_lea_global_640cc0 status=cleaned name=C_ParticleSystem::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_640cc0() { return g_ClientDesc_14173EA98; }

// @decomp va=0x140642280 symbol=ClientEnt_lea_global_642280 status=cleaned name=C_ParticleSystem::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_642280() { return g_ClientDesc_14171F8E0; }

// @decomp va=0x140647c80 symbol=ClientEnt_lea_global_647c80 status=cleaned name=C_PhysBox::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_647c80() { return g_ClientDesc_14173D608; }

// @decomp va=0x140647e30 symbol=ClientEnt_lea_global_647e30 status=cleaned name=C_PhysicsProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_647e30() { return g_ClientDesc_14173F908; }

// @decomp va=0x1406486e0 symbol=ClientEnt_lea_global_6486e0 status=cleaned name=C_StatueProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6486e0() { return g_ClientDesc_1417402D8; }

// @decomp va=0x140649e00 symbol=ClientEnt_dtor1_649e00 status=cleaned name=shared_vfunc_649e00 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_649e00(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_14132A030;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 40);
    return pThis;
}

// @decomp va=0x14064a420 symbol=ClientEnt_lea_global_64a420 status=cleaned name=CPixelVisibilitySystem::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_64a420() { return g_ClientDesc_1413BE8C0; }

// @decomp va=0x1406529d0 symbol=ClientEnt_lea_global_6529d0 status=cleaned name=C_Player::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6529d0() { return g_ClientDesc_14173A698; }

// @decomp va=0x140656820 symbol=ClientEnt_lea_global_656820 status=cleaned name=C_PlayerState::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_656820() { return g_ClientDesc_14171F780; }

// @decomp va=0x140656830 symbol=ClientEnt_lea_global_656830 status=cleaned name=PlayerZiplineData_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_656830() { return g_ClientDesc_14171F960; }

// @decomp va=0x1406570b0 symbol=ClientEnt_lea_global_6570b0 status=cleaned name=Player_ViewOffsetEntityData_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6570b0() { return g_ClientDesc_14171F4D0; }

// @decomp va=0x140657440 symbol=ClientEnt_lea_global_657440 status=cleaned name=StatusEffectTimedData_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_657440() { return g_ClientDesc_14171FB30; }

// @decomp va=0x140657710 symbol=ClientEnt_lea_global_657710 status=cleaned name=StatusEffectEndlessData_Client::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_657710() { return g_ClientDesc_14171F510; }

// @decomp va=0x140657720 symbol=ClientEnt_lea_global_657720 status=cleaned name=C_Player::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_657720() { return g_ClientDesc_14171F9A0; }

// @decomp va=0x140661cf0 symbol=ClientEnt_lea_global_661cf0 status=cleaned name=C_Player::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_661cf0() { return g_ClientDesc_141F2F8C0; }

// @decomp va=0x14067b3b0 symbol=ClientEnt_lea_member_67b3b0 status=cleaned name=C_Player::vfunc_216 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_67b3b0(u8* pThis) { return pThis + 0x3a98; }

// @decomp va=0x14067b800 symbol=ClientEnt_get_z8_67b800 status=cleaned name=sub_14067b800 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_67b800(u8* pThis) { return *(u8*)(pThis + 0x2cb0); }

// @decomp va=0x14067b810 symbol=ClientEnt_get_z8_67b810 status=cleaned name=sub_14067b810 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_67b810(u8* pThis) { return *(u8*)(pThis + 0x2cb1); }

// @decomp va=0x140682520 symbol=ClientEnt_get_u32_682520 status=cleaned name=sub_140682520 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_682520(u8* pThis) { return *(u32*)(pThis + 0x3eb8); }

// @decomp va=0x1406825f0 symbol=ClientEnt_set_f32_6825f0 status=cleaned name=sub_1406825f0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_6825f0(u8* pThis, f32 v) { *(f32*)(pThis + 0x41a4) = v; }

// @decomp va=0x1406851d0 symbol=ClientEnt_get_f32_6851d0 status=cleaned name=sub_1406851d0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_6851d0(u8* pThis) { return *(f32*)(pThis + 0x4034); }

// @decomp va=0x1406851e0 symbol=ClientEnt_get_f32_6851e0 status=cleaned name=sub_1406851e0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_6851e0(u8* pThis) { return *(f32*)(pThis + 0x4030); }

// @decomp va=0x140686230 symbol=ClientEnt_get_gptr_686230 status=cleaned name=sub_140686230 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_get_gptr_686230() { return g_pClientGlobal_141300308; }

// @decomp va=0x140686240 symbol=ClientEnt_get_gptr_686240 status=cleaned name=sub_140686240 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_get_gptr_686240() { return g_pClientGlobal_141300328; }

// @decomp va=0x140689660 symbol=ClientEnt_lea_global_689660 status=cleaned name=C_PlayerLocalData::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_689660() { return g_ClientDesc_14171FBF0; }

// @decomp va=0x14068c390 symbol=ClientEnt_lea_global_68c390 status=cleaned name=C_PlayerResource::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_68c390() { return g_ClientDesc_14173F5E8; }

// @decomp va=0x14068cce0 symbol=ClientEnt_lea_global_68cce0 status=cleaned name=C_PlayerResource::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_68cce0() { return g_ClientDesc_14171F670; }

// @decomp va=0x14068dd00 symbol=ClientEnt_lea_global_68dd00 status=cleaned name=C_PointCamera::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_68dd00() { return g_ClientDesc_14173E3B8; }

// @decomp va=0x14068ddb0 symbol=ClientEnt_lea_global_68ddb0 status=cleaned name=C_PointCamera::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_68ddb0() { return g_ClientDesc_141F2BCF0; }

// @decomp va=0x14068f8c0 symbol=ClientEnt_set_f32_68f8c0 status=cleaned name=sub_14068f8c0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_68f8c0(u8* pThis, f32 v) { *(f32*)(pThis + 0xa9c) = v; }

// @decomp va=0x140690570 symbol=ClientEnt_lea_global_690570 status=cleaned name=C_PostProcessController::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_690570() { return g_ClientDesc_14173A558; }

// @decomp va=0x140690d20 symbol=ClientEnt_lea_global_690d20 status=cleaned name=C_DynamicProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_690d20() { return g_ClientDesc_1417405F8; }

// @decomp va=0x140691160 symbol=ClientEnt_lea_global_691160 status=cleaned name=C_DynamicProp::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_691160() { return g_ClientDesc_14171F880; }

// @decomp va=0x140691170 symbol=ClientEnt_lea_global_691170 status=cleaned name=C_DynamicPropLightweight::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_691170() { return g_ClientDesc_14173A418; }

// @decomp va=0x140691a30 symbol=ClientEnt_lea_global_691a30 status=cleaned name=C_DynamicPropLightweight::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_691a30() { return g_ClientDesc_14171FB70; }

// @decomp va=0x140691a40 symbol=ClientEnt_lea_global_691a40 status=cleaned name=C_PropSurvival::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_691a40() { return g_ClientDesc_14173CE18; }

// @decomp va=0x140691b80 symbol=ClientEnt_lea_global_691b80 status=cleaned name=C_PropSurvival::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_691b80() { return g_ClientDesc_14171F920; }

// @decomp va=0x140693c30 symbol=ClientEnt_get_z8_693c30 status=cleaned name=sub_140693c30 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_693c30(u8* pThis) { return *(u8*)(pThis + 0x1300); }

// @decomp va=0x140693de0 symbol=ClientEnt_lea_global_693de0 status=cleaned name=C_ScriptProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_693de0() { return g_ClientDesc_14173CA18; }

// @decomp va=0x140694470 symbol=ClientEnt_lea_global_694470 status=cleaned name=shared_vfunc_694470 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_694470() { return g_ClientDesc_14171F5D0; }

// @decomp va=0x140694480 symbol=ClientEnt_lea_global_694480 status=cleaned name=C_ScriptProp::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_694480() { return g_ClientDesc_141F336F0; }

// @decomp va=0x140694a90 symbol=ClientEnt_lea_global_694a90 status=cleaned name=C_DynamicProp::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_694a90() { return g_ClientDesc_141F1F350; }

// @decomp va=0x140694d10 symbol=ClientEnt_lea_global_694d10 status=cleaned name=C_PropSurvival::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_694d10() { return g_ClientDesc_1422B7D40; }

// @decomp va=0x140696480 symbol=ClientEnt_lea_global_696480 status=cleaned name=C_DeathBoxProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_696480() { return g_ClientDesc_141739FB8; }

// @decomp va=0x140696570 symbol=ClientEnt_lea_global_696570 status=cleaned name=C_DeathBoxProp::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_696570() { return g_ClientDesc_14171F490; }

// @decomp va=0x140696580 symbol=ClientEnt_lea_global_696580 status=cleaned name=C_DeathBoxProp::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_696580() { return g_ClientDesc_141F23E90; }

// @decomp va=0x1406967d0 symbol=ClientEnt_lea_global_6967d0 status=cleaned name=C_ShieldProp::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6967d0() { return g_ClientDesc_14173A0F8; }

// @decomp va=0x1406968d0 symbol=ClientEnt_lea_global_6968d0 status=cleaned name=C_ShieldProp::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6968d0() { return g_ClientDesc_14171F800; }

// @decomp va=0x1406968e0 symbol=ClientEnt_lea_global_6968e0 status=cleaned name=C_ShieldProp::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6968e0() { return g_ClientDesc_141F1F790; }

// @decomp va=0x140696b30 symbol=ClientEnt_get_z8_696b30 status=cleaned name=sub_140696b30 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_696b30(u8* pThis) { return *(u8*)(pThis + 0x1340); }

// @decomp va=0x1406bda60 symbol=ClientEnt_lea_global_6bda60 status=cleaned name=ILegacyParticleEffect::vfunc_9 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6bda60() { return g_ClientDesc_14132C030; }

// @decomp va=0x1406bdda0 symbol=ClientEnt_dtor1_6bdda0 status=cleaned name=IRopeManager::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_6bdda0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413FA310;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 8);
    return pThis;
}

// @decomp va=0x1406c7580 symbol=ClientEnt_lea_global_6c7580 status=cleaned name=C_SoundscapeSystem::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6c7580() { return g_ClientDesc_141401A10; }

// @decomp va=0x1406ca590 symbol=ClientEnt_lea_global_6ca590 status=cleaned name=C_ImportantOnEntSound::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6ca590() { return g_ClientDesc_141808968; }

// @decomp va=0x1406cafb0 symbol=ClientEnt_lea_global_6cafb0 status=cleaned name=C_SpotlightEnd::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cafb0() { return g_ClientDesc_141742AE8; }

// @decomp va=0x1406cd0f0 symbol=ClientEnt_get_u32_6cd0f0 status=cleaned name=sub_1406cd0f0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6cd0f0(u8* pThis) { return *(u32*)(pThis + 0xa04); }

// @decomp va=0x1406cd100 symbol=ClientEnt_get_f32_6cd100 status=cleaned name=sub_1406cd100 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_6cd100(u8* pThis) { return *(f32*)(pThis + 0xa08); }

// @decomp va=0x1406cd260 symbol=ClientEnt_lea_global_6cd260 status=cleaned name=C_Team::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cd260() { return g_ClientDesc_1418088C8; }

// @decomp va=0x1406cd860 symbol=ClientEnt_lea_global_6cd860 status=cleaned name=C_Team::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cd860() { return g_ClientDesc_14171FD00; }

// @decomp va=0x1406ce1f0 symbol=ClientEnt_get_u32_6ce1f0 status=cleaned name=C_Team::vfunc_88 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6ce1f0(u8* pThis) { return *(u32*)(pThis + 0xa14); }

// @decomp va=0x1406ce260 symbol=ClientEnt_get_u32_6ce260 status=cleaned name=C_Team::vfunc_227 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6ce260(u8* pThis) { return *(u32*)(pThis + 0xa30); }

// @decomp va=0x1406ce370 symbol=ClientEnt_lea_global_6ce370 status=cleaned name=C_HardPointEntity::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6ce370() { return g_ClientDesc_1422C6130; }

// @decomp va=0x1406cf260 symbol=ClientEnt_lea_global_6cf260 status=cleaned name=C_HardPointEntity::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cf260() { return g_ClientDesc_1417439C8; }

// @decomp va=0x1406cfce0 symbol=ClientEnt_get_u32_6cfce0 status=cleaned name=sub_1406cfce0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6cfce0(u8* pThis) { return *(u32*)(pThis + 0xa28); }

// @decomp va=0x1406cfd20 symbol=ClientEnt_lea_global_6cfd20 status=cleaned name=C_HardPointFrontierEntity::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cfd20() { return g_ClientDesc_141744E38; }

// @decomp va=0x1406cfe90 symbol=ClientEnt_dtor2_6cfe90 status=cleaned name=C_TEBaseBeam::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6cfe90(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 104);
    return pThis;
}

// @decomp va=0x1406cfed0 symbol=ClientEnt_lea_global_6cfed0 status=cleaned name=C_TEBaseBeam::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6cfed0() { return g_ClientDesc_141743E28; }

// @decomp va=0x1406d0650 symbol=ClientEnt_dtor2_6d0650 status=cleaned name=C_TEExplosion::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d0650(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 136);
    return pThis;
}

// @decomp va=0x1406d0aa0 symbol=ClientEnt_dtor2_6d0aa0 status=cleaned name=shared_vfunc_6d0aa0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d0aa0(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 112);
    return pThis;
}

// @decomp va=0x1406d0e00 symbol=ClientEnt_dtor2_6d0e00 status=cleaned name=C_TEBeamRingPoint::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d0e00(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 128);
    return pThis;
}

// @decomp va=0x1406d11e0 symbol=ClientEnt_dtor2_6d11e0 status=cleaned name=C_TEBeamSpline::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d11e0(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 240);
    return pThis;
}

// @decomp va=0x1406d1240 symbol=ClientEnt_dtor1_6d1240 status=cleaned name=ITempEnts::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_6d1240(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413F2178;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 8);
    return pThis;
}

// @decomp va=0x1406d1870 symbol=ClientEnt_dtor2_6d1870 status=cleaned name=C_TEEffectDispatch::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d1870(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 208);
    return pThis;
}

// @decomp va=0x1406d3680 symbol=ClientEnt_dtor2_6d3680 status=cleaned name=C_TEShatterSurface::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d3680(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 120);
    return pThis;
}

// @decomp va=0x1406d3ac0 symbol=ClientEnt_set_u32_6d3ac0 status=cleaned name=C_PhysPropClientside::vfunc_117 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_6d3ac0(u8* pThis, u32 v) { *(u32*)(pThis + 0x3e0) = v; }

// @decomp va=0x1406d6720 symbol=ClientEnt_lea_global_6d6720 status=cleaned name=C_TEParticleSystem::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d6720() { return g_ClientDesc_141808788; }

// @decomp va=0x1406d6cf0 symbol=ClientEnt_dtor2_6d6cf0 status=cleaned name=C_TEPhysicsProp::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d6cf0(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 96);
    return pThis;
}

// @decomp va=0x1406d6d80 symbol=ClientEnt_dtor2_6d6d80 status=cleaned name=C_TESoundDispatch::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor2_6d6d80(u8* pThis, u32 nFlags)
{
    *(void**)(pThis + 0x10) = &g_Vtable2_1413E8A00;
    *(void**)(pThis + 0x0) = &g_Vtable1_1413CB5F0;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 72);
    return pThis;
}

// @decomp va=0x1406d6ed0 symbol=ClientEnt_lea_global_6d6ed0 status=cleaned name=shared_vfunc_6d6ed0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d6ed0() { return g_ClientDesc_141808668; }

// @decomp va=0x1406d70a0 symbol=ClientEnt_lea_global_6d70a0 status=cleaned name=C_TriggerCylinderHeavy::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d70a0() { return g_ClientDesc_14171FE50; }

// @decomp va=0x1406d72d0 symbol=ClientEnt_get_u32_6d72d0 status=cleaned name=sub_1406d72d0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6d72d0(u8* pThis) { return *(u32*)(pThis + 0xaac); }

// @decomp va=0x1406d72f0 symbol=ClientEnt_get_f32_6d72f0 status=cleaned name=sub_1406d72f0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_6d72f0(u8* pThis) { return *(f32*)(pThis + 0xab8); }

// @decomp va=0x1406d7300 symbol=ClientEnt_get_f32_6d7300 status=cleaned name=sub_1406d7300 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_6d7300(u8* pThis) { return *(f32*)(pThis + 0xa98); }

// @decomp va=0x1406d7310 symbol=ClientEnt_set_u32_6d7310 status=cleaned name=sub_1406d7310 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_6d7310(u8* pThis, u32 v) { *(u32*)(pThis + 0xadc) = v; }

// @decomp va=0x1406d7320 symbol=ClientEnt_get_u32_6d7320 status=cleaned name=sub_1406d7320 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_6d7320(u8* pThis) { return *(u32*)(pThis + 0xadc); }

// @decomp va=0x1406d7330 symbol=ClientEnt_get_z8_6d7330 status=cleaned name=sub_1406d7330 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_6d7330(u8* pThis) { return *(u8*)(pThis + 0xae0); }

// @decomp va=0x1406d7880 symbol=ClientEnt_lea_global_6d7880 status=cleaned name=C_TriggerCylinderHeavy::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d7880() { return g_ClientDesc_1422CFC50; }

// @decomp va=0x1406d8b40 symbol=ClientEnt_lea_global_6d8b40 status=cleaned name=C_BaseVPhysicsTrigger::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d8b40() { return g_ClientDesc_141742868; }

// @decomp va=0x1406d8c80 symbol=ClientEnt_lea_global_6d8c80 status=cleaned name=C_TriggerNoGrapple::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d8c80() { return g_ClientDesc_141743068; }

// @decomp va=0x1406d8de0 symbol=ClientEnt_lea_global_6d8de0 status=cleaned name=C_TriggerNoZipline::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d8de0() { return g_ClientDesc_141808428; }

// @decomp va=0x1406d9b00 symbol=ClientEnt_lea_global_6d9b00 status=cleaned name=C_TriggerMultipleClientSide::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6d9b00() { return g_ClientDesc_1422D5120; }

// @decomp va=0x1406dc870 symbol=ClientEnt_lea_global_6dc870 status=cleaned name=C_TweakLight::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6dc870() { return g_ClientDesc_1422CAD90; }

// @decomp va=0x1406de7d0 symbol=ClientEnt_lea_member_6de7d0 status=cleaned name=C_PlayerVehicle::vfunc_226 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_6de7d0(u8* pThis) { return pThis + 0x1344; }

// @decomp va=0x1406de7e0 symbol=ClientEnt_lea_global_6de7e0 status=cleaned name=C_PlayerVehicle::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6de7e0() { return g_ClientDesc_141747238; }

// @decomp va=0x1406dfaa0 symbol=ClientEnt_lea_global_6dfaa0 status=cleaned name=C_PlayerVehicle::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6dfaa0() { return g_ClientDesc_14171FE90; }

// @decomp va=0x1406dfab0 symbol=ClientEnt_lea_global_6dfab0 status=cleaned name=C_PlayerVehicle::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6dfab0() { return g_ClientDesc_1422D7400; }

// @decomp va=0x1406e0610 symbol=ClientEnt_lea_global_6e0610 status=cleaned name=C_PlayerVehicle::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e0610() { return g_ClientDesc_14171FDB0; }

// @decomp va=0x1406e16d0 symbol=ClientEnt_lea_global_6e16d0 status=cleaned name=C_VGuiScreen::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e16d0() { return g_ClientDesc_141808D08; }

// @decomp va=0x1406e1b70 symbol=ClientEnt_lea_global_6e1b70 status=cleaned name=C_VGuiScreen::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e1b70() { return g_ClientDesc_1422D7C90; }

// @decomp va=0x1406e43d0 symbol=ClientEnt_bit_get_6e43d0 status=cleaned name=C_VGuiScreen::vfunc_99 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_6e43d0(u8* pThis)
{
    return (*(u32*)(pThis + 0xa34) >> 3) & 1;
}

// @decomp va=0x1406e5380 symbol=ClientEnt_lea_global_6e5380 status=cleaned name=C_WaterLODControl::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e5380() { return g_ClientDesc_141747198; }

// @decomp va=0x1406e5a70 symbol=ClientEnt_lea_global_6e5a70 status=cleaned name=C_EntityLinkPage::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e5a70() { return g_ClientDesc_141807FE8; }

// @decomp va=0x1406e6220 symbol=ClientEnt_lea_global_6e6220 status=cleaned name=C_World::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e6220() { return g_ClientDesc_141808BC8; }

// @decomp va=0x1406e7140 symbol=ClientEnt_lea_global_6e7140 status=cleaned name=MapSettingsReseter::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6e7140() { return g_ClientDesc_1414043B0; }

// @decomp va=0x1406e7180 symbol=ClientEnt_dtor1_6e7180 status=cleaned name=IMaterialProxyDict::vfunc_1 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_6e7180(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_141401200;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 8);
    return pThis;
}

// @decomp va=0x1406e7280 symbol=ClientEnt_dtor1_6e7280 status=cleaned name=shared_vfunc_6e7280 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_6e7280(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 24);
    return pThis;
}

// @decomp va=0x1406f0d20 symbol=ClientEnt_set_ptr_6f0d20 status=cleaned name=CHudElement::SetHud subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_ptr_6f0d20(u8* pThis, void* v) { *(void**)(pThis + 0x48) = v; }

// @decomp va=0x1406f0d30 symbol=ClientEnt_set_u8_6f0d30 status=cleaned name=CHudElement::SetActive subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_6f0d30(u8* pThis, u8 v) { *(u8*)(pThis + 0x8) = v; }

// @decomp va=0x1406f2310 symbol=ClientEnt_vgui_find_6f2310 status=cleaned name=CBaseHudChat::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_6f2310()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CBaseHudChat");
}

// @decomp va=0x1406f23a0 symbol=ClientEnt_lea_global_6f23a0 status=cleaned name=sub_1406f23a0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6f23a0() { return g_ClientDesc_141405020; }

// @decomp va=0x1406f4e20 symbol=ClientEnt_vgui_find_6f4e20 status=cleaned name=CHudCloseCaption::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_6f4e20()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHudCloseCaption");
}

// @decomp va=0x1406f4eb0 symbol=ClientEnt_lea_global_6f4eb0 status=cleaned name=sub_1406f4eb0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6f4eb0() { return g_ClientDesc_1413ABF98; }

// @decomp va=0x1406f5250 symbol=ClientEnt_vgui_find_6f5250 status=cleaned name=HudCloseCaptionSPPositioningProxy::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_6f5250()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "HudCloseCaptionSPPositioningProxy");
}

// @decomp va=0x1406f52e0 symbol=ClientEnt_lea_global_6f52e0 status=cleaned name=sub_1406f52e0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6f52e0() { return g_ClientDesc_141405AA8; }

// @decomp va=0x1406f55e0 symbol=ClientEnt_vgui_find_6f55e0 status=cleaned name=HudCloseCaptionMPPositioningProxy::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_6f55e0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "HudCloseCaptionMPPositioningProxy");
}

// @decomp va=0x1406f5670 symbol=ClientEnt_lea_global_6f5670 status=cleaned name=sub_1406f5670 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6f5670() { return g_ClientDesc_141405A80; }

// @decomp va=0x1406fa4d0 symbol=ClientEnt_vgui_find_6fa4d0 status=cleaned name=CHudSubtitles::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_6fa4d0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHudSubtitles");
}

// @decomp va=0x1406fa560 symbol=ClientEnt_lea_global_6fa560 status=cleaned name=sub_1406fa560 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_6fa560() { return g_ClientDesc_1414064D8; }

// @decomp va=0x140707130 symbol=ClientEnt_dtor1_707130 status=cleaned name=shared_vfunc_707130 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_707130(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 56);
    return pThis;
}

// @decomp va=0x1407074e0 symbol=ClientEnt_dtor1_7074e0 status=cleaned name=shared_vfunc_7074e0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_7074e0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 48);
    return pThis;
}

// @decomp va=0x140707e00 symbol=ClientEnt_dtor1_707e00 status=cleaned name=CClampProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_707e00(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 96);
    return pThis;
}

// @decomp va=0x140708040 symbol=ClientEnt_dtor1_708040 status=cleaned name=CSineProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_708040(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 128);
    return pThis;
}

// @decomp va=0x1407085a0 symbol=ClientEnt_dtor1_7085a0 status=cleaned name=shared_vfunc_7085a0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_7085a0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 80);
    return pThis;
}

// @decomp va=0x140708c00 symbol=ClientEnt_dtor1_708c00 status=cleaned name=CExponentialProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_708c00(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 144);
    return pThis;
}

// @decomp va=0x140709090 symbol=ClientEnt_dtor1_709090 status=cleaned name=CLessOrEqualProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_709090(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 64);
    return pThis;
}

// @decomp va=0x140715c20 symbol=ClientEnt_get_z16_715c20 status=cleaned name=shared_vfunc_715c20 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z16_715c20(u8* pThis) { return *(u16*)(pThis + 0x8); }

// @decomp va=0x140715cb0 symbol=ClientEnt_dtor1_715cb0 status=cleaned name=ILegacyParticleEffect::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_715cb0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_141426CB8;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 8);
    return pThis;
}

// @decomp va=0x140715ce0 symbol=ClientEnt_lea_global_715ce0 status=cleaned name=CLegacyParticleEffectBinding::vfunc_45 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_715ce0() { return g_ClientDesc_141408200; }

// @decomp va=0x1407161a0 symbol=ClientEnt_lea_global_7161a0 status=cleaned name=CParticleEffect::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_7161a0() { return g_ClientDesc_167215070; }

// @decomp va=0x140716230 symbol=ClientEnt_lea_member_716230 status=cleaned name=CParticleEffect::vfunc_2 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_716230(u8* pThis) { return pThis + 0x44; }

// @decomp va=0x140723e00 symbol=ClientEnt_vgui_find_723e00 status=cleaned name=CHudMenu::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_723e00()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHudMenu");
}

// @decomp va=0x140725750 symbol=ClientEnt_vgui_find_725750 status=cleaned name=CHudMessage::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_725750()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHudMessage");
}

// @decomp va=0x1407257e0 symbol=ClientEnt_lea_global_7257e0 status=cleaned name=sub_1407257e0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_7257e0() { return g_ClientDesc_1414099E0; }

// @decomp va=0x140728850 symbol=ClientEnt_lea_global_728850 status=cleaned name=CModelRenderSystem::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_728850() { return g_ClientDesc_141409B10; }

// @decomp va=0x14072ccc0 symbol=ClientEnt_bit_get_72ccc0 status=cleaned name=CLegacyParticleEffectBinding::vfunc_4 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_72ccc0(u8* pThis)
{
    return (*(u32*)(pThis + 0xa0) >> 8) & 1;
}

// @decomp va=0x140734a70 symbol=ClientEnt_set_u8_734a70 status=cleaned name=CViewRender::vfunc_31 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_734a70(u8* pThis, u8 v) { *(u8*)(pThis + 0x1a9414) = v; }

// @decomp va=0x140736ae0 symbol=ClientEnt_lea_member_736ae0 status=cleaned name=CLegacyParticleEffect::vfunc_7 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_736ae0(u8* pThis) { return pThis + 0x140; }

// @decomp va=0x1407387e0 symbol=ClientEnt_set_f32_7387e0 status=cleaned name=C_PhysPropClientside::vfunc_7 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_7387e0(u8* pThis, f32 v) { *(f32*)(pThis + 0x7c) = v; }

// @decomp va=0x1407387f0 symbol=ClientEnt_get_f32_7387f0 status=cleaned name=C_PhysPropClientside::vfunc_9 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_7387f0(u8* pThis) { return *(f32*)(pThis + 0x7c); }

// @decomp va=0x140738800 symbol=ClientEnt_get_f32_738800 status=cleaned name=C_PhysPropClientside::vfunc_10 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_738800(u8* pThis) { return *(f32*)(pThis + 0x78); }

// @decomp va=0x140738810 symbol=ClientEnt_set_u32_738810 status=cleaned name=C_PhysPropClientside::vfunc_15 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_738810(u8* pThis, u32 v) { *(u32*)(pThis + 0x58) = v; }

// @decomp va=0x140738820 symbol=ClientEnt_set_u32_738820 status=cleaned name=C_PhysPropClientside::vfunc_17 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_738820(u8* pThis, u32 v) { *(u32*)(pThis + 0x5c) = v; }

// @decomp va=0x140738830 symbol=ClientEnt_set_u32_738830 status=cleaned name=C_PhysPropClientside::vfunc_19 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_738830(u8* pThis, u32 v) { *(u32*)(pThis + 0x60) = v; }

// @decomp va=0x140738870 symbol=ClientEnt_set_ptr_738870 status=cleaned name=C_PhysPropClientside::vfunc_29 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_ptr_738870(u8* pThis, void* v) { *(void**)(pThis + 0x68) = v; }

// @decomp va=0x14073a650 symbol=ClientEnt_dtor1_73a650 status=cleaned name=CTickCounterAtlasFramesProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_73a650(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 152);
    return pThis;
}

// @decomp va=0x14073bd50 symbol=ClientEnt_dtor1_73bd50 status=cleaned name=CScriptModifyProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_73bd50(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 296);
    return pThis;
}

// @decomp va=0x14073d1e0 symbol=ClientEnt_dtor1_73d1e0 status=cleaned name=HoloSightOffsetProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_73d1e0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 304);
    return pThis;
}

// @decomp va=0x14073de00 symbol=ClientEnt_dtor1_73de00 status=cleaned name=CPupilProxy::vfunc_5 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_73de00(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_1413E7598;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 72);
    return pThis;
}

// @decomp va=0x140746470 symbol=ClientEnt_vgui_find_746470 status=cleaned name=CSubtitlePanel::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_746470()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CSubtitlePanel");
}

// @decomp va=0x140746500 symbol=ClientEnt_lea_global_746500 status=cleaned name=sub_140746500 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_746500() { return g_ClientDesc_14140C950; }

// @decomp va=0x140747b10 symbol=ClientEnt_vgui_find_747b10 status=cleaned name=CHudTrain::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_747b10()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHudTrain");
}

// @decomp va=0x140747ba0 symbol=ClientEnt_lea_global_747ba0 status=cleaned name=sub_140747ba0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_747ba0() { return g_ClientDesc_14140C890; }

// @decomp va=0x140748900 symbol=ClientEnt_set_u32_748900 status=cleaned name=BitmapImage::SetColor subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_748900(u8* pThis, u32 v) { *(u32*)(pThis + 0x24) = v; }

// @decomp va=0x140748d20 symbol=ClientEnt_lea_global_748d20 status=cleaned name=sub_140748d20 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_748d20() { return g_ClientDesc_14140CA20; }

// @decomp va=0x140749a50 symbol=ClientEnt_lea_global_749a50 status=cleaned name=sub_140749a50 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_749a50() { return g_ClientDesc_14140CA50; }

// @decomp va=0x14074bfb0 symbol=ClientEnt_lea_global_74bfb0 status=cleaned name=CViewportClientSystem::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_74bfb0() { return g_ClientDesc_14140CFA8; }

// @decomp va=0x140750430 symbol=ClientEnt_vgui_find_750430 status=cleaned name=VideoPanel::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_750430()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "VideoPanel");
}

// @decomp va=0x1407504c0 symbol=ClientEnt_lea_global_7504c0 status=cleaned name=sub_1407504c0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_7504c0() { return g_ClientDesc_14140D3D8; }

// @decomp va=0x14075dc70 symbol=ClientEnt_set_f32_75dc70 status=cleaned name=CViewRender::vfunc_19 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_75dc70(u8* pThis, f32 v) { *(f32*)(pThis + 0x1a9408) = v; }

// @decomp va=0x14075dc80 symbol=ClientEnt_set_f32_75dc80 status=cleaned name=CViewRender::vfunc_20 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_75dc80(u8* pThis, f32 v) { *(f32*)(pThis + 0x1a940c) = v; }

// @decomp va=0x140769100 symbol=ClientEnt_lea_global_769100 status=cleaned name=Beam_t::vfunc_45 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_769100() { return g_ClientDesc_14140F270; }

// @decomp va=0x140781e60 symbol=ClientEnt_lea_global_781e60 status=cleaned name=CVScriptGameSystem::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_781e60() { return g_ClientDesc_141419410; }

// @decomp va=0x140788d20 symbol=ClientEnt_null_tail_788d20 status=cleaned name=sub_140788d20 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788d20()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409A1370(p);
}

// @decomp va=0x140788d40 symbol=ClientEnt_null_tail_788d40 status=cleaned name=sub_140788d40 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788d40()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409A18B0(p);
}

// @decomp va=0x140788f10 symbol=ClientEnt_null_tail_788f10 status=cleaned name=sub_140788f10 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788f10()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409ADC20(p);
}

// @decomp va=0x140788f30 symbol=ClientEnt_null_tail_788f30 status=cleaned name=sub_140788f30 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788f30()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409ACE00(p);
}

// @decomp va=0x140788f50 symbol=ClientEnt_null_tail_788f50 status=cleaned name=sub_140788f50 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788f50()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409AEA80(p);
}

// @decomp va=0x140788ff0 symbol=ClientEnt_null_tail_788ff0 status=cleaned name=sub_140788ff0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_null_tail_788ff0()
{
    void* p = Client_GetSubObj_1407861B0();
    if (p)
        Client_ActionSubObj_1409AD2F0(p);
}

// @decomp va=0x1407be5e0 symbol=ClientEnt_lea_global_7be5e0 status=cleaned name=C_GameRules::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_7be5e0() { return g_ClientDesc_141431E60; }

// @decomp va=0x1407be5f0 symbol=ClientEnt_dtor1_7be5f0 status=cleaned name=shared_vfunc_7be5f0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_7be5f0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_14132A030;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 56);
    return pThis;
}

// @decomp va=0x1408019e0 symbol=ClientEnt_lea_global_8019e0 status=cleaned name=C_EntityBlocker::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8019e0() { return g_ClientDesc_141843738; }

// @decomp va=0x1408026d0 symbol=ClientEnt_lea_global_8026d0 status=cleaned name=C_EnvWindShared::GetDataDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8026d0() { return g_ClientDesc_1417227B0; }

// @decomp va=0x14082ad70 symbol=ClientEnt_lea_global_82ad70 status=cleaned name=C_GameRulesProxy::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_82ad70() { return g_ClientDesc_14186FEB8; }

// @decomp va=0x1408392d0 symbol=ClientEnt_lea_global_8392d0 status=cleaned name=C_GameStringPool::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8392d0() { return g_ClientDesc_141444890; }

// @decomp va=0x1408395d0 symbol=ClientEnt_lea_global_8395d0 status=cleaned name=C_GameTimescale::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8395d0() { return g_ClientDesc_141444670; }

// @decomp va=0x140839e90 symbol=ClientEnt_lea_global_839e90 status=cleaned name=C_GlobalNonRewinding::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_839e90() { return g_ClientDesc_141842F98; }

// @decomp va=0x14083a510 symbol=ClientEnt_lea_global_83a510 status=cleaned name=C_GlobalNonRewinding::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_83a510() { return g_ClientDesc_141722980; }

// @decomp va=0x14083d330 symbol=ClientEnt_dtor1_83d330 status=cleaned name=C_ParticleSystemQuery::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_83d330(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_141324A78;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 224);
    return pThis;
}

// @decomp va=0x14084be40 symbol=ClientEnt_set_ptr_84be40 status=cleaned name=shared_vfunc_84be40 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_ptr_84be40(u8* pThis, void* v) { *(void**)(pThis + 0x28) = v; }

// @decomp va=0x14084c260 symbol=ClientEnt_lea_global_84c260 status=cleaned name=C_DataObjectAccessSystem::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_84c260() { return g_ClientDesc_141459710; }

// @decomp va=0x14084c5d0 symbol=ClientEnt_bit_get_84c5d0 status=cleaned name=shared_vfunc_84c5d0 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_84c5d0(u8* pThis)
{
    return (*(u32*)(pThis + 0x8bc) >> 1) & 1;
}

// @decomp va=0x14084cdf0 symbol=ClientEnt_ret_imm32_84cdf0 status=cleaned name=shared_vfunc_84cdf0 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_ret_imm32_84cdf0() { return 33571339; }

// @decomp va=0x14084f5c0 symbol=ClientEnt_dtor1_84f5c0 status=cleaned name=AvoidCrushTraceFilter_Client::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_84f5c0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_14132A030;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 64);
    return pThis;
}

// @decomp va=0x140853040 symbol=ClientEnt_lea_member_853040 status=cleaned name=C_PlayerDecoy::vfunc_226 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_853040(u8* pThis) { return pThis + 0x1350; }

// @decomp va=0x140853050 symbol=ClientEnt_lea_global_853050 status=cleaned name=C_PlayerDecoy::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_853050() { return g_ClientDesc_142327230; }

// @decomp va=0x1408530b0 symbol=ClientEnt_lea_global_8530b0 status=cleaned name=C_PlayerDecoy::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8530b0() { return g_ClientDesc_141876B38; }

// @decomp va=0x140853d80 symbol=ClientEnt_lea_global_853d80 status=cleaned name=C_PropData::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_853d80() { return g_ClientDesc_141459988; }

// @decomp va=0x140853da0 symbol=ClientEnt_lea_global_853da0 status=cleaned name=C_PrecacheRegister::Name subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_853da0() { return g_ClientDesc_141459998; }

// @decomp va=0x140853dc0 symbol=ClientEnt_lea_global_853dc0 status=cleaned name=C_KnockBack::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_853dc0() { return g_ClientDesc_141723560; }

// @decomp va=0x14085e880 symbol=ClientEnt_set_u8_85e880 status=cleaned name=sub_14085e880 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_85e880(u8* pThis, u8 v) { *(u8*)(pThis + 0x1c24) = v; }

// @decomp va=0x14085e890 symbol=ClientEnt_get_z8_85e890 status=cleaned name=sub_14085e890 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_85e890(u8* pThis) { return *(u8*)(pThis + 0x1c24); }

// @decomp va=0x14085e8a0 symbol=ClientEnt_set_u8_85e8a0 status=cleaned name=sub_14085e8a0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_85e8a0(u8* pThis, u8 v) { *(u8*)(pThis + 0x1c25) = v; }

// @decomp va=0x14085e8b0 symbol=ClientEnt_get_z8_85e8b0 status=cleaned name=sub_14085e8b0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_85e8b0(u8* pThis) { return *(u8*)(pThis + 0x1c25); }

// @decomp va=0x14085f360 symbol=ClientEnt_lea_member_85f360 status=cleaned name=sub_14085f360 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_85f360(u8* pThis) { return pThis + 0x2f04; }

// @decomp va=0x14085f3a0 symbol=ClientEnt_get_u32_85f3a0 status=cleaned name=sub_14085f3a0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_85f3a0(u8* pThis) { return *(u32*)(pThis + 0x219c); }

// @decomp va=0x140864740 symbol=ClientEnt_set_u8_864740 status=cleaned name=sub_140864740 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_864740(u8* pThis, u8 v) { *(u8*)(pThis + 0x2a69) = v; }

// @decomp va=0x1408647a0 symbol=ClientEnt_set_u8_8647a0 status=cleaned name=sub_1408647a0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_8647a0(u8* pThis, u8 v) { *(u8*)(pThis + 0x2a71) = v; }

// @decomp va=0x140866600 symbol=ClientEnt_get_z8_866600 status=cleaned name=sub_140866600 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_866600(u8* pThis) { return *(u8*)(pThis + 0x276d); }

// @decomp va=0x140867c60 symbol=ClientEnt_bit_get_867c60 status=cleaned name=sub_140867c60 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_867c60(u8* pThis)
{
    return (*(u32*)(pThis + 0x2cac) >> 15) & 1;
}

// @decomp va=0x140868390 symbol=ClientEnt_get_z8_868390 status=cleaned name=sub_140868390 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_868390(u8* pThis) { return *(u8*)(pThis + 0x2c7c); }

// @decomp va=0x1408686e0 symbol=ClientEnt_set_u8_8686e0 status=cleaned name=sub_1408686e0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_8686e0(u8* pThis, u8 v) { *(u8*)(pThis + 0x2c7d) = v; }

// @decomp va=0x140869380 symbol=ClientEnt_get_u32_869380 status=cleaned name=sub_140869380 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_869380(u8* pThis) { return *(u32*)(pThis + 0x2c90); }

// @decomp va=0x1408693c0 symbol=ClientEnt_get_u32_8693c0 status=cleaned name=sub_1408693c0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_8693c0(u8* pThis) { return *(u32*)(pThis + 0x1be4); }

// @decomp va=0x140869630 symbol=ClientEnt_get_z8_869630 status=cleaned name=sub_140869630 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_869630(u8* pThis) { return *(u8*)(pThis + 0x2635); }

// @decomp va=0x14086aea0 symbol=ClientEnt_get_f32_86aea0 status=cleaned name=sub_14086aea0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_86aea0(u8* pThis) { return *(f32*)(pThis + 0x3b28); }

// @decomp va=0x14086aeb0 symbol=ClientEnt_get_f32_86aeb0 status=cleaned name=sub_14086aeb0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_86aeb0(u8* pThis) { return *(f32*)(pThis + 0x3b48); }

// @decomp va=0x14086af80 symbol=ClientEnt_set_f32_86af80 status=cleaned name=sub_14086af80 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_86af80(u8* pThis, f32 v) { *(f32*)(pThis + 0x2864) = v; }

// @decomp va=0x14086af90 symbol=ClientEnt_set_f32_86af90 status=cleaned name=sub_14086af90 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_86af90(u8* pThis, f32 v) { *(f32*)(pThis + 0x2868) = v; }

// @decomp va=0x14086b8f0 symbol=ClientEnt_bit_get_86b8f0 status=cleaned name=sub_14086b8f0 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_86b8f0(u8* pThis)
{
    return (*(u32*)(pThis + 0x98) >> 8) & 1;
}

// @decomp va=0x14086b900 symbol=ClientEnt_get_u32_86b900 status=cleaned name=sub_14086b900 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_86b900(u8* pThis) { return *(u32*)(pThis + 0x316c); }

// @decomp va=0x14086b920 symbol=ClientEnt_get_u32_86b920 status=cleaned name=sub_14086b920 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_86b920(u8* pThis) { return *(u32*)(pThis + 0x3174); }

// @decomp va=0x14086b930 symbol=ClientEnt_get_u32_86b930 status=cleaned name=sub_14086b930 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_86b930(u8* pThis) { return *(u32*)(pThis + 0x3178); }

// @decomp va=0x14086b940 symbol=ClientEnt_get_z8_86b940 status=cleaned name=sub_14086b940 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_86b940(u8* pThis) { return *(u8*)(pThis + 0x3180); }

// @decomp va=0x14086b950 symbol=ClientEnt_get_f32_86b950 status=cleaned name=sub_14086b950 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_86b950(u8* pThis) { return *(f32*)(pThis + 0x1a5c); }

// @decomp va=0x14086b960 symbol=ClientEnt_get_f32_86b960 status=cleaned name=sub_14086b960 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_86b960(u8* pThis) { return *(f32*)(pThis + 0x1a60); }

// @decomp va=0x14086b970 symbol=ClientEnt_get_f32_86b970 status=cleaned name=sub_14086b970 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_86b970(u8* pThis) { return *(f32*)(pThis + 0x1a64); }

// @decomp va=0x14086d730 symbol=ClientEnt_lea_global_86d730 status=cleaned name=C_PlayerShared::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_86d730() { return g_ClientDesc_141722A80; }

// @decomp va=0x140870e90 symbol=ClientEnt_get_f32_870e90 status=cleaned name=sub_140870e90 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_870e90(u8* pThis) { return *(f32*)(pThis + 0x409c); }

// @decomp va=0x140870ea0 symbol=ClientEnt_get_f32_870ea0 status=cleaned name=sub_140870ea0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_870ea0(u8* pThis) { return *(f32*)(pThis + 0x40a0); }

// @decomp va=0x140870eb0 symbol=ClientEnt_get_f32_870eb0 status=cleaned name=sub_140870eb0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_870eb0(u8* pThis) { return *(f32*)(pThis + 0x40a4); }

// @decomp va=0x140870ec0 symbol=ClientEnt_get_f32_870ec0 status=cleaned name=sub_140870ec0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_870ec0(u8* pThis) { return *(f32*)(pThis + 0x40a8); }

// @decomp va=0x140871010 symbol=ClientEnt_get_f32_871010 status=cleaned name=sub_140871010 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_871010(u8* pThis) { return *(f32*)(pThis + 0x40ac); }

// @decomp va=0x140871020 symbol=ClientEnt_get_f32_871020 status=cleaned name=sub_140871020 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_871020(u8* pThis) { return *(f32*)(pThis + 0x40b0); }

// @decomp va=0x140871080 symbol=ClientEnt_get_z8_871080 status=cleaned name=sub_140871080 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_871080(u8* pThis) { return *(u8*)(pThis + 0x40c0); }

// @decomp va=0x140871350 symbol=ClientEnt_get_f32_871350 status=cleaned name=sub_140871350 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_871350(u8* pThis) { return *(f32*)(pThis + 0x40bc); }

// @decomp va=0x140871360 symbol=ClientEnt_get_f32_871360 status=cleaned name=sub_140871360 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_871360(u8* pThis) { return *(f32*)(pThis + 0x40b8); }

// @decomp va=0x140871760 symbol=ClientEnt_get_u32_871760 status=cleaned name=sub_140871760 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_871760(u8* pThis) { return *(u32*)(pThis + 0x2348); }

// @decomp va=0x140875b80 symbol=ClientEnt_bounds_int_875b80 status=cleaned name=sub_140875b80 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875b80(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xa08 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875bc0 symbol=ClientEnt_bounds_int_875bc0 status=cleaned name=sub_140875bc0 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875bc0(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xa3c + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875c00 symbol=ClientEnt_bounds_int_875c00 status=cleaned name=sub_140875c00 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875c00(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xa70 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875c40 symbol=ClientEnt_bounds_int_875c40 status=cleaned name=sub_140875c40 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875c40(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xaa4 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875c80 symbol=ClientEnt_bounds_int_875c80 status=cleaned name=sub_140875c80 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875c80(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xad8 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875cc0 symbol=ClientEnt_bounds_flt_875cc0 status=cleaned name=sub_140875cc0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_bounds_flt_875cc0(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(f32*)(pThis + 0xb0c + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0.0f;
}

// @decomp va=0x140875d00 symbol=ClientEnt_bounds_int_875d00 status=cleaned name=sub_140875d00 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_875d00(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(s32*)(pThis + 0xb40 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0;
}

// @decomp va=0x140875d40 symbol=ClientEnt_bounds_flt_875d40 status=cleaned name=sub_140875d40 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_bounds_flt_875d40(u8* pThis, s32 idx)
{
    if ((u32)idx <= 12u)
        return *(f32*)(pThis + 0xb74 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 13);
    return 0.0f;
}

// @decomp va=0x1408760c0 symbol=ClientEnt_lea_global_8760c0 status=cleaned name=C_PlayerTasklist::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8760c0() { return g_ClientDesc_141874AC8; }

// @decomp va=0x140878d10 symbol=ClientEnt_lea_global_878d10 status=cleaned name=C_PlayerTasklist::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_878d10() { return g_ClientDesc_142327830; }

// @decomp va=0x14087a570 symbol=ClientEnt_get_u32_87a570 status=cleaned name=sub_14087a570 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_87a570(u8* pThis) { return *(u32*)(pThis + 0xa00); }

// @decomp va=0x14087a580 symbol=ClientEnt_get_u32_87a580 status=cleaned name=sub_14087a580 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_87a580(u8* pThis) { return *(u32*)(pThis + 0xae8); }

// @decomp va=0x14087a590 symbol=ClientEnt_lea_member_87a590 status=cleaned name=sub_14087a590 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_87a590(u8* pThis) { return pThis + 0xaec; }

// @decomp va=0x14087a5a0 symbol=ClientEnt_get_u32_87a5a0 status=cleaned name=sub_14087a5a0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_87a5a0(u8* pThis) { return *(u32*)(pThis + 0xb0c); }

// @decomp va=0x14087a680 symbol=ClientEnt_bounds_flt_87a680 status=cleaned name=sub_14087a680 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_bounds_flt_87a680(u8* pThis, s32 idx)
{
    if ((u32)idx <= 7u)
        return *(f32*)(pThis + 0xa88 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 8);
    return 0.0f;
}

// @decomp va=0x14087a6c0 symbol=ClientEnt_bounds_int_87a6c0 status=cleaned name=sub_14087a6c0 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_bounds_int_87a6c0(u8* pThis, s32 idx)
{
    if ((u32)idx <= 7u)
        return *(s32*)(pThis + 0xaa8 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 8);
    return 0;
}

// @decomp va=0x14087a700 symbol=ClientEnt_bounds_flt_87a700 status=cleaned name=sub_14087a700 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_bounds_flt_87a700(u8* pThis, s32 idx)
{
    if ((u32)idx <= 7u)
        return *(f32*)(pThis + 0xac8 + (s64)idx * 4);
    Script_ReportBoundsErr_1408DDB70("Given index %d is not in range [0,%d).\n", idx, 8);
    return 0.0f;
}

// @decomp va=0x14087a740 symbol=ClientEnt_lea_member_87a740 status=cleaned name=sub_14087a740 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_member_87a740(u8* pThis) { return pThis + 0xb10; }

// @decomp va=0x14087aa10 symbol=ClientEnt_set_u8_87aa10 status=cleaned name=sub_14087aa10 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u8_87aa10(u8* pThis, u8 v) { *(u8*)(pThis + 0xcec) = v; }

// @decomp va=0x14087abc0 symbol=ClientEnt_set_f32_87abc0 status=cleaned name=sub_14087abc0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_87abc0(u8* pThis, f32 v) { *(f32*)(pThis + 0xcc4) = v; }

// @decomp va=0x14087abd0 symbol=ClientEnt_get_f32_87abd0 status=cleaned name=sub_14087abd0 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_87abd0(u8* pThis) { return *(f32*)(pThis + 0xcc4); }

// @decomp va=0x14087abe0 symbol=ClientEnt_set_u32_87abe0 status=cleaned name=sub_14087abe0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_87abe0(u8* pThis, u32 v) { *(u32*)(pThis + 0xcd0) = v; }

// @decomp va=0x14087abf0 symbol=ClientEnt_get_u32_87abf0 status=cleaned name=sub_14087abf0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_87abf0(u8* pThis) { return *(u32*)(pThis + 0xcd0); }

// @decomp va=0x14087ac00 symbol=ClientEnt_bit_get_87ac00 status=cleaned name=sub_14087ac00 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_87ac00(u8* pThis)
{
    return (*(u32*)(pThis + 0xccc) >> 4) & 1;
}

// @decomp va=0x14087ac50 symbol=ClientEnt_get_f32_87ac50 status=cleaned name=sub_14087ac50 subsys=client_entities
DECOMP_NOINLINE f32 ClientEnt_get_f32_87ac50(u8* pThis) { return *(f32*)(pThis + 0xcd8); }

// @decomp va=0x14087ace0 symbol=ClientEnt_get_u32_87ace0 status=cleaned name=sub_14087ace0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_87ace0(u8* pThis) { return *(u32*)(pThis + 0xaa8); }

// @decomp va=0x14087acf0 symbol=ClientEnt_set_f32_87acf0 status=cleaned name=sub_14087acf0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_f32_87acf0(u8* pThis, f32 v) { *(f32*)(pThis + 0xcc8) = v; }

// @decomp va=0x14087be10 symbol=ClientEnt_lea_global_87be10 status=cleaned name=C_PlayerWaypoint::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_87be10() { return g_ClientDesc_141873F78; }

// @decomp va=0x14087d9a0 symbol=ClientEnt_lea_global_87d9a0 status=cleaned name=C_PlayerWaypoint::vfunc_12 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_87d9a0() { return g_ClientDesc_141722E20; }

// @decomp va=0x14087d9b0 symbol=ClientEnt_lea_global_87d9b0 status=cleaned name=C_PlayerWaypoint::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_87d9b0() { return g_ClientDesc_1423204B0; }

// @decomp va=0x1408839d0 symbol=ClientEnt_set_u32_8839d0 status=cleaned name=sub_1408839d0 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_8839d0(u8* pThis, u32 v) { *(u32*)(pThis + 0x1308) = v; }

// @decomp va=0x1408839e0 symbol=ClientEnt_get_u32_8839e0 status=cleaned name=sub_1408839e0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_8839e0(u8* pThis) { return *(u32*)(pThis + 0x1308); }

// @decomp va=0x140883ee0 symbol=ClientEnt_dtor1_883ee0 status=cleaned name=FindLootNearBy_PartitionEnumerator::vfunc_0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_883ee0(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_141329A98;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 4136);
    return pThis;
}

// @decomp va=0x140884c90 symbol=ClientEnt_set_u32_884c90 status=cleaned name=sub_140884c90 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_884c90(u8* pThis, u32 v) { *(u32*)(pThis + 0x1314) = v; }

// @decomp va=0x140884ca0 symbol=ClientEnt_get_u32_884ca0 status=cleaned name=sub_140884ca0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_884ca0(u8* pThis) { return *(u32*)(pThis + 0x1314); }

// @decomp va=0x140884cb0 symbol=ClientEnt_get_u32_884cb0 status=cleaned name=sub_140884cb0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_884cb0(u8* pThis) { return *(u32*)(pThis + 0x1304); }

// @decomp va=0x140884cc0 symbol=ClientEnt_get_u32_884cc0 status=cleaned name=sub_140884cc0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_884cc0(u8* pThis) { return *(u32*)(pThis + 0x130c); }

// @decomp va=0x140885470 symbol=ClientEnt_lea_global_885470 status=cleaned name=C_RopeKeyframe::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_885470() { return g_ClientDesc_1418702F8; }

// @decomp va=0x1408865b0 symbol=ClientEnt_bit_get_8865b0 status=cleaned name=C_RopeKeyframe::vfunc_158 subsys=client_entities
DECOMP_NOINLINE bool ClientEnt_bit_get_8865b0(u8* pThis)
{
    return (*(u32*)(pThis + 0xb50) >> 10) & 1;
}

// @decomp va=0x1408869f0 symbol=ClientEnt_lea_global_8869f0 status=cleaned name=C_ScriptNetData::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8869f0() { return g_ClientDesc_141875308; }

// @decomp va=0x140886b70 symbol=ClientEnt_lea_global_886b70 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_886b70() { return g_ClientDesc_1418740B8; }

// @decomp va=0x1408871a0 symbol=ClientEnt_lea_global_8871a0 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8871a0() { return g_ClientDesc_141871918; }

// @decomp va=0x140887790 symbol=ClientEnt_lea_global_887790 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_887790() { return g_ClientDesc_141872458; }

// @decomp va=0x140887e30 symbol=ClientEnt_lea_global_887e30 status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_887e30() { return g_ClientDesc_141874158; }

// @decomp va=0x1408884c0 symbol=ClientEnt_lea_global_8884c0 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8884c0() { return g_ClientDesc_141870078; }

// @decomp va=0x14088acf0 symbol=ClientEnt_lea_global_88acf0 status=cleaned name=C_ScriptNetDataGlobal::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_88acf0() { return g_ClientDesc_141871878; }

// @decomp va=0x14088e290 symbol=ClientEnt_lea_global_88e290 status=cleaned name=C_ScriptMover::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_88e290() { return g_ClientDesc_141876958; }

// @decomp va=0x1408925f0 symbol=ClientEnt_lea_global_8925f0 status=cleaned name=C_ScriptMover::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8925f0() { return g_ClientDesc_14231FF90; }

// @decomp va=0x140893f00 symbol=ClientEnt_lea_global_893f00 status=cleaned name=ScriptMoverLightweight_Client::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_893f00() { return g_ClientDesc_141876638; }

// @decomp va=0x140895ad0 symbol=ClientEnt_lea_global_895ad0 status=cleaned name=DoorMover_Client::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_895ad0() { return g_ClientDesc_141870548; }

// @decomp va=0x140896770 symbol=ClientEnt_lea_global_896770 status=cleaned name=DoorMover_Client::vfunc_16 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_896770() { return g_ClientDesc_14232B680; }

// @decomp va=0x1408969c0 symbol=ClientEnt_get_u32_8969c0 status=cleaned name=sub_1408969c0 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_8969c0(u8* pThis) { return *(u32*)(pThis + 0x1540); }

// @decomp va=0x140897160 symbol=ClientEnt_lea_global_897160 status=cleaned name=C_ScriptMoverTrainNode::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_897160() { return g_ClientDesc_141870258; }

// @decomp va=0x1408985c0 symbol=ClientEnt_lea_global_8985c0 status=cleaned name=C_SequenceTransitionerLayer::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8985c0() { return g_ClientDesc_141722C00; }

// @decomp va=0x140898b00 symbol=ClientEnt_lea_global_898b00 status=cleaned name=C_SequenceTransitioner::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_898b00() { return g_ClientDesc_141722E60; }

// @decomp va=0x140899d80 symbol=ClientEnt_lea_global_899d80 status=cleaned name=shared_vfunc_899d80 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_899d80() { return g_ClientDesc_141722A00; }

// @decomp va=0x14089a540 symbol=ClientEnt_lea_global_89a540 status=cleaned name=C_Sprite::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_89a540() { return g_ClientDesc_1418714E8; }

// @decomp va=0x14089bae0 symbol=ClientEnt_lea_global_89bae0 status=cleaned name=C_SpriteOriented::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_89bae0() { return g_ClientDesc_141875158; }

// @decomp va=0x1408a09e0 symbol=ClientEnt_lea_global_8a09e0 status=cleaned name=C_StatusEffectPlugin::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8a09e0() { return g_ClientDesc_141874F78; }

// @decomp va=0x1408a3ce0 symbol=ClientEnt_lea_global_8a3ce0 status=cleaned name=C_TriggerCylinderHeavy::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8a3ce0() { return g_ClientDesc_141871E18; }

// @decomp va=0x1408a4620 symbol=ClientEnt_lea_global_8a4620 status=cleaned name=C_TriggerPointGravity::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8a4620() { return g_ClientDesc_141874C08; }

// @decomp va=0x1408a5570 symbol=ClientEnt_lea_global_8a5570 status=cleaned name=C_TriggerPlayerMovement::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8a5570() { return g_ClientDesc_1418766D8; }

// @decomp va=0x1408a5760 symbol=ClientEnt_lea_global_8a5760 status=cleaned name=C_TriggerSlip::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_8a5760() { return g_ClientDesc_141872958; }

// @decomp va=0x1408ae170 symbol=ClientEnt_dtor1_8ae170 status=cleaned name=shared_vfunc_8ae170 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_dtor1_8ae170(void* pThis, u32 nFlags)
{
    *(void**)pThis = &g_Vtable1_14132A030;
    if (nFlags & 1)
        OperatorDelete_14117FCF0(pThis, 48);
    return pThis;
}

// @decomp va=0x1408b0df0 symbol=ClientEnt_ret_imm32_8b0df0 status=cleaned name=shared_vfunc_8b0df0 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_ret_imm32_8b0df0() { return 33636363; }

// @decomp va=0x140903ba0 symbol=ClientEnt_lea_global_903ba0 status=cleaned name=CParticleProperty::GetDataDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_903ba0() { return g_ClientDesc_1417235E0; }

// @decomp va=0x140903bb0 symbol=ClientEnt_lea_global_903bb0 status=cleaned name=CParticleProperty::GetPredDescMap subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_903bb0() { return g_ClientDesc_141723620; }

// @decomp va=0x14090c9e0 symbol=ClientEnt_lea_global_90c9e0 status=cleaned name=C_BaseParticleEntity::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_90c9e0() { return g_ClientDesc_141876D08; }

// @decomp va=0x14090ca90 symbol=ClientEnt_lea_global_90ca90 status=cleaned name=C_BaseParticleEntity::vfunc_14 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_90ca90() { return g_ClientDesc_1417235A0; }

// @decomp va=0x14091d260 symbol=ClientEnt_ret_imm32_91d260 status=cleaned name=C_HealthKit::vfunc_145 subsys=client_entities
DECOMP_NOINLINE s32 ClientEnt_ret_imm32_91d260() { return 1178616379; }

// @decomp va=0x14091d270 symbol=ClientEnt_lea_global_91d270 status=cleaned name=C_HealthKit::vfunc_3 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_91d270() { return g_ClientDesc_141876E48; }

// @decomp va=0x14091d360 symbol=ClientEnt_lea_global_91d360 status=cleaned name=sub_14091d360 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_91d360() { return g_ClientDesc_142331230; }

// @decomp va=0x140922630 symbol=ClientEnt_lea_global_922630 status=cleaned name=sub_140922630 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_922630() { return g_ClientDesc_14147C548; }

// @decomp va=0x140923460 symbol=ClientEnt_lea_global_923460 status=cleaned name=sub_140923460 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_923460() { return g_ClientDesc_14147C510; }

// @decomp va=0x140923a00 symbol=ClientEnt_lea_global_923a00 status=cleaned name=sub_140923a00 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_923a00() { return g_ClientDesc_1423321E0; }

// @decomp va=0x140925390 symbol=ClientEnt_lea_global_925390 status=cleaned name=sub_140925390 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_925390() { return g_ClientDesc_14147C618; }

// @decomp va=0x140926800 symbol=ClientEnt_set_u32_926800 status=cleaned name=VControlsListPanel::vfunc_292 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_set_u32_926800(u8* pThis, u32 v) { *(u32*)(pThis + 0x3ac) = v; }

// @decomp va=0x140926810 symbol=ClientEnt_get_u32_926810 status=cleaned name=VControlsListPanel::vfunc_293 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_u32_926810(u8* pThis) { return *(u32*)(pThis + 0x3ac); }

// @decomp va=0x140926820 symbol=ClientEnt_get_z8_926820 status=cleaned name=VControlsListPanel::vfunc_291 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_926820(u8* pThis) { return *(u8*)(pThis + 0x3a8); }

// @decomp va=0x140926a80 symbol=ClientEnt_lea_global_926a80 status=cleaned name=sub_140926a80 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_926a80() { return g_ClientDesc_14147EF68; }

// @decomp va=0x140926b90 symbol=ClientEnt_lea_global_926b90 status=cleaned name=sub_140926b90 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_926b90() { return g_ClientDesc_14147EF58; }

// @decomp va=0x140926ce0 symbol=ClientEnt_lea_global_926ce0 status=cleaned name=sub_140926ce0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_926ce0() { return g_ClientDesc_14147EFF0; }

// @decomp va=0x140926e00 symbol=ClientEnt_lea_global_926e00 status=cleaned name=sub_140926e00 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_926e00() { return g_ClientDesc_14147EFB0; }

// @decomp va=0x140926f10 symbol=ClientEnt_lea_global_926f10 status=cleaned name=sub_140926f10 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_926f10() { return g_ClientDesc_14147EF98; }

// @decomp va=0x140927020 symbol=ClientEnt_lea_global_927020 status=cleaned name=sub_140927020 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_927020() { return g_ClientDesc_14147EFD8; }

// @decomp va=0x1409270a0 symbol=ClientEnt_vgui_find_9270a0 status=cleaned name=BaseModUI::FlyoutMenu::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_9270a0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "FlyoutMenu");
}

// @decomp va=0x140927130 symbol=ClientEnt_lea_global_927130 status=cleaned name=sub_140927130 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_927130() { return g_ClientDesc_14147F268; }

// @decomp va=0x140928a30 symbol=ClientEnt_get_z8_928a30 status=cleaned name=shared_vfunc_928a30 subsys=client_entities
DECOMP_NOINLINE u32 ClientEnt_get_z8_928a30(u8* pThis) { return *(u8*)(pThis + 0x3c8); }

// @decomp va=0x14092a300 symbol=ClientEnt_vgui_find_92a300 status=cleaned name=BaseModUI::LoadingProgress::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92a300()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "LoadingProgress");
}

// @decomp va=0x14092a390 symbol=ClientEnt_lea_global_92a390 status=cleaned name=sub_14092a390 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92a390() { return g_ClientDesc_14140D328; }

// @decomp va=0x14092da40 symbol=ClientEnt_vgui_find_92da40 status=cleaned name=CDatacenterListPanel::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92da40()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CDatacenterListPanel");
}

// @decomp va=0x14092dad0 symbol=ClientEnt_lea_global_92dad0 status=cleaned name=sub_14092dad0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92dad0() { return g_ClientDesc_14147F808; }

// @decomp va=0x14092e4d0 symbol=ClientEnt_vgui_find_92e4d0 status=cleaned name=GridButtonListPanel::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92e4d0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "GridButtonListPanel");
}

// @decomp va=0x14092e560 symbol=ClientEnt_lea_global_92e560 status=cleaned name=sub_14092e560 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92e560() { return g_ClientDesc_14147F630; }

// @decomp va=0x14092e5e0 symbol=ClientEnt_vgui_find_92e5e0 status=cleaned name=vgui::RuiScrollBar::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92e5e0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "RuiScrollBar");
}

// @decomp va=0x14092e670 symbol=ClientEnt_lea_global_92e670 status=cleaned name=sub_14092e670 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92e670() { return g_ClientDesc_14147F710; }

// @decomp va=0x14092e6f0 symbol=ClientEnt_vgui_find_92e6f0 status=cleaned name=RuiPanel::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92e6f0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "RuiPanel");
}

// @decomp va=0x14092e780 symbol=ClientEnt_lea_global_92e780 status=cleaned name=sub_14092e780 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92e780() { return g_ClientDesc_14147F740; }

// @decomp va=0x14092e800 symbol=ClientEnt_vgui_find_92e800 status=cleaned name=RuiButton::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92e800()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "RuiButton");
}

// @decomp va=0x14092e890 symbol=ClientEnt_lea_global_92e890 status=cleaned name=sub_14092e890 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92e890() { return g_ClientDesc_14147F730; }

// @decomp va=0x14092e960 symbol=ClientEnt_vgui_find_92e960 status=cleaned name=GridButton::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_92e960()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "GridButton");
}

// @decomp va=0x14092e9f0 symbol=ClientEnt_lea_global_92e9f0 status=cleaned name=sub_14092e9f0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_92e9f0() { return g_ClientDesc_14147F6C0; }

// @decomp va=0x140930a60 symbol=ClientEnt_vgui_find_930a60 status=cleaned name=CPlayerList::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_930a60()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CPlayerList");
}

// @decomp va=0x140930af0 symbol=ClientEnt_lea_global_930af0 status=cleaned name=sub_140930af0 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_930af0() { return g_ClientDesc_14147FAA8; }

// @decomp va=0x140930b70 symbol=ClientEnt_vgui_find_930b70 status=cleaned name=CCommunityList::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_930b70()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CCommunityList");
}

// @decomp va=0x140930c00 symbol=ClientEnt_lea_global_930c00 status=cleaned name=sub_140930c00 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_930c00() { return g_ClientDesc_14147FA58; }

// @decomp va=0x140930c80 symbol=ClientEnt_vgui_find_930c80 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_930c80()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CHorizontalCommunityChatRoomList");
}

// @decomp va=0x140930d10 symbol=ClientEnt_lea_global_930d10 status=cleaned name=sub_140930d10 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_930d10() { return g_ClientDesc_14147FA30; }

// @decomp va=0x1409311a0 symbol=ClientEnt_vgui_find_9311a0 status=cleaned name=PlayerListItem::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_9311a0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "PlayerListItem");
}

// @decomp va=0x140931230 symbol=ClientEnt_lea_global_931230 status=cleaned name=sub_140931230 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_931230() { return g_ClientDesc_14147F918; }

// @decomp va=0x14093a7e0 symbol=ClientEnt_vgui_find_93a7e0 status=cleaned name=BaseModUI::DropDownMenu::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_93a7e0()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "DropDownMenu");
}

// @decomp va=0x14093a870 symbol=ClientEnt_lea_global_93a870 status=cleaned name=sub_14093a870 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_93a870() { return g_ClientDesc_141480A90; }

// @decomp va=0x14093db70 symbol=ClientEnt_vgui_find_93db70 status=cleaned name=CFooterBitmapButton::vfunc_35 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_vgui_find_93db70()
{
    return VGui_FindPanel_140489AF0(VGui_GetPanelMgr_140489E10(), "CFooterBitmapButton");
}

// @decomp va=0x14093dc00 symbol=ClientEnt_lea_global_93dc00 status=cleaned name=sub_14093dc00 subsys=client_entities
DECOMP_NOINLINE void* ClientEnt_lea_global_93dc00() { return g_ClientDesc_1414809F8; }

}
