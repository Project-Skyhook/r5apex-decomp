// Server-side entity property accessors, factory metadata getters, and dispatch thunks.

#include "tier0/platform.h"

struct IVTableFwd_SEA
{
    virtual void* v0() = 0; virtual void* v1() = 0; virtual void* v2() = 0; virtual void* v3() = 0;
    virtual void* v4() = 0; virtual void* v5() = 0; virtual void* v6() = 0; virtual void* v7() = 0;
    virtual void* v8() = 0; virtual void* v9() = 0; virtual void* v10() = 0; virtual void* v11() = 0;
    virtual void* v12() = 0; virtual void* v13() = 0; virtual void* v14() = 0; virtual void* v15() = 0;
    virtual void* v16() = 0; virtual void* v17() = 0; virtual void* v18() = 0; virtual void* v19() = 0;
    virtual void* v20() = 0; virtual void* v21() = 0; virtual void* v22() = 0; virtual void* v23() = 0;
    virtual void* v24() = 0;
};

extern "C" u8 g_ServerStaticDesc_141331444[];
extern "C" u8 g_ServerStaticDesc_1414A37DC[];
extern "C" u8 g_ServerStaticDesc_1414E5C50[];
extern "C" u8 g_ServerStaticDesc_1415163D0[];
extern "C" u8 g_ServerStaticDesc_141577E68[];
extern "C" u8 g_ServerStaticDesc_141582888[];
extern "C" u8 g_ServerStaticDesc_1415828A0[];
extern "C" u8 g_ServerStaticDesc_141726320[];
extern "C" u8 g_ServerStaticDesc_141726370[];
extern "C" u8 g_ServerStaticDesc_141726430[];
extern "C" u8 g_ServerStaticDesc_141726470[];
extern "C" u8 g_ServerStaticDesc_1417264B0[];
extern "C" u8 g_ServerStaticDesc_141726530[];
extern "C" u8 g_ServerStaticDesc_1417265D0[];
extern "C" u8 g_ServerStaticDesc_141726650[];
extern "C" u8 g_ServerStaticDesc_1417266D0[];
extern "C" u8 g_ServerStaticDesc_1417267A0[];
extern "C" u8 g_ServerStaticDesc_141726800[];
extern "C" u8 g_ServerStaticDesc_141726840[];
extern "C" u8 g_ServerStaticDesc_1417268C0[];
extern "C" u8 g_ServerStaticDesc_141726BD0[];
extern "C" u8 g_ServerStaticDesc_141726C10[];
extern "C" u8 g_ServerStaticDesc_141726FB0[];
extern "C" u8 g_ServerStaticDesc_141726FF0[];
extern "C" u8 g_ServerStaticDesc_1417270F0[];
extern "C" u8 g_ServerStaticDesc_1417271B0[];
extern "C" u8 g_ServerStaticDesc_1417272E0[];
extern "C" u8 g_ServerStaticDesc_1417278A0[];
extern "C" u8 g_ServerStaticDesc_141727920[];
extern "C" u8 g_ServerStaticDesc_141727C60[];
extern "C" u8 g_ServerStaticDesc_141727D50[];
extern "C" u8 g_ServerStaticDesc_141727DD0[];
extern "C" u8 g_ServerStaticDesc_141727E10[];
extern "C" u8 g_ServerStaticDesc_141727E50[];
extern "C" u8 g_ServerStaticDesc_141727E90[];
extern "C" u8 g_ServerStaticDesc_141727F10[];
extern "C" u8 g_ServerStaticDesc_141727F50[];
extern "C" u8 g_ServerStaticDesc_141727F90[];
extern "C" u8 g_ServerStaticDesc_141727FD0[];
extern "C" u8 g_ServerStaticDesc_141728010[];
extern "C" u8 g_ServerStaticDesc_141728050[];
extern "C" u8 g_ServerStaticDesc_141728090[];
extern "C" u8 g_ServerStaticDesc_141728120[];
extern "C" u8 g_ServerStaticDesc_141728160[];
extern "C" u8 g_ServerStaticDesc_141728210[];
extern "C" u8 g_ServerStaticDesc_141728250[];
extern "C" u8 g_ServerStaticDesc_141728290[];
extern "C" u8 g_ServerStaticDesc_1417282D0[];
extern "C" u8 g_ServerStaticDesc_141728350[];
extern "C" u8 g_ServerStaticDesc_141728390[];
extern "C" u8 g_ServerStaticDesc_1417283D0[];
extern "C" u8 g_ServerStaticDesc_141728450[];
extern "C" u8 g_ServerStaticDesc_141728490[];
extern "C" u8 g_ServerStaticDesc_1417284D0[];
extern "C" u8 g_ServerStaticDesc_141728540[];
extern "C" u8 g_ServerStaticDesc_141728580[];
extern "C" u8 g_ServerStaticDesc_1417285C0[];
extern "C" u8 g_ServerStaticDesc_141728600[];
extern "C" u8 g_ServerStaticDesc_141728640[];
extern "C" u8 g_ServerStaticDesc_141728680[];
extern "C" u8 g_ServerStaticDesc_1417286C0[];
extern "C" u8 g_ServerStaticDesc_141728700[];
extern "C" u8 g_ServerStaticDesc_141728740[];
extern "C" u8 g_ServerStaticDesc_141728780[];
extern "C" u8 g_ServerStaticDesc_1417287C0[];
extern "C" u8 g_ServerStaticDesc_141728800[];
extern "C" u8 g_ServerStaticDesc_141728860[];
extern "C" u8 g_ServerStaticDesc_1417288F0[];
extern "C" u8 g_ServerStaticDesc_141728930[];
extern "C" u8 g_ServerStaticDesc_1417289F0[];
extern "C" u8 g_ServerStaticDesc_141728A30[];
extern "C" u8 g_ServerStaticDesc_141728A70[];
extern "C" u8 g_ServerStaticDesc_141728AD0[];
extern "C" u8 g_ServerStaticDesc_141728B10[];
extern "C" u8 g_ServerStaticDesc_141728B50[];
extern "C" u8 g_ServerStaticDesc_141728BD0[];
extern "C" u8 g_ServerStaticDesc_141728C10[];
extern "C" u8 g_ServerStaticDesc_141728CB0[];
extern "C" u8 g_ServerStaticDesc_141728CF0[];
extern "C" u8 g_ServerStaticDesc_141728D30[];
extern "C" u8 g_ServerStaticDesc_141728DB0[];
extern "C" u8 g_ServerStaticDesc_141728DF0[];
extern "C" u8 g_ServerStaticDesc_141728E30[];
extern "C" u8 g_ServerStaticDesc_141728EB0[];
extern "C" u8 g_ServerStaticDesc_141728EF0[];
extern "C" u8 g_ServerStaticDesc_141728FB0[];
extern "C" u8 g_ServerStaticDesc_141728FF0[];
extern "C" u8 g_ServerStaticDesc_141729AB0[];
extern "C" u8 g_ServerStaticDesc_141729AF0[];
extern "C" u8 g_ServerStaticDesc_141729B70[];
extern "C" u8 g_ServerStaticDesc_141729BF0[];
extern "C" u8 g_ServerStaticDesc_141729C30[];
extern "C" u8 g_ServerStaticDesc_141729C70[];
extern "C" u8 g_ServerStaticDesc_141729CF0[];
extern "C" u8 g_ServerStaticDesc_141729D30[];
extern "C" u8 g_ServerStaticDesc_141729D70[];
extern "C" u8 g_ServerStaticDesc_141729E30[];
extern "C" u8 g_ServerStaticDesc_141729E70[];
extern "C" u8 g_ServerStaticDesc_141729EB0[];
extern "C" u8 g_ServerStaticDesc_141729EF0[];
extern "C" u8 g_ServerStaticDesc_141729F30[];
extern "C" u8 g_ServerStaticDesc_141729F70[];
extern "C" u8 g_ServerStaticDesc_14172A090[];
extern "C" u8 g_ServerStaticDesc_14172A0D0[];
extern "C" u8 g_ServerStaticDesc_14172A110[];
extern "C" u8 g_ServerStaticDesc_14172A150[];
extern "C" u8 g_ServerStaticDesc_14172A190[];
extern "C" u8 g_ServerStaticDesc_14172A1D0[];
extern "C" u8 g_ServerStaticDesc_14172A2D0[];
extern "C" u8 g_ServerStaticDesc_14172A310[];
extern "C" u8 g_ServerStaticDesc_14172A350[];
extern "C" u8 g_ServerStaticDesc_14172A390[];
extern "C" u8 g_ServerStaticDesc_14172A3D0[];
extern "C" u8 g_ServerStaticDesc_14172A410[];
extern "C" u8 g_ServerStaticDesc_14172A450[];
extern "C" u8 g_ServerStaticDesc_14172A490[];
extern "C" u8 g_ServerStaticDesc_14172A4D0[];
extern "C" u8 g_ServerStaticDesc_14172A510[];
extern "C" u8 g_ServerStaticDesc_14172A550[];
extern "C" u8 g_ServerStaticDesc_14172A590[];
extern "C" u8 g_ServerStaticDesc_14172A610[];
extern "C" u8 g_ServerStaticDesc_14172A660[];
extern "C" u8 g_ServerStaticDesc_14172A6E0[];
extern "C" u8 g_ServerStaticDesc_14172A720[];
extern "C" u8 g_ServerStaticDesc_14172A760[];
extern "C" u8 g_ServerStaticDesc_14172A7A0[];
extern "C" u8 g_ServerStaticDesc_14172A7E0[];
extern "C" u8 g_ServerStaticDesc_14172A820[];
extern "C" u8 g_ServerStaticDesc_14172A8A0[];
extern "C" u8 g_ServerStaticDesc_14172A8E0[];
extern "C" u8 g_ServerStaticDesc_14172A920[];
extern "C" u8 g_ServerStaticDesc_14172A960[];
extern "C" u8 g_ServerStaticDesc_14172A9A0[];
extern "C" u8 g_ServerStaticDesc_14172AA80[];
extern "C" u8 g_ServerStaticDesc_14172AB40[];
extern "C" u8 g_ServerStaticDesc_14172AB80[];
extern "C" u8 g_ServerStaticDesc_14172ABC0[];
extern "C" u8 g_ServerStaticDesc_14172AC00[];
extern "C" u8 g_ServerStaticDesc_14172AC40[];
extern "C" u8 g_ServerStaticDesc_14172AC80[];
extern "C" u8 g_ServerStaticDesc_14172ACC0[];
extern "C" u8 g_ServerStaticDesc_14172AD00[];
extern "C" u8 g_ServerStaticDesc_14172AD80[];
extern "C" u8 g_ServerStaticDesc_14172AE00[];
extern "C" u8 g_ServerStaticDesc_14172AE40[];
extern "C" u8 g_ServerStaticDesc_14172AE80[];
extern "C" u8 g_ServerStaticDesc_14172BF20[];
extern "C" u8 g_ServerStaticDesc_141875588[];
extern "C" u8 g_ServerStaticDesc_142388610[];
extern "C" u8 g_ServerStaticDesc_1423887D0[];
extern "C" u8 g_ServerStaticDesc_14238DAA0[];
extern "C" u8 g_ServerStaticDesc_14238F310[];
extern "C" u8 g_ServerStaticDesc_142391D40[];
extern "C" u8 g_ServerStaticDesc_142393020[];
extern "C" u8 g_ServerStaticDesc_14239E530[];
extern "C" u8 g_ServerStaticDesc_14239EC10[];
extern "C" u8 g_ServerStaticDesc_1423A0248[];
extern "C" u8 g_ServerStaticDesc_1423A0F58[];
extern "C" u8 g_ServerStaticDesc_1423A29D0[];
extern "C" u8 g_ServerStaticDesc_1423A2C40[];
extern "C" u8 g_ServerStaticDesc_1423A2F40[];
extern "C" u8 g_ServerStaticDesc_1423A6590[];
extern "C" u8 g_ServerStaticDesc_1423C9A40[];
extern "C" u8 g_ServerStaticDesc_14241E530[];
extern "C" u8 g_ServerStaticDesc_14241ED20[];
extern "C" u8 g_ServerStaticDesc_14241EDA0[];
extern "C" u8 g_ServerStaticDesc_14241EE20[];
extern "C" u8 g_ServerStaticDesc_14241EEA0[];
extern "C" u8 g_ServerStaticDesc_14279F830[];
extern "C" u8 g_ServerStaticDesc_1427A6D60[];
extern "C" u8 g_ServerStaticDesc_1427A7800[];
extern "C" u8 g_ServerStaticDesc_1427B7AC0[];
extern "C" u8 g_ServerStaticDesc_1427BC280[];
extern "C" u8 g_ServerStaticDesc_1427BC300[];
extern "C" u8 g_ServerStaticDesc_1427BC380[];
extern "C" u8 g_ServerStaticDesc_1427BC400[];
extern "C" u8 g_ServerStaticDesc_1427BC480[];
extern "C" u8 g_ServerStaticDesc_1427BC500[];
extern "C" u8 g_ServerStaticDesc_1427BC580[];
extern "C" u8 g_ServerStaticDesc_1427BC600[];
extern "C" u8 g_ServerStaticDesc_1427BC680[];
extern "C" u8 g_ServerStaticDesc_1427BC700[];
extern "C" u8 g_ServerStaticDesc_1427BC780[];
extern "C" u8 g_ServerStaticDesc_1427BC800[];
extern "C" u8 g_ServerStaticDesc_142896E00[];
extern "C" u8 g_ServerStaticDesc_165789638[];
extern "C" u8 g_ServerStaticDesc_165789680[];
extern "C" u8 g_ServerStaticDesc_1657896A8[];
extern "C" u8 g_ServerStaticDesc_1657896F8[];
extern "C" u8 g_ServerStaticDesc_165789720[];
extern "C" u8 g_ServerStaticDesc_165789748[];
extern "C" u8 g_ServerStaticDesc_165C19800[];
extern "C" u8 g_ServerStaticDesc_165C19828[];
extern "C" u8 g_ServerStaticDesc_165C19850[];
extern "C" u8 g_ServerStaticDesc_165C198B8[];
extern "C" u8 g_ServerStaticDesc_165C198E0[];
extern "C" u8 g_ServerStaticDesc_165C19908[];
extern "C" u8 g_ServerStaticDesc_165C199A8[];
extern "C" u8 g_ServerStaticDesc_165C41BC8[];
extern "C" u8 g_ServerStaticDesc_165C41C98[];
extern "C" u8 g_ServerStaticDesc_165C41CC0[];
extern "C" u8 g_ServerStaticDesc_165C4A068[];
extern "C" u8 g_ServerStaticDesc_165C4D100[];
extern "C" u8 g_ServerStaticDesc_165C4D160[];
extern "C" u8 g_ServerStaticDesc_165C4D188[];
extern "C" u8 g_ServerStaticDesc_165C4EA40[];
extern "C" u8 g_ServerStaticDesc_165C4EAD0[];
extern "C" u8 g_ServerStaticDesc_165C4EE78[];
extern "C" u8 g_ServerStaticDesc_165C54CF0[];
extern "C" u8 g_ServerStaticDesc_165C54D38[];
extern "C" u8 g_ServerStaticDesc_165C54DA8[];
extern "C" u8 g_ServerStaticDesc_165C54DD8[];
extern "C" u8 g_ServerStaticDesc_165C54E20[];
extern "C" u8 g_ServerStaticDesc_165C54E48[];
extern "C" u8 g_ServerStaticDesc_165C556D8[];
extern "C" u8 g_ServerStaticDesc_165C55700[];
extern "C" u8 g_ServerStaticDesc_165C55728[];
extern "C" u8 g_ServerStaticDesc_165C557B8[];
extern "C" u8 g_ServerStaticDesc_165C557E0[];
extern "C" u8 g_ServerStaticDesc_165C558F8[];
extern "C" u8 g_ServerStaticDesc_165C55938[];
extern "C" u8 g_ServerStaticDesc_165C55960[];
extern "C" u8 g_ServerStaticDesc_165C55A48[];
extern "C" u8 g_ServerStaticDesc_165C55B68[];
extern "C" u8 g_ServerStaticDesc_165C561D0[];
extern "C" u8 g_ServerStaticDesc_165C561F8[];
extern "C" u8 g_ServerStaticDesc_165C56250[];
extern "C" u8 g_ServerStaticDesc_165C562F8[];
extern "C" u8 g_ServerStaticDesc_165C56380[];
extern "C" u8 g_ServerStaticDesc_165C563A8[];
extern "C" u8 g_ServerStaticDesc_165C563D0[];
extern "C" u8 g_ServerStaticDesc_165C56418[];
extern "C" u8 g_ServerStaticDesc_165C56480[];
extern "C" u8 g_ServerStaticDesc_165C568D8[];
extern "C" u8 g_ServerStaticDesc_165C56A20[];
extern "C" u8 g_ServerStaticDesc_165C56A48[];
extern "C" u8 g_ServerStaticDesc_165C56AA8[];
extern "C" u8 g_ServerStaticDesc_165D2CBC0[];
extern "C" u8 g_ServerStaticDesc_165D2CBE8[];
extern "C" u8 g_ServerStaticDesc_165D2CC90[];
extern "C" u8 g_ServerStaticDesc_165D2CCB8[];
extern "C" u8 g_ServerStaticDesc_165D2CCE0[];
extern "C" u8 g_ServerStaticDesc_165D2CD08[];
extern "C" u8 g_ServerStaticDesc_165D2CD30[];
extern "C" u8 g_ServerStaticDesc_165D2CD58[];
extern "C" u8 g_ServerStaticDesc_165D2CD80[];
extern "C" u8 g_ServerStaticDesc_165D2CDA8[];
extern "C" u8 g_ServerStaticDesc_165D2D058[];
extern "C" u8 g_ServerStaticDesc_165D2D0E8[];
extern "C" u8 g_ServerStaticDesc_165D2D110[];
extern "C" u8 g_ServerStaticDesc_165D2D180[];
extern "C" u8 g_ServerStaticDesc_165D2D1A8[];
extern "C" u8 g_ServerStaticDesc_165D2D210[];
extern "C" u8 g_ServerStaticDesc_165D2D248[];
extern "C" u8 g_ServerStaticDesc_165D2D278[];
extern "C" u8 g_ServerStaticDesc_165D2D2A0[];
extern "C" u8 g_ServerStaticDesc_165D2D398[];
extern "C" u8 g_ServerStaticDesc_165D2D3D8[];
extern "C" u8 g_ServerStaticDesc_165D2D400[];
extern "C" u8 g_ServerStaticDesc_165D2D430[];
extern "C" u8 g_ServerStaticDesc_165D2D458[];
extern "C" u8 g_ServerStaticDesc_165D2D498[];
extern "C" u8 g_ServerStaticDesc_165D2D4E8[];
extern "C" u8 g_ServerStaticDesc_165D2D580[];
extern "C" u8 g_ServerStaticDesc_165D2D5B0[];
extern "C" u8 g_ServerStaticDesc_165D2D5D8[];
extern "C" u8 g_ServerStaticDesc_165D2D638[];
extern "C" u8 g_ServerStaticDesc_165DAD6B0[];
extern "C" u8 g_ServerStaticDesc_165DAD6E8[];
extern "C" void* g_pServerGlobal_14D4E6F48;
extern "C" void* g_pServerGlobal_14D4EB6E0;
extern "C" u32 g_nServerGlobal_14D4EA6BC;
extern "C" u32 g_nServerGlobal_165C56478;
extern "C" u8 g_bServerGlobal_SEA;
extern "C" void* ServerEnt_Target1_140223880(void* a1);
extern "C" void* ServerEnt_Target1_140480600(void* a1);
extern "C" void* ServerEnt_Target1_140C1F380(void* a1);
extern "C" void* ServerEnt_Target1_140C24F80(void* a1);
extern "C" void* ServerEnt_Target1_140C38980(void* a1);
extern "C" void* ServerEnt_Target1_140C44F20(void* a1);
extern "C" void* ServerEnt_Target1_140C61770(void* a1);
extern "C" void* ServerEnt_Target1_140CE57B0(void* a1);
extern "C" void* ServerEnt_Target1_140CE5C70(void* a1);
extern "C" void* ServerEnt_Target1_140CF7B80(void* a1);
extern "C" void* ServerEnt_Target1_140CF9FD0(void* a1);
extern "C" void* ServerEnt_Target1_140CFC570(void* a1);
extern "C" void* ServerEnt_Target1_140D08E80(void* a1);
extern "C" void* ServerEnt_Target1_140D2D980(void* a1);
extern "C" void* ServerEnt_Target1_140D380F0(void* a1);
extern "C" void* ServerEnt_Target1_140D384F0(void* a1);
extern "C" void* ServerEnt_Target1_140D620B0(void* a1);
extern "C" void* ServerEnt_Target1_140D69780(void* a1);
extern "C" void* ServerEnt_Target1_140D8BAC0(void* a1);
extern "C" void* ServerEnt_Target1_140E04E70(void* a1);
extern "C" void* ServerEnt_Target1_140E1B3A0(void* a1);
extern "C" void* ServerEnt_Target1_140E26EE0(void* a1);
extern "C" void* ServerEnt_Target1_140E26F40(void* a1);
extern "C" void* ServerEnt_Target1_140E271F0(void* a1);
extern "C" void* ServerEnt_Target1_140E2E860(void* a1);
extern "C" void* ServerEnt_Target1_140E38EB0(void* a1);
extern "C" void* ServerEnt_Target1_140E5CF50(void* a1);
extern "C" void* ServerEnt_Target1_140ECA830(void* a1);
extern "C" void* ServerEnt_Target1_140EF9100(void* a1);
extern "C" void* ServerEnt_Target2_SEA(void* a1, u32 a2);
extern "C" void* ServerEnt_TargetU32_SEA(u32 a1);

// @decomp va=0x140c03cf0 symbol=ServerEnt_GetDesc_0x140c03cf0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c03cf0(void* self)
{
    return g_ServerStaticDesc_141726430;
}

// @decomp va=0x140c03d00 symbol=ServerEnt_GetDesc_0x140c03d00 status=cleaned name=CPlayerTasklist::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c03d00(void* self)
{
    return g_ServerStaticDesc_165C198B8;
}

// @decomp va=0x140c04e00 symbol=ServerEnt_GetDesc_0x140c04e00 status=cleaned name=CPlayerTasklist::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c04e00(void* self)
{
    return g_ServerStaticDesc_14238DAA0;
}

// @decomp va=0x140c081c0 symbol=ServerEnt_GetDesc_0x140c081c0 status=cleaned name=CPlayerWaypoint::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c081c0(void* self)
{
    return g_ServerStaticDesc_1417264B0;
}

// @decomp va=0x140c081d0 symbol=ServerEnt_GetDesc_0x140c081d0 status=cleaned name=CPlayerWaypoint::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c081d0(void* self)
{
    return g_ServerStaticDesc_165789680;
}

// @decomp va=0x140c094c0 symbol=ServerEnt_GetDesc_0x140c094c0 status=cleaned name=CPlayerWaypoint::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c094c0(void* self)
{
    return g_ServerStaticDesc_142391D40;
}

// @decomp va=0x140c0e3c0 symbol=ServerEnt_GetDesc_0x140c0e3c0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c0e3c0(void* self)
{
    return g_ServerStaticDesc_141726370;
}

// @decomp va=0x140c0fb30 symbol=ServerEnt_GetZExtField_0x140c0fb30 status=cleaned name=sub_140c0fb30 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140c0fb30(u8* self)
{
    return *(u8*)(self + (5157));
}

// @decomp va=0x140c110d0 symbol=ServerEnt_MemberVFunc_0x140c110d0 status=cleaned name=CEntitySaveUtils::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_MemberVFunc_0x140c110d0(u8* self)
{
    IVTableFwd_SEA* m = *(IVTableFwd_SEA**)(self + (8));
    return m->v6();
}

// @decomp va=0x140c11100 symbol=ServerEnt_GetDesc_0x140c11100 status=cleaned name=CEntitySaveRestoreBlockHandler::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c11100(void* self)
{
    return g_ServerStaticDesc_1414E5C50;
}

// @decomp va=0x140c132d0 symbol=ServerEnt_GetDesc_0x140c132d0 status=cleaned name=CRopeKeyframe::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c132d0(void* self)
{
    return g_ServerStaticDesc_1657896A8;
}

// @decomp va=0x140c15830 symbol=CScriptNetData_GetInt_0x140c15830 status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CScriptNetData_GetInt_0x140c15830(u8* self, s32 idx)
{
    return ((s32*)(self + 0xb60))[idx];
}

// @decomp va=0x140c15840 symbol=CScriptNetData_GetFloat_0x140c15840 status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_284 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CScriptNetData_GetFloat_0x140c15840(u8* self, s32 idx)
{
    return ((f32*)(self + 0xb80))[idx];
}

// @decomp va=0x140c15a00 symbol=ServerEnt_GetDesc_0x140c15a00 status=cleaned name=shared_vfunc_c15a00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c15a00(void* self)
{
    return g_ServerStaticDesc_141726650;
}

// @decomp va=0x140c15a10 symbol=ServerEnt_GetDesc_0x140c15a10 status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c15a10(void* self)
{
    return g_ServerStaticDesc_165789748;
}

// @decomp va=0x140c16110 symbol=CScriptNetData_GetInt_0x140c16110 status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CScriptNetData_GetInt_0x140c16110(u8* self, s32 idx)
{
    return ((s32*)(self + 0xb58))[idx];
}

// @decomp va=0x140c16120 symbol=CScriptNetData_GetFloat_0x140c16120 status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_284 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CScriptNetData_GetFloat_0x140c16120(u8* self, s32 idx)
{
    return ((f32*)(self + 0xb88))[idx];
}

// @decomp va=0x140c16290 symbol=ServerEnt_GetDesc_0x140c16290 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c16290(void* self)
{
    return g_ServerStaticDesc_141726530;
}

// @decomp va=0x140c162a0 symbol=ServerEnt_GetDesc_0x140c162a0 status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c162a0(void* self)
{
    return g_ServerStaticDesc_165C199A8;
}

// @decomp va=0x140c169f0 symbol=ServerEnt_GetDesc_0x140c169f0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c169f0(void* self)
{
    return g_ServerStaticDesc_141726BD0;
}

// @decomp va=0x140c16a00 symbol=ServerEnt_GetDesc_0x140c16a00 status=cleaned name=CScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c16a00(void* self)
{
    return g_ServerStaticDesc_165C19800;
}

// @decomp va=0x140c170f0 symbol=CScriptNetData_GetInt_0x140c170f0 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CScriptNetData_GetInt_0x140c170f0(u8* self, s32 idx)
{
    return ((s32*)(self + 0xb38))[idx];
}

// @decomp va=0x140c17100 symbol=CScriptNetData_GetFloat_0x140c17100 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_284 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CScriptNetData_GetFloat_0x140c17100(u8* self, s32 idx)
{
    return ((f32*)(self + 0xb40))[idx];
}

// @decomp va=0x140c17220 symbol=ServerEnt_GetDesc_0x140c17220 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c17220(void* self)
{
    return g_ServerStaticDesc_141726320;
}

// @decomp va=0x140c17230 symbol=ServerEnt_GetDesc_0x140c17230 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c17230(void* self)
{
    return g_ServerStaticDesc_165C198E0;
}

// @decomp va=0x140c17930 symbol=CScriptNetData_GetInt_0x140c17930 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CScriptNetData_GetInt_0x140c17930(u8* self, s32 idx)
{
    return ((s32*)(self + 0xb34))[idx];
}

// @decomp va=0x140c17940 symbol=CScriptNetData_GetFloat_0x140c17940 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_284 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CScriptNetData_GetFloat_0x140c17940(u8* self, s32 idx)
{
    return ((f32*)(self + 0xb38))[idx];
}

// @decomp va=0x140c17ab0 symbol=ServerEnt_GetDesc_0x140c17ab0 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c17ab0(void* self)
{
    return g_ServerStaticDesc_141726840;
}

// @decomp va=0x140c17ac0 symbol=ServerEnt_GetDesc_0x140c17ac0 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c17ac0(void* self)
{
    return g_ServerStaticDesc_165C4D160;
}

// @decomp va=0x140c197a0 symbol=ServerEnt_GetDesc_0x140c197a0 status=cleaned name=CScriptNetDataGlobal::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c197a0(void* self)
{
    return g_ServerStaticDesc_1657896F8;
}

// @decomp va=0x140c1c310 symbol=ServerEnt_GetDesc_0x140c1c310 status=cleaned name=CScriptMover::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c1c310(void* self)
{
    return g_ServerStaticDesc_1417266D0;
}

// @decomp va=0x140c1e9f0 symbol=ServerEnt_GetDesc_0x140c1e9f0 status=cleaned name=CScriptMover::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c1e9f0(void* self)
{
    return g_ServerStaticDesc_165789720;
}

// @decomp va=0x140c24d80 symbol=ServerEnt_CmpEq_0x140c24d80 status=cleaned name=sub_140c24d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ServerEnt_CmpEq_0x140c24d80(u8* self)
{
    return *(s32*)(self + (5340)) == 4;
}

// @decomp va=0x140c24f70 symbol=ServerEnt_TailThunk_0x140c24f70 status=cleaned name=sub_140c24f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140c24f70(void* a1)
{
    return ServerEnt_Target1_140C24F80(a1);
}

// @decomp va=0x140c27c80 symbol=ServerEnt_GetDesc_0x140c27c80 status=cleaned name=CScriptMover::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c27c80(void* self)
{
    return g_ServerStaticDesc_142388610;
}

// @decomp va=0x140c29510 symbol=ServerEnt_GetDesc_0x140c29510 status=cleaned name=ScriptMoverLightweight::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c29510(void* self)
{
    return g_ServerStaticDesc_1417265D0;
}

// @decomp va=0x140c297c0 symbol=ServerEnt_GetDesc_0x140c297c0 status=cleaned name=ScriptMoverLightweight::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c297c0(void* self)
{
    return g_ServerStaticDesc_165C41CC0;
}

// @decomp va=0x140c2b580 symbol=ServerEnt_GetDesc_0x140c2b580 status=cleaned name=ScriptMoverLightweight::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2b580(void* self)
{
    return g_ServerStaticDesc_1423887D0;
}

// @decomp va=0x140c2b840 symbol=ServerEnt_GetDesc_0x140c2b840 status=cleaned name=DoorMover::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2b840(void* self)
{
    return g_ServerStaticDesc_1417268C0;
}

// @decomp va=0x140c2b850 symbol=ServerEnt_GetDesc_0x140c2b850 status=cleaned name=DoorMover::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2b850(void* self)
{
    return g_ServerStaticDesc_165C19850;
}

// @decomp va=0x140c2c8c0 symbol=ServerEnt_GetDesc_0x140c2c8c0 status=cleaned name=DoorMover::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2c8c0(void* self)
{
    return g_ServerStaticDesc_14238F310;
}

// @decomp va=0x140c2d2b0 symbol=ServerEnt_GetIntField_0x140c2d2b0 status=cleaned name=sub_140c2d2b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140c2d2b0(u8* self)
{
    return *(u32*)(self + (5600));
}

// @decomp va=0x140c2d3e0 symbol=ServerEnt_TailThunk_0x140c2d3e0 status=cleaned name=ScriptMoverLightweight::vfunc_312 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140c2d3e0(void* a1)
{
    return ServerEnt_Target1_140C1F380(a1);
}

// @decomp va=0x140c2d3f0 symbol=ServerEnt_GetDesc_0x140c2d3f0 status=cleaned name=CScriptMoverTrainNode::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2d3f0(void* self)
{
    return g_ServerStaticDesc_165789638;
}

// @decomp va=0x140c2dbc0 symbol=ServerEnt_GetDesc_0x140c2dbc0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2dbc0(void* self)
{
    return g_ServerStaticDesc_141726470;
}

// @decomp va=0x140c2dbd0 symbol=ServerEnt_GetDesc_0x140c2dbd0 status=cleaned name=CScriptMoverTrainNode::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c2dbd0(void* self)
{
    return g_ServerStaticDesc_142393020;
}

// @decomp va=0x140c30690 symbol=ServerEnt_GetDesc_0x140c30690 status=cleaned name=shared_vfunc_c30690 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c30690(void* self)
{
    return g_ServerStaticDesc_141726800;
}

// @decomp va=0x140c30f60 symbol=ServerEnt_GetDesc_0x140c30f60 status=cleaned name=CSprite::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c30f60(void* self)
{
    return g_ServerStaticDesc_165C41C98;
}

// @decomp va=0x140c32870 symbol=ServerEnt_GetDesc_0x140c32870 status=cleaned name=CSpriteOriented::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c32870(void* self)
{
    return g_ServerStaticDesc_165C19828;
}

// @decomp va=0x140c37310 symbol=ServerEnt_GetDesc_0x140c37310 status=cleaned name=CStatusEffectPlugin::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c37310(void* self)
{
    return g_ServerStaticDesc_141726C10;
}

// @decomp va=0x140c37320 symbol=ServerEnt_GetDesc_0x140c37320 status=cleaned name=CStatusEffectPlugin::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c37320(void* self)
{
    return g_ServerStaticDesc_165C4D188;
}

// @decomp va=0x140c38c20 symbol=ServerEnt_TailThunk_0x140c38c20 status=cleaned name=sub_140c38c20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140c38c20(void* a1)
{
    return ServerEnt_Target1_140C38980(a1);
}

// @decomp va=0x140c39500 symbol=ServerEnt_GetDesc_0x140c39500 status=cleaned name=CTriggerCylinderHeavy::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c39500(void* self)
{
    return g_ServerStaticDesc_165C4D100;
}

// @decomp va=0x140c3a020 symbol=ServerEnt_GetDesc_0x140c3a020 status=cleaned name=CTriggerPointGravity::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c3a020(void* self)
{
    return g_ServerStaticDesc_165C19908;
}

// @decomp va=0x140c3aed0 symbol=ServerEnt_GetDesc_0x140c3aed0 status=cleaned name=CTriggerPlayerMovement::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c3aed0(void* self)
{
    return g_ServerStaticDesc_165C41BC8;
}

// @decomp va=0x140c3b020 symbol=ServerEnt_GetDesc_0x140c3b020 status=cleaned name=CTriggerSlip::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c3b020(void* self)
{
    return g_ServerStaticDesc_165C4A068;
}

// @decomp va=0x140c3b380 symbol=ServerEnt_GetDesc_0x140c3b380 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c3b380(void* self)
{
    return g_ServerStaticDesc_1417267A0;
}

// @decomp va=0x140c617d0 symbol=ServerEnt_TailThunk_0x140c617d0 status=cleaned name=sub_140c617d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140c617d0(void* a1)
{
    return ServerEnt_Target1_140C61770(a1);
}

// @decomp va=0x140c61dd0 symbol=ServerEnt_TailThunk_0x140c61dd0 status=cleaned name=sub_140c61dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140c61dd0(void* a1)
{
    return ServerEnt_Target1_140C44F20(a1);
}

// @decomp va=0x140c7aca0 symbol=ServerEnt_GetConst_0x140c7aca0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7aca0(void* self)
{
    return 0xd00u;
}

// @decomp va=0x140c7adb0 symbol=ServerEnt_GetConst_0x140c7adb0 status=cleaned name=shared_vfunc_c7adb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7adb0(void* self)
{
    return 0xb40u;
}

// @decomp va=0x140c7aea0 symbol=ServerEnt_GetConst_0x140c7aea0 status=cleaned name=shared_vfunc_c7aea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7aea0(void* self)
{
    return 0xb70u;
}

// @decomp va=0x140c7b010 symbol=ServerEnt_GetConst_0x140c7b010 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b010(void* self)
{
    return 0x1130u;
}

// @decomp va=0x140c7b0e0 symbol=ServerEnt_GetConst_0x140c7b0e0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b0e0(void* self)
{
    return 0x15f0u;
}

// @decomp va=0x140c7b1c0 symbol=ServerEnt_GetConst_0x140c7b1c0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b1c0(void* self)
{
    return 0x1620u;
}

// @decomp va=0x140c7b270 symbol=ServerEnt_GetConst_0x140c7b270 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b270(void* self)
{
    return 0x15e0u;
}

// @decomp va=0x140c7b320 symbol=ServerEnt_GetConst_0x140c7b320 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b320(void* self)
{
    return 0xc20u;
}

// @decomp va=0x140c7b7d0 symbol=ServerEnt_GetConst_0x140c7b7d0 status=cleaned name=shared_vfunc_c7b7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b7d0(void* self)
{
    return 0xb50u;
}

// @decomp va=0x140c7b8f0 symbol=ServerEnt_GetConst_0x140c7b8f0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b8f0(void* self)
{
    return 0xde0u;
}

// @decomp va=0x140c7b920 symbol=ServerEnt_GetConst_0x140c7b920 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7b920(void* self)
{
    return 0x1030u;
}

// @decomp va=0x140c7bb00 symbol=ServerEnt_GetConst_0x140c7bb00 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c7bb00(void* self)
{
    return 0x12f0u;
}

// @decomp va=0x140c8e470 symbol=ServerEnt_GetDesc_0x140c8e470 status=cleaned name=_Func_impl_no_alloc::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c8e470(void* self)
{
    return g_ServerStaticDesc_142896E00;
}

// @decomp va=0x140c941d0 symbol=ServerEnt_GetConst_0x140c941d0 status=cleaned name=CHealthKit::vfunc_186 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c941d0(void* self)
{
    return 0x640423bu;
}

// @decomp va=0x140c941e0 symbol=ServerEnt_GetDesc_0x140c941e0 status=cleaned name=CHealthKit::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c941e0(void* self)
{
    return g_ServerStaticDesc_165C4EA40;
}

// @decomp va=0x140c945e0 symbol=ServerEnt_GetDesc_0x140c945e0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c945e0(void* self)
{
    return g_ServerStaticDesc_141728CF0;
}

// @decomp va=0x140c945f0 symbol=ServerEnt_GetConst_0x140c945f0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c945f0(void* self)
{
    return 0x1260u;
}

// @decomp va=0x140c94810 symbol=ServerEnt_GetDesc_0x140c94810 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c94810(void* self)
{
    return g_ServerStaticDesc_141726FB0;
}

// @decomp va=0x140c95190 symbol=ServerEnt_GetDesc_0x140c95190 status=cleaned name=CEnvLight::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c95190(void* self)
{
    return g_ServerStaticDesc_141726FF0;
}

// @decomp va=0x140c955a0 symbol=ServerEnt_GetConst_0x140c955a0 status=cleaned name=shared_vfunc_c955a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140c955a0(void* self)
{
    return 0xb30u;
}

// @decomp va=0x140c96630 symbol=ServerEnt_GetDesc_0x140c96630 status=cleaned name=CAI_Path::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c96630(void* self)
{
    return g_ServerStaticDesc_1417278A0;
}

// @decomp va=0x140c97110 symbol=ServerEnt_GetDesc_0x140c97110 status=cleaned name=CAI_SaveRestoreBlockHandler::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140c97110(void* self)
{
    return g_ServerStaticDesc_1414A37DC;
}

// @decomp va=0x140ca06c0 symbol=ServerEnt_GetDesc_0x140ca06c0 status=cleaned name=CAI_Senses::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ca06c0(void* self)
{
    return g_ServerStaticDesc_1417271B0;
}

// @decomp va=0x140ca76d0 symbol=ServerEnt_GetDesc_0x140ca76d0 status=cleaned name=CAI_TacticalServices::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ca76d0(void* self)
{
    return g_ServerStaticDesc_1417272E0;
}

// @decomp va=0x140cb7700 symbol=ServerEnt_GetDesc_0x140cb7700 status=cleaned name=CAI_SkitNode::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cb7700(void* self)
{
    return g_ServerStaticDesc_14239E530;
}

// @decomp va=0x140cbcb70 symbol=ServerEnt_GetDesc_0x140cbcb70 status=cleaned name=CAI_SkitNode::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cbcb70(void* self)
{
    return g_ServerStaticDesc_141727DD0;
}

// @decomp va=0x140cbcd00 symbol=ServerEnt_GetDesc_0x140cbcd00 status=cleaned name=CAmbientGeneric::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cbcd00(void* self)
{
    return g_ServerStaticDesc_165C54DA8;
}

// @decomp va=0x140cbd170 symbol=ServerEnt_GetDesc_0x140cbd170 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cbd170(void* self)
{
    return g_ServerStaticDesc_141727D50;
}

// @decomp va=0x140cbd180 symbol=ServerEnt_GetDesc_0x140cbd180 status=cleaned name=CAmbientGeneric::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cbd180(void* self)
{
    return g_ServerStaticDesc_1423A2F40;
}

// @decomp va=0x140cbf810 symbol=ServerEnt_GetDesc_0x140cbf810 status=cleaned name=shared_vfunc_cbf810 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cbf810(void* self)
{
    return g_ServerStaticDesc_141727E50;
}

// @decomp va=0x140cc0670 symbol=ServerEnt_GetDesc_0x140cc0670 status=cleaned name=CBaseAnimating::NetworkVar_m_animRelativeData::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cc0670(void* self)
{
    return g_ServerStaticDesc_1417270F0;
}

// @decomp va=0x140cc0c80 symbol=ServerEnt_GetDesc_0x140cc0c80 status=cleaned name=CBaseAnimating::NetworkVar_m_predictedAnimEventData::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cc0c80(void* self)
{
    return g_ServerStaticDesc_141727C60;
}

// @decomp va=0x140cc0c90 symbol=ServerEnt_GetDesc_0x140cc0c90 status=cleaned name=shared_vfunc_cc0c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cc0c90(void* self)
{
    return g_ServerStaticDesc_165C4EE78;
}

// @decomp va=0x140cc20c0 symbol=ServerEnt_GetDesc_0x140cc20c0 status=cleaned name=shared_vfunc_cc20c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cc20c0(void* self)
{
    return g_ServerStaticDesc_1423A2C40;
}

// @decomp va=0x140cc5700 symbol=ServerEnt_GetZExtField_0x140cc5700 status=cleaned name=shared_vfunc_cc5700 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140cc5700(u8* self)
{
    return *(u8*)(self + (1176));
}

// @decomp va=0x140cc5a60 symbol=ServerEnt_GetFloatField_0x140cc5a60 status=cleaned name=shared_vfunc_cc5a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140cc5a60(u8* self)
{
    return *(f32*)(self + (2836));
}

// @decomp va=0x140cc9300 symbol=ServerEnt_SetByteField_0x140cc9300 status=cleaned name=sub_140cc9300 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetByteField_0x140cc9300(u8* self, u8 val)
{
    *(u8*)(self + (3768)) = val;
}

// @decomp va=0x140ccc330 symbol=ServerEnt_SetFloatField_0x140ccc330 status=cleaned name=sub_140ccc330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetFloatField_0x140ccc330(u8* self, f32 val)
{
    *(f32*)(self + (3552)) = val;
}

// @decomp va=0x140ccce80 symbol=ServerEnt_GetDesc_0x140ccce80 status=cleaned name=CBaseAnimatingOverlay::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ccce80(void* self)
{
    return g_ServerStaticDesc_141727E10;
}

// @decomp va=0x140ccce90 symbol=ServerEnt_GetDesc_0x140ccce90 status=cleaned name=CBaseAnimatingOverlay::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ccce90(void* self)
{
    return g_ServerStaticDesc_165C54D38;
}

// @decomp va=0x140ccf520 symbol=ServerEnt_GetDesc_0x140ccf520 status=cleaned name=CBaseCombatCharacter::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ccf520(void* self)
{
    return g_ServerStaticDesc_141727920;
}

// @decomp va=0x140ccf800 symbol=ServerEnt_GetDesc_0x140ccf800 status=cleaned name=CBaseCombatCharacter::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ccf800(void* self)
{
    return g_ServerStaticDesc_14239EC10;
}

// @decomp va=0x140cd27e0 symbol=ServerEnt_GetDesc_0x140cd27e0 status=cleaned name=CBaseCombatCharacter::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cd27e0(void* self)
{
    return g_ServerStaticDesc_165C4EAD0;
}

// @decomp va=0x140cd7b80 symbol=ServerEnt_SetByteField_0x140cd7b80 status=cleaned name=sub_140cd7b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetByteField_0x140cd7b80(u8* self, u8 val)
{
    *(u8*)(self + (5913)) = val;
}

// @decomp va=0x140cdc360 symbol=ServerEnt_GetDesc_0x140cdc360 status=cleaned name=shared_vfunc_cdc360 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cdc360(void* self)
{
    return g_ServerStaticDesc_141727E90;
}

// @decomp va=0x140ce1520 symbol=ServerEnt_GetDesc_0x140ce1520 status=cleaned name=shared_vfunc_ce1520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140ce1520(void* self)
{
    return g_ServerStaticDesc_165C54DD8;
}

// @decomp va=0x140cee460 symbol=ServerEnt_GetDesc_0x140cee460 status=cleaned name=shared_vfunc_cee460 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140cee460(void* self)
{
    return g_ServerStaticDesc_1423A29D0;
}

// @decomp va=0x140cfd3f0 symbol=ServerEnt_AdjThunk_0x140cfd3f0 status=cleaned name=CModelPrecacheSystem::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_AdjThunk_0x140cfd3f0(u8* self)
{
    return ServerEnt_Target1_140223880(self + (24));
}

// @decomp va=0x140d08f60 symbol=ServerEnt_TailThunk_0x140d08f60 status=cleaned name=sub_140d08f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d08f60(void* a1)
{
    return ServerEnt_Target1_140D08E80(a1);
}

// @decomp va=0x140d0ac30 symbol=ServerEnt_SetByteField_0x140d0ac30 status=cleaned name=sub_140d0ac30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetByteField_0x140d0ac30(u8* self, u8 val)
{
    *(u8*)(self + (1594)) = val;
}

// @decomp va=0x140d0c550 symbol=ServerEnt_GetDesc_0x140d0c550 status=cleaned name=CBaseTempEntity::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d0c550(void* self)
{
    return g_ServerStaticDesc_165C54CF0;
}

// @decomp va=0x140d0fe70 symbol=ServerEnt_GetConst_0x140d0fe70 status=cleaned name=shared_vfunc_d0fe70 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d0fe70(void* self)
{
    return 0x11f0u;
}

// @decomp va=0x140d0ff40 symbol=ServerEnt_GetConst_0x140d0ff40 status=cleaned name=shared_vfunc_d0ff40 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d0ff40(void* self)
{
    return 0xb20u;
}

// @decomp va=0x140d2a7b0 symbol=ServerEnt_GetZExtField_0x140d2a7b0 status=cleaned name=shared_vfunc_d2a7b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140d2a7b0(u8* self)
{
    return *(u8*)(self + (25772));
}

// @decomp va=0x140d2a810 symbol=ServerEnt_GetIntField_0x140d2a810 status=cleaned name=shared_vfunc_d2a810 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d2a810(u8* self)
{
    return *(u32*)(self + (23080));
}

// @decomp va=0x140d2aa40 symbol=ServerEnt_GetSubObj_0x140d2aa40 status=cleaned name=shared_vfunc_d2aa40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetSubObj_0x140d2aa40(u8* self)
{
    return self + (25952);
}

// @decomp va=0x140d2aad0 symbol=ServerEnt_AdjThunk_0x140d2aad0 status=cleaned name=shared_vfunc_d2aad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_AdjThunk_0x140d2aad0(u8* self)
{
    return ServerEnt_Target1_140ECA830(self + (-22888));
}

// @decomp va=0x140d2ace0 symbol=ServerEnt_GetDesc_0x140d2ace0 status=cleaned name=CBaseHelicopter::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d2ace0(void* self)
{
    return g_ServerStaticDesc_141728540;
}

// @decomp va=0x140d2bcc0 symbol=ServerEnt_GetDesc_0x140d2bcc0 status=cleaned name=CBaseHelicopter::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d2bcc0(void* self)
{
    return g_ServerStaticDesc_1423C9A40;
}

// @decomp va=0x140d2ce00 symbol=ServerEnt_SetConstField_0x140d2ce00 status=cleaned name=sub_140d2ce00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d2ce00(u8* self)
{
    *(u32*)(self + (26504)) = (u32)0xffffffffu;
}

// @decomp va=0x140d30b60 symbol=ServerEnt_GetDesc_0x140d30b60 status=cleaned name=CPointClientCommand::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d30b60(void* self)
{
    return g_ServerStaticDesc_141728B10;
}

// @decomp va=0x140d30bd0 symbol=ServerEnt_GetDesc_0x140d30bd0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d30bd0(void* self)
{
    return g_ServerStaticDesc_141728BD0;
}

// @decomp va=0x140d30cd0 symbol=ServerEnt_GetDesc_0x140d30cd0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d30cd0(void* self)
{
    return g_ServerStaticDesc_141728740;
}

// @decomp va=0x140d31740 symbol=ServerEnt_GetDesc_0x140d31740 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d31740(void* self)
{
    return g_ServerStaticDesc_141728290;
}

// @decomp va=0x140d31c50 symbol=ServerEnt_GetDesc_0x140d31c50 status=cleaned name=CColorCorrection::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d31c50(void* self)
{
    return g_ServerStaticDesc_165C54E20;
}

// @decomp va=0x140d331c0 symbol=ServerEnt_SetConstField_0x140d331c0 status=cleaned name=CColorCorrectionSystem_Server::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d331c0(u8* self)
{
    *(u32*)(self + (24)) = (u32)0xffffffffu;
}

// @decomp va=0x140d33270 symbol=ServerEnt_GetDesc_0x140d33270 status=cleaned name=CDynamicLight::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d33270(void* self)
{
    return g_ServerStaticDesc_1417284D0;
}

// @decomp va=0x140d335d0 symbol=ServerEnt_GetDesc_0x140d335d0 status=cleaned name=CDynamicLight::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d335d0(void* self)
{
    return g_ServerStaticDesc_165C561F8;
}

// @decomp va=0x140d340f0 symbol=ServerEnt_SetFloatField_0x140d340f0 status=cleaned name=shared_vfunc_d340f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetFloatField_0x140d340f0(u8* self, f32 val)
{
    *(f32*)(self + (184)) = val;
}

// @decomp va=0x140d34100 symbol=ServerEnt_SetFloatField_0x140d34100 status=cleaned name=shared_vfunc_d34100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetFloatField_0x140d34100(u8* self, f32 val)
{
    *(f32*)(self + (188)) = val;
}

// @decomp va=0x140d34110 symbol=ServerEnt_SetFloatField_0x140d34110 status=cleaned name=shared_vfunc_d34110 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetFloatField_0x140d34110(u8* self, f32 val)
{
    *(f32*)(self + (192)) = val;
}

// @decomp va=0x140d34120 symbol=ServerEnt_GetFloatField_0x140d34120 status=cleaned name=shared_vfunc_d34120 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140d34120(u8* self)
{
    return *(f32*)(self + (184));
}

// @decomp va=0x140d34130 symbol=ServerEnt_GetFloatField_0x140d34130 status=cleaned name=shared_vfunc_d34130 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140d34130(u8* self)
{
    return *(f32*)(self + (188));
}

// @decomp va=0x140d34140 symbol=ServerEnt_GetFloatField_0x140d34140 status=cleaned name=shared_vfunc_d34140 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140d34140(u8* self)
{
    return *(f32*)(self + (192));
}

// @decomp va=0x140d34150 symbol=ServerEnt_SetFloatField_0x140d34150 status=cleaned name=shared_vfunc_d34150 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetFloatField_0x140d34150(u8* self, f32 val)
{
    *(f32*)(self + (248)) = val;
}

// @decomp va=0x140d34170 symbol=ServerEnt_GetFloatField_0x140d34170 status=cleaned name=shared_vfunc_d34170 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140d34170(u8* self)
{
    return *(f32*)(self + (248));
}

// @decomp va=0x140d34190 symbol=ServerEnt_SetPtrField_0x140d34190 status=cleaned name=shared_vfunc_d34190 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetPtrField_0x140d34190(u8* self, void* val)
{
    *(void**)(self + (200)) = val;
}

// @decomp va=0x140d341b0 symbol=ServerEnt_SetIntField_0x140d341b0 status=cleaned name=shared_vfunc_d341b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetIntField_0x140d341b0(u8* self, u32 val)
{
    *(u32*)(self + (216)) = val;
}

// @decomp va=0x140d341c0 symbol=ServerEnt_SetIntField_0x140d341c0 status=cleaned name=shared_vfunc_d341c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetIntField_0x140d341c0(u8* self, u32 val)
{
    *(u32*)(self + (220)) = val;
}

// @decomp va=0x140d341d0 symbol=ServerEnt_GetIntField_0x140d341d0 status=cleaned name=shared_vfunc_d341d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d341d0(u8* self)
{
    return *(u32*)(self + (220));
}

// @decomp va=0x140d341e0 symbol=ServerEnt_GetIntField_0x140d341e0 status=cleaned name=shared_vfunc_d341e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d341e0(u8* self)
{
    return *(u32*)(self + (224));
}

// @decomp va=0x140d34220 symbol=ServerEnt_SetPtrField_0x140d34220 status=cleaned name=shared_vfunc_d34220 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetPtrField_0x140d34220(u8* self, void* val)
{
    *(void**)(self + (232)) = val;
}

// @decomp va=0x140d34480 symbol=ServerEnt_GetDesc_0x140d34480 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d34480(void* self)
{
    return g_ServerStaticDesc_141728160;
}

// @decomp va=0x140d34f00 symbol=ServerEnt_GetDesc_0x140d34f00 status=cleaned name=CEnvWind::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d34f00(void* self)
{
    return g_ServerStaticDesc_165C55728;
}

// @decomp va=0x140d35170 symbol=ServerEnt_GetDesc_0x140d35170 status=cleaned name=CEntityDissolve::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d35170(void* self)
{
    return g_ServerStaticDesc_1417287C0;
}

// @decomp va=0x140d35180 symbol=ServerEnt_GetDesc_0x140d35180 status=cleaned name=CEntityDissolve::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d35180(void* self)
{
    return g_ServerStaticDesc_165C55700;
}

// @decomp va=0x140d384e0 symbol=ServerEnt_TailThunk_0x140d384e0 status=cleaned name=CEntityListSystem::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d384e0(void* a1)
{
    return ServerEnt_Target1_140D380F0(a1);
}

// @decomp va=0x140d38720 symbol=ServerEnt_TailThunk_0x140d38720 status=cleaned name=sub_140d38720 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d38720(void* a1)
{
    return ServerEnt_Target1_140D384F0(a1);
}

// @decomp va=0x140d40370 symbol=ServerEnt_GetDesc_0x140d40370 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d40370(void* self)
{
    return g_ServerStaticDesc_141728C10;
}

// @decomp va=0x140d43070 symbol=ServerEnt_GetDesc_0x140d43070 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d43070(void* self)
{
    return g_ServerStaticDesc_141728580;
}

// @decomp va=0x140d44040 symbol=ServerEnt_GetDesc_0x140d44040 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d44040(void* self)
{
    return g_ServerStaticDesc_141727F10;
}

// @decomp va=0x140d45930 symbol=ServerEnt_GetDesc_0x140d45930 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d45930(void* self)
{
    return g_ServerStaticDesc_141728CB0;
}

// @decomp va=0x140d45940 symbol=ServerEnt_GetDesc_0x140d45940 status=cleaned name=CCascadeLight::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d45940(void* self)
{
    return g_ServerStaticDesc_165C557B8;
}

// @decomp va=0x140d46b40 symbol=ServerEnt_GetDesc_0x140d46b40 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d46b40(void* self)
{
    return g_ServerStaticDesc_141728B50;
}

// @decomp va=0x140d46bd0 symbol=ServerEnt_GetDesc_0x140d46bd0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d46bd0(void* self)
{
    return g_ServerStaticDesc_1417288F0;
}

// @decomp va=0x140d4a530 symbol=ServerEnt_GetDesc_0x140d4a530 status=cleaned name=shared_vfunc_d4a530 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d4a530(void* self)
{
    return g_ServerStaticDesc_141728250;
}

// @decomp va=0x140d4d6c0 symbol=ServerEnt_GetDesc_0x140d4d6c0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d4d6c0(void* self)
{
    return g_ServerStaticDesc_141728350;
}

// @decomp va=0x140d4de40 symbol=ServerEnt_GetDesc_0x140d4de40 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d4de40(void* self)
{
    return g_ServerStaticDesc_141727FD0;
}

// @decomp va=0x140d4e1e0 symbol=ServerEnt_GetDesc_0x140d4e1e0 status=cleaned name=CBreakableSurface::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d4e1e0(void* self)
{
    return g_ServerStaticDesc_165C54E48;
}

// @decomp va=0x140d529a0 symbol=ServerEnt_GetDesc_0x140d529a0 status=cleaned name=CBreakableSurface::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d529a0(void* self)
{
    return g_ServerStaticDesc_14241EEA0;
}

// @decomp va=0x140d52c90 symbol=ServerEnt_GetDesc_0x140d52c90 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d52c90(void* self)
{
    return g_ServerStaticDesc_141728090;
}

// @decomp va=0x140d52f80 symbol=ServerEnt_GetDesc_0x140d52f80 status=cleaned name=CFuncMoveLinear::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d52f80(void* self)
{
    return g_ServerStaticDesc_165C55960;
}

// @decomp va=0x140d53220 symbol=ServerEnt_SetConstField_0x140d53220 status=cleaned name=CFuncMoveLinear::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d53220(u8* self)
{
    *(s64*)(self + (2992)) = 0LL;
}

// @decomp va=0x140d55090 symbol=ServerEnt_GetDesc_0x140d55090 status=cleaned name=sub_140d55090 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d55090(void* self)
{
    return g_ServerStaticDesc_1423A6590;
}

// @decomp va=0x140d571e0 symbol=ServerEnt_GetGlobalInt_0x140d571e0 status=cleaned name=CServerGameDLL::vfunc_44 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetGlobalInt_0x140d571e0(void* self)
{
    return g_nServerGlobal_165C56478;
}

// @decomp va=0x140d58750 symbol=ServerEnt_GetGlobalPtr_0x140d58750 status=cleaned name=CServerGameDLL::vfunc_12 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetGlobalPtr_0x140d58750(void* self)
{
    return g_pServerGlobal_14D4EB6E0;
}

// @decomp va=0x140d58780 symbol=ServerEnt_GetDesc_0x140d58780 status=cleaned name=CServerGameDLL::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d58780(void* self)
{
    return g_ServerStaticDesc_141331444;
}

// @decomp va=0x140d58c90 symbol=ServerEnt_GetDesc_0x140d58c90 status=cleaned name=CServerGameDLL::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d58c90(void* self)
{
    return g_ServerStaticDesc_141875588;
}

// @decomp va=0x140d58ca0 symbol=ServerEnt_GetGlobalInt_0x140d58ca0 status=cleaned name=CServerGameDLL::vfunc_19 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetGlobalInt_0x140d58ca0(void* self)
{
    return g_nServerGlobal_14D4EA6BC;
}

// @decomp va=0x140d5abe0 symbol=ServerEnt_GetDesc_0x140d5abe0 status=cleaned name=sub_140d5abe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d5abe0(void* self)
{
    return g_ServerStaticDesc_1423A0248;
}

// @decomp va=0x140d5fe90 symbol=ServerEnt_GetDesc_0x140d5fe90 status=cleaned name=sub_140d5fe90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d5fe90(void* self)
{
    return g_ServerStaticDesc_1423A0F58;
}

// @decomp va=0x140d5fea0 symbol=ServerEnt_GetDesc_0x140d5fea0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d5fea0(void* self)
{
    return g_ServerStaticDesc_141728930;
}

// @decomp va=0x140d618c0 symbol=ServerEnt_TailThunk_0x140d618c0 status=cleaned name=sub_140d618c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d618c0(void* a1)
{
    return ServerEnt_Target1_140D620B0(a1);
}

// @decomp va=0x140d62d80 symbol=ServerEnt_GetDesc_0x140d62d80 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d62d80(void* self)
{
    return g_ServerStaticDesc_141728010;
}

// @decomp va=0x140d62d90 symbol=ServerEnt_GetDesc_0x140d62d90 status=cleaned name=CGib::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d62d90(void* self)
{
    return g_ServerStaticDesc_141728800;
}

// @decomp va=0x140d63810 symbol=ServerEnt_GetDesc_0x140d63810 status=cleaned name=CTEGibEvent::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d63810(void* self)
{
    return g_ServerStaticDesc_165C55B68;
}

// @decomp va=0x140d65880 symbol=ServerEnt_GetDesc_0x140d65880 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d65880(void* self)
{
    return g_ServerStaticDesc_141728490;
}

// @decomp va=0x140d65cc0 symbol=ServerEnt_GetDesc_0x140d65cc0 status=cleaned name=CWorldItem::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d65cc0(void* self)
{
    return g_ServerStaticDesc_141728050;
}

// @decomp va=0x140d69610 symbol=ServerEnt_GetDesc_0x140d69610 status=cleaned name=CGamePlayerTeam::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69610(void* self)
{
    return g_ServerStaticDesc_141727F90;
}

// @decomp va=0x140d69670 symbol=ServerEnt_TailThunk_0x140d69670 status=cleaned name=CGameText::vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d69670(void* a1)
{
    return ServerEnt_Target1_140D69780(a1);
}

// @decomp va=0x140d69680 symbol=ServerEnt_GetDesc_0x140d69680 status=cleaned name=CGameText::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69680(void* self)
{
    return g_ServerStaticDesc_141728A30;
}

// @decomp va=0x140d69910 symbol=ServerEnt_GetDesc_0x140d69910 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69910(void* self)
{
    return g_ServerStaticDesc_141728A70;
}

// @decomp va=0x140d69a50 symbol=ServerEnt_GetDesc_0x140d69a50 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69a50(void* self)
{
    return g_ServerStaticDesc_1417289F0;
}

// @decomp va=0x140d69e00 symbol=ServerEnt_GetDesc_0x140d69e00 status=cleaned name=CFuncBrush::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69e00(void* self)
{
    return g_ServerStaticDesc_141728390;
}

// @decomp va=0x140d69e10 symbol=ServerEnt_GetDesc_0x140d69e10 status=cleaned name=CFuncBrush::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69e10(void* self)
{
    return g_ServerStaticDesc_165C561D0;
}

// @decomp va=0x140d69e20 symbol=ServerEnt_GetDesc_0x140d69e20 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69e20(void* self)
{
    return g_ServerStaticDesc_141728AD0;
}

// @decomp va=0x140d69e30 symbol=ServerEnt_GetDesc_0x140d69e30 status=cleaned name=CFuncBrushLightweight::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d69e30(void* self)
{
    return g_ServerStaticDesc_165C556D8;
}

// @decomp va=0x140d6ae70 symbol=ServerEnt_GetDesc_0x140d6ae70 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6ae70(void* self)
{
    return g_ServerStaticDesc_141728860;
}

// @decomp va=0x140d6b660 symbol=ServerEnt_SetConstField_0x140d6b660 status=cleaned name=CMoveHelperServer::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d6b660(u8* self)
{
    *(u32*)(self + (40)) = (u32)0x0u;
}

// @decomp va=0x140d6bb70 symbol=ServerEnt_GetDesc_0x140d6bb70 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6bb70(void* self)
{
    return g_ServerStaticDesc_1417282D0;
}

// @decomp va=0x140d6bb80 symbol=ServerEnt_GetDesc_0x140d6bb80 status=cleaned name=CMovieDisplay::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6bb80(void* self)
{
    return g_ServerStaticDesc_165C558F8;
}

// @decomp va=0x140d6c4a0 symbol=ServerEnt_GetDesc_0x140d6c4a0 status=cleaned name=CMovieDisplay::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6c4a0(void* self)
{
    return g_ServerStaticDesc_14241E530;
}

// @decomp va=0x140d6e970 symbol=ServerEnt_GetDesc_0x140d6e970 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6e970(void* self)
{
    return g_ServerStaticDesc_141728210;
}

// @decomp va=0x140d6e980 symbol=ServerEnt_GetDesc_0x140d6e980 status=cleaned name=CNPC_Drone::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6e980(void* self)
{
    return g_ServerStaticDesc_165C55A48;
}

// @decomp va=0x140d6ed40 symbol=ServerEnt_GetDesc_0x140d6ed40 status=cleaned name=CNPC_Drone::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6ed40(void* self)
{
    return g_ServerStaticDesc_14241ED20;
}

// @decomp va=0x140d6f8d0 symbol=ServerEnt_GetZExtField_0x140d6f8d0 status=cleaned name=sub_140d6f8d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140d6f8d0(u8* self)
{
    return *(u8*)(self + (27276));
}

// @decomp va=0x140d6f990 symbol=ServerEnt_GetDesc_0x140d6f990 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6f990(void* self)
{
    return g_ServerStaticDesc_1417285C0;
}

// @decomp va=0x140d6f9a0 symbol=ServerEnt_GetDesc_0x140d6f9a0 status=cleaned name=CNPC_Dropship::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6f9a0(void* self)
{
    return g_ServerStaticDesc_165C56250;
}

// @decomp va=0x140d6fce0 symbol=ServerEnt_GetDesc_0x140d6fce0 status=cleaned name=CNPC_Dropship::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d6fce0(void* self)
{
    return g_ServerStaticDesc_14241EE20;
}

// @decomp va=0x140d70320 symbol=ServerEnt_TailThunk_0x140d70320 status=cleaned name=CNPC_Dropship::vfunc_494 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d70320(void* a1)
{
    return ServerEnt_Target1_140D2D980(a1);
}

// @decomp va=0x140d70330 symbol=ServerEnt_GetDesc_0x140d70330 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d70330(void* self)
{
    return g_ServerStaticDesc_141728640;
}

// @decomp va=0x140d70490 symbol=ServerEnt_GetDesc_0x140d70490 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d70490(void* self)
{
    return g_ServerStaticDesc_1417286C0;
}

// @decomp va=0x140d70900 symbol=ServerEnt_GetDesc_0x140d70900 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d70900(void* self)
{
    return g_ServerStaticDesc_141728680;
}

// @decomp va=0x140d70b30 symbol=ServerEnt_GetDesc_0x140d70b30 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d70b30(void* self)
{
    return g_ServerStaticDesc_141727F50;
}

// @decomp va=0x140d72110 symbol=ServerEnt_GetDesc_0x140d72110 status=cleaned name=CParticleSystem::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d72110(void* self)
{
    return g_ServerStaticDesc_165C557E0;
}

// @decomp va=0x140d73220 symbol=ServerEnt_GetDesc_0x140d73220 status=cleaned name=CParticleSystem::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d73220(void* self)
{
    return g_ServerStaticDesc_1417283D0;
}

// @decomp va=0x140d73230 symbol=ServerEnt_GetDesc_0x140d73230 status=cleaned name=CParticleSystem::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d73230(void* self)
{
    return g_ServerStaticDesc_14241EDA0;
}

// @decomp va=0x140d74510 symbol=ServerEnt_SetConstField_0x140d74510 status=cleaned name=sub_140d74510 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d74510(u8* self)
{
    *(u8*)(self + (2833)) = (u8)0x1u;
}

// @decomp va=0x140d74960 symbol=ServerEnt_GetDesc_0x140d74960 status=cleaned name=shared_vfunc_d74960 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d74960(void* self)
{
    return g_ServerStaticDesc_141728120;
}

// @decomp va=0x140d74f20 symbol=ServerEnt_GetDesc_0x140d74f20 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d74f20(void* self)
{
    return g_ServerStaticDesc_141728780;
}

// @decomp va=0x140d75eb0 symbol=ServerEnt_GetDesc_0x140d75eb0 status=cleaned name=CPathTrack::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d75eb0(void* self)
{
    return g_ServerStaticDesc_141728600;
}

// @decomp va=0x140d76f90 symbol=ServerEnt_GetDesc_0x140d76f90 status=cleaned name=CPhysicsHook::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d76f90(void* self)
{
    return g_ServerStaticDesc_1415163D0;
}

// @decomp va=0x140d77410 symbol=ServerEnt_SetConstField_0x140d77410 status=cleaned name=CPhysicsHook::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140d77410(u8* self)
{
    *(u8*)(self + (108)) = (u8)0x0u;
}

// @decomp va=0x140d7ae60 symbol=ServerEnt_GetDesc_0x140d7ae60 status=cleaned name=CBoneFollower::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d7ae60(void* self)
{
    return g_ServerStaticDesc_141728700;
}

// @decomp va=0x140d7ae70 symbol=ServerEnt_GetDesc_0x140d7ae70 status=cleaned name=CBoneFollower::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d7ae70(void* self)
{
    return g_ServerStaticDesc_165C55938;
}

// @decomp va=0x140d833a0 symbol=ServerEnt_GetConst_0x140d833a0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d833a0(void* self)
{
    return 0xbe0u;
}

// @decomp va=0x140d83450 symbol=ServerEnt_GetDesc_0x140d83450 status=cleaned name=shared_vfunc_d83450 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d83450(void* self)
{
    return g_ServerStaticDesc_14172BF20;
}

// @decomp va=0x140d83460 symbol=ServerEnt_GetConst_0x140d83460 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83460(void* self)
{
    return 0x6a90u;
}

// @decomp va=0x140d83540 symbol=ServerEnt_GetConst_0x140d83540 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83540(void* self)
{
    return 0x69d0u;
}

// @decomp va=0x140d83640 symbol=ServerEnt_GetConst_0x140d83640 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83640(void* self)
{
    return 0x69b0u;
}

// @decomp va=0x140d83740 symbol=ServerEnt_GetConst_0x140d83740 status=cleaned name=shared_vfunc_d83740 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83740(void* self)
{
    return 0x6aa0u;
}

// @decomp va=0x140d83820 symbol=ServerEnt_GetConst_0x140d83820 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83820(void* self)
{
    return 0x6a00u;
}

// @decomp va=0x140d83ad0 symbol=ServerEnt_GetConst_0x140d83ad0 status=cleaned name=shared_vfunc_d83ad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83ad0(void* self)
{
    return 0xd20u;
}

// @decomp va=0x140d83bc0 symbol=ServerEnt_GetConst_0x140d83bc0 status=cleaned name=shared_vfunc_d83bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83bc0(void* self)
{
    return 0xb90u;
}

// @decomp va=0x140d83ff0 symbol=ServerEnt_GetConst_0x140d83ff0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d83ff0(void* self)
{
    return 0xcb0u;
}

// @decomp va=0x140d840c0 symbol=ServerEnt_GetConst_0x140d840c0 status=cleaned name=shared_vfunc_d840c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d840c0(void* self)
{
    return 0xb60u;
}

// @decomp va=0x140d84190 symbol=ServerEnt_GetConst_0x140d84190 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d84190(void* self)
{
    return 0x1200u;
}

// @decomp va=0x140d84440 symbol=ServerEnt_GetConst_0x140d84440 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d84440(void* self)
{
    return 0x1210u;
}

// @decomp va=0x140d84790 symbol=ServerEnt_GetConst_0x140d84790 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d84790(void* self)
{
    return 0x11c0u;
}

// @decomp va=0x140d84960 symbol=ServerEnt_GetConst_0x140d84960 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d84960(void* self)
{
    return 0xc10u;
}

// @decomp va=0x140d84ca0 symbol=ServerEnt_GetConst_0x140d84ca0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d84ca0(void* self)
{
    return 0xc50u;
}

// @decomp va=0x140d85070 symbol=ServerEnt_GetConst_0x140d85070 status=cleaned name=shared_vfunc_d85070 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140d85070(void* self)
{
    return 0xce0u;
}

// @decomp va=0x140d88e30 symbol=ServerEnt_GetZExtField_0x140d88e30 status=cleaned name=CPlayer::vfunc_42 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140d88e30(u8* self)
{
    return *(u16*)(self + (88));
}

// @decomp va=0x140d88f20 symbol=ServerEnt_TailThunk_0x140d88f20 status=cleaned name=CPlayer::vfunc_158 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d88f20(void* a1)
{
    return ServerEnt_Target1_140CFC570(a1);
}

// @decomp va=0x140d89060 symbol=ServerEnt_GetSubObj_0x140d89060 status=cleaned name=CPlayer::vfunc_350 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetSubObj_0x140d89060(u8* self)
{
    return self + (26424);
}

// @decomp va=0x140d893f0 symbol=ServerEnt_GetSubObj_0x140d893f0 status=cleaned name=CPlayer::vfunc_274 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetSubObj_0x140d893f0(u8* self)
{
    return self + (28184);
}

// @decomp va=0x140d89630 symbol=ServerEnt_GetDesc_0x140d89630 status=cleaned name=CPhysicsNPCSolver::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d89630(void* self)
{
    return g_ServerStaticDesc_14172A150;
}

// @decomp va=0x140d8a380 symbol=ServerEnt_GetDesc_0x140d8a380 status=cleaned name=CPhysicsEntitySolver::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8a380(void* self)
{
    return g_ServerStaticDesc_14172A2D0;
}

// @decomp va=0x140d8a690 symbol=ServerEnt_GetIntField_0x140d8a690 status=cleaned name=sub_140d8a690 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d8a690(u8* self)
{
    return *(u32*)(self + (5024));
}

// @decomp va=0x140d8a6e0 symbol=ServerEnt_GetIntField_0x140d8a6e0 status=cleaned name=sub_140d8a6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d8a6e0(u8* self)
{
    return *(u32*)(self + (5020));
}

// @decomp va=0x140d8a6f0 symbol=ServerEnt_GetSubObj_0x140d8a6f0 status=cleaned name=sub_140d8a6f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetSubObj_0x140d8a6f0(u8* self)
{
    return self + (4912);
}

// @decomp va=0x140d8a770 symbol=ServerEnt_GetIntField_0x140d8a770 status=cleaned name=CPhysicsProp::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d8a770(u8* self)
{
    return *(u32*)(self + (-120));
}

// @decomp va=0x140d8a780 symbol=ServerEnt_GetFloatField_0x140d8a780 status=cleaned name=CPhysicsProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140d8a780(u8* self)
{
    return *(f32*)(self + (316));
}

// @decomp va=0x140d8a7c0 symbol=ServerEnt_GetDesc_0x140d8a7c0 status=cleaned name=CPhysBox::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8a7c0(void* self)
{
    return g_ServerStaticDesc_165D2D278;
}

// @decomp va=0x140d8a7d0 symbol=ServerEnt_GetDesc_0x140d8a7d0 status=cleaned name=CPhysBox::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8a7d0(void* self)
{
    return g_ServerStaticDesc_14172A310;
}

// @decomp va=0x140d8bab0 symbol=ServerEnt_TailThunk_0x140d8bab0 status=cleaned name=sub_140d8bab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140d8bab0(void* a1)
{
    return ServerEnt_Target1_140D8BAC0(a1);
}

// @decomp va=0x140d8bf50 symbol=ServerEnt_GetDesc_0x140d8bf50 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8bf50(void* self)
{
    return g_ServerStaticDesc_141729EB0;
}

// @decomp va=0x140d8cda0 symbol=ServerEnt_GetDesc_0x140d8cda0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8cda0(void* self)
{
    return g_ServerStaticDesc_141728EF0;
}

// @decomp va=0x140d8f120 symbol=ServerEnt_GetIntField_0x140d8f120 status=cleaned name=CTeam::vfunc_287 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140d8f120(u8* self)
{
    return *(u32*)(self + (3188));
}

// @decomp va=0x140d8f980 symbol=ServerEnt_GetDesc_0x140d8f980 status=cleaned name=CPlayer::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140d8f980(void* self)
{
    return g_ServerStaticDesc_141729F70;
}

// @decomp va=0x140da6260 symbol=ServerEnt_GetDesc_0x140da6260 status=cleaned name=CPlayer::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140da6260(void* self)
{
    return g_ServerStaticDesc_1427BC400;
}

// @decomp va=0x140dbab40 symbol=ServerEnt_GetDesc_0x140dbab40 status=cleaned name=CPlayer::vfunc_306 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dbab40(void* self)
{
    return g_ServerStaticDesc_141728450;
}

// @decomp va=0x140dbcaf0 symbol=ServerEnt_SetByteField_0x140dbcaf0 status=cleaned name=sub_140dbcaf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetByteField_0x140dbcaf0(u8* self, u8 val)
{
    *(u8*)(self + (25257)) = val;
}

// @decomp va=0x140dc8a50 symbol=ServerEnt_GetDesc_0x140dc8a50 status=cleaned name=CRevertSaved::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dc8a50(void* self)
{
    return g_ServerStaticDesc_141729C30;
}

// @decomp va=0x140dc8c80 symbol=ServerEnt_GetDesc_0x140dc8c80 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dc8c80(void* self)
{
    return g_ServerStaticDesc_14172A8A0;
}

// @decomp va=0x140dcfb90 symbol=ServerEnt_GetDesc_0x140dcfb90 status=cleaned name=CPlayer::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dcfb90(void* self)
{
    return g_ServerStaticDesc_165DAD6B0;
}

// @decomp va=0x140dd5570 symbol=ServerEnt_GetFloatField_0x140dd5570 status=cleaned name=CPlayer::vfunc_347 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 ServerEnt_GetFloatField_0x140dd5570(u8* self)
{
    return *(f32*)(self + (23716));
}

// @decomp va=0x140de8d60 symbol=ServerEnt_GetDesc_0x140de8d60 status=cleaned name=CPlayerResource::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140de8d60(void* self)
{
    return g_ServerStaticDesc_165C56418;
}

// @decomp va=0x140de91a0 symbol=ServerEnt_GetDesc_0x140de91a0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140de91a0(void* self)
{
    return g_ServerStaticDesc_14172A960;
}

// @decomp va=0x140de9c30 symbol=ServerEnt_GetDesc_0x140de9c30 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140de9c30(void* self)
{
    return g_ServerStaticDesc_14172AD80;
}

// @decomp va=0x140dea130 symbol=ServerEnt_GetDesc_0x140dea130 status=cleaned name=CPointCamera::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dea130(void* self)
{
    return g_ServerStaticDesc_165D2CD58;
}

// @decomp va=0x140dea4c0 symbol=ServerEnt_GetDesc_0x140dea4c0 status=cleaned name=CPointPlayerMoveConstraint::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dea4c0(void* self)
{
    return g_ServerStaticDesc_14172A760;
}

// @decomp va=0x140deaf50 symbol=ServerEnt_GetDesc_0x140deaf50 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140deaf50(void* self)
{
    return g_ServerStaticDesc_14172AC40;
}

// @decomp va=0x140deda20 symbol=ServerEnt_GetDesc_0x140deda20 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140deda20(void* self)
{
    return g_ServerStaticDesc_14172ABC0;
}

// @decomp va=0x140deea70 symbol=ServerEnt_GetDesc_0x140deea70 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140deea70(void* self)
{
    return g_ServerStaticDesc_14172A190;
}

// @decomp va=0x140deee60 symbol=ServerEnt_GetDesc_0x140deee60 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140deee60(void* self)
{
    return g_ServerStaticDesc_141729C70;
}

// @decomp va=0x140def1d0 symbol=ServerEnt_GetDesc_0x140def1d0 status=cleaned name=CPostProcessController::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140def1d0(void* self)
{
    return g_ServerStaticDesc_14172A4D0;
}

// @decomp va=0x140def1e0 symbol=ServerEnt_GetDesc_0x140def1e0 status=cleaned name=CPostProcessController::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140def1e0(void* self)
{
    return g_ServerStaticDesc_165D2D3D8;
}

// @decomp va=0x140df07b0 symbol=ServerEnt_GetDesc_0x140df07b0 status=cleaned name=CBreakableProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df07b0(void* self)
{
    return g_ServerStaticDesc_165D2D180;
}

// @decomp va=0x140df07c0 symbol=ServerEnt_GetDesc_0x140df07c0 status=cleaned name=CBreakableProp::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df07c0(void* self)
{
    return g_ServerStaticDesc_141728E30;
}

// @decomp va=0x140df20f0 symbol=ServerEnt_TailThunk_0x140df20f0 status=cleaned name=CPhysicsProp::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140df20f0(void* a1)
{
    return ServerEnt_Target1_140CF7B80(a1);
}

// @decomp va=0x140df2da0 symbol=ServerEnt_GetPtrField_0x140df2da0 status=cleaned name=CPhysicsProp::vfunc_304 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetPtrField_0x140df2da0(u8* self)
{
    return *(void**)(self + (952));
}

// @decomp va=0x140df3a40 symbol=ServerEnt_GetDesc_0x140df3a40 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df3a40(void* self)
{
    return g_ServerStaticDesc_141729EF0;
}

// @decomp va=0x140df3a50 symbol=ServerEnt_GetDesc_0x140df3a50 status=cleaned name=CDynamicProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df3a50(void* self)
{
    return g_ServerStaticDesc_165C563D0;
}

// @decomp va=0x140df3ee0 symbol=ServerEnt_GetDesc_0x140df3ee0 status=cleaned name=CDynamicPropLightweight::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df3ee0(void* self)
{
    return g_ServerStaticDesc_1427BC280;
}

// @decomp va=0x140df4a50 symbol=ServerEnt_GetDesc_0x140df4a50 status=cleaned name=CPhysicsProp::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df4a50(void* self)
{
    return g_ServerStaticDesc_1427B7AC0;
}

// @decomp va=0x140df50c0 symbol=ServerEnt_GetDesc_0x140df50c0 status=cleaned name=CDynamicPropLightweight::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df50c0(void* self)
{
    return g_ServerStaticDesc_14172AC00;
}

// @decomp va=0x140df50d0 symbol=ServerEnt_GetDesc_0x140df50d0 status=cleaned name=CDynamicPropLightweight::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df50d0(void* self)
{
    return g_ServerStaticDesc_165C56A20;
}

// @decomp va=0x140df5c80 symbol=ServerEnt_GetDesc_0x140df5c80 status=cleaned name=CPropSurvival::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df5c80(void* self)
{
    return g_ServerStaticDesc_14172A610;
}

// @decomp va=0x140df5c90 symbol=ServerEnt_GetDesc_0x140df5c90 status=cleaned name=CPropSurvival::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df5c90(void* self)
{
    return g_ServerStaticDesc_1427A6D60;
}

// @decomp va=0x140df7240 symbol=ServerEnt_GetDesc_0x140df7240 status=cleaned name=CPropSurvival::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df7240(void* self)
{
    return g_ServerStaticDesc_165D2CDA8;
}

// @decomp va=0x140df9ed0 symbol=ServerEnt_GetDesc_0x140df9ed0 status=cleaned name=CScriptProp::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df9ed0(void* self)
{
    return g_ServerStaticDesc_14172AE40;
}

// @decomp va=0x140df9ee0 symbol=ServerEnt_GetDesc_0x140df9ee0 status=cleaned name=CScriptProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140df9ee0(void* self)
{
    return g_ServerStaticDesc_165D2CBC0;
}

// @decomp va=0x140dfa710 symbol=ServerEnt_GetDesc_0x140dfa710 status=cleaned name=CScriptProp::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfa710(void* self)
{
    return g_ServerStaticDesc_1427BC300;
}

// @decomp va=0x140dfb740 symbol=ServerEnt_GetIntField_0x140dfb740 status=cleaned name=shared_vfunc_dfb740 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140dfb740(u8* self)
{
    return *(u32*)(self + (5016));
}

// @decomp va=0x140dfb8b0 symbol=ServerEnt_GetDesc_0x140dfb8b0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfb8b0(void* self)
{
    return g_ServerStaticDesc_14172A490;
}

// @decomp va=0x140dfb8c0 symbol=ServerEnt_GetDesc_0x140dfb8c0 status=cleaned name=CDeathBoxProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfb8c0(void* self)
{
    return g_ServerStaticDesc_165D2D498;
}

// @decomp va=0x140dfbbe0 symbol=ServerEnt_GetDesc_0x140dfbbe0 status=cleaned name=CDeathBoxProp::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfbbe0(void* self)
{
    return g_ServerStaticDesc_1427A7800;
}

// @decomp va=0x140dfc060 symbol=ServerEnt_GetDesc_0x140dfc060 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfc060(void* self)
{
    return g_ServerStaticDesc_141729AF0;
}

// @decomp va=0x140dfc070 symbol=ServerEnt_GetDesc_0x140dfc070 status=cleaned name=CShieldProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfc070(void* self)
{
    return g_ServerStaticDesc_165D2D4E8;
}

// @decomp va=0x140dfc080 symbol=ServerEnt_GetDesc_0x140dfc080 status=cleaned name=CShieldProp::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfc080(void* self)
{
    return g_ServerStaticDesc_1427BC780;
}

// @decomp va=0x140dfc430 symbol=ServerEnt_GetZExtField_0x140dfc430 status=cleaned name=sub_140dfc430 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetZExtField_0x140dfc430(u8* self)
{
    return *(u8*)(self + (4912));
}

// @decomp va=0x140dfc440 symbol=ServerEnt_GetDesc_0x140dfc440 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfc440(void* self)
{
    return g_ServerStaticDesc_14172A9A0;
}

// @decomp va=0x140dfc4f0 symbol=ServerEnt_GetDesc_0x140dfc4f0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfc4f0(void* self)
{
    return g_ServerStaticDesc_14172ACC0;
}

// @decomp va=0x140dfd940 symbol=ServerEnt_GetDesc_0x140dfd940 status=cleaned name=CPhysicsProp::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140dfd940(void* self)
{
    return g_ServerStaticDesc_165C56A48;
}

// @decomp va=0x140e00bd0 symbol=ServerEnt_AdjThunk_0x140e00bd0 status=cleaned name=CBreakModelsPrecached::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_AdjThunk_0x140e00bd0(u8* self)
{
    return ServerEnt_Target1_140E5CF50(self + (24));
}

// @decomp va=0x140e01660 symbol=ServerEnt_GetDesc_0x140e01660 status=cleaned name=CRopeKeyframe::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e01660(void* self)
{
    return g_ServerStaticDesc_14172AB80;
}

// @decomp va=0x140e01670 symbol=ServerEnt_GetDesc_0x140e01670 status=cleaned name=CRopeKeyframe::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e01670(void* self)
{
    return g_ServerStaticDesc_1427BC600;
}

// @decomp va=0x140e04e60 symbol=ServerEnt_TailThunk_0x140e04e60 status=cleaned name=sub_140e04e60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e04e60(void* a1)
{
    return ServerEnt_Target1_140E04E70(a1);
}

// @decomp va=0x140e06020 symbol=ServerEnt_GetDesc_0x140e06020 status=cleaned name=CServerNetworkProperty::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e06020(void* self)
{
    return g_ServerStaticDesc_14172AE00;
}

// @decomp va=0x140e061e0 symbol=ServerEnt_GetDesc_0x140e061e0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e061e0(void* self)
{
    return g_ServerStaticDesc_14172A390;
}

// @decomp va=0x140e06460 symbol=ServerEnt_GetDesc_0x140e06460 status=cleaned name=CSkyCamera::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e06460(void* self)
{
    return g_ServerStaticDesc_165D2D430;
}

// @decomp va=0x140e06470 symbol=ServerEnt_GetDesc_0x140e06470 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e06470(void* self)
{
    return g_ServerStaticDesc_141728DF0;
}

// @decomp va=0x140e068a0 symbol=ServerEnt_GetDesc_0x140e068a0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e068a0(void* self)
{
    return g_ServerStaticDesc_14172A7A0;
}

// @decomp va=0x140e06e40 symbol=ServerEnt_GetDesc_0x140e06e40 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e06e40(void* self)
{
    return g_ServerStaticDesc_14172A920;
}

// @decomp va=0x140e07130 symbol=ServerEnt_GetDesc_0x140e07130 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e07130(void* self)
{
    return g_ServerStaticDesc_141729E70;
}

// @decomp va=0x140e08cb0 symbol=ServerEnt_VFuncFwd_0x140e08cb0 status=cleaned name=CEnvSoundscapeTriggerable::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_VFuncFwd_0x140e08cb0(IVTableFwd_SEA* self)
{
    return self->v24();
}

// @decomp va=0x140e08dd0 symbol=ServerEnt_GetDesc_0x140e08dd0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e08dd0(void* self)
{
    return g_ServerStaticDesc_14172A410;
}

// @decomp va=0x140e08f90 symbol=ServerEnt_GetDesc_0x140e08f90 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e08f90(void* self)
{
    return g_ServerStaticDesc_14172A350;
}

// @decomp va=0x140e0a6d0 symbol=ServerEnt_GetDesc_0x140e0a6d0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0a6d0(void* self)
{
    return g_ServerStaticDesc_14172A3D0;
}

// @decomp va=0x140e0a6e0 symbol=ServerEnt_GetDesc_0x140e0a6e0 status=cleaned name=CImportantOnEntSound::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0a6e0(void* self)
{
    return g_ServerStaticDesc_165D2CC90;
}

// @decomp va=0x140e0b180 symbol=ServerEnt_GetDesc_0x140e0b180 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0b180(void* self)
{
    return g_ServerStaticDesc_141729AB0;
}

// @decomp va=0x140e0b190 symbol=ServerEnt_GetDesc_0x140e0b190 status=cleaned name=CSpawner::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0b190(void* self)
{
    return g_ServerStaticDesc_1427BC480;
}

// @decomp va=0x140e0d560 symbol=ServerEnt_GetDesc_0x140e0d560 status=cleaned name=CSpotlightEnd::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0d560(void* self)
{
    return g_ServerStaticDesc_165D2CBE8;
}

// @decomp va=0x140e0d860 symbol=ServerEnt_GetDesc_0x140e0d860 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0d860(void* self)
{
    return g_ServerStaticDesc_14172A110;
}

// @decomp va=0x140e0d9a0 symbol=ServerEnt_GetDesc_0x140e0d9a0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0d9a0(void* self)
{
    return g_ServerStaticDesc_141729E30;
}

// @decomp va=0x140e0d9b0 symbol=ServerEnt_GetDesc_0x140e0d9b0 status=cleaned name=shared_vfunc_e0d9b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0d9b0(void* self)
{
    return g_ServerStaticDesc_14172A6E0;
}

// @decomp va=0x140e0dfe0 symbol=ServerEnt_GetDesc_0x140e0dfe0 status=cleaned name=CHardPointEntity::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0dfe0(void* self)
{
    return g_ServerStaticDesc_1427BC500;
}

// @decomp va=0x140e0f6d0 symbol=ServerEnt_GetDesc_0x140e0f6d0 status=cleaned name=CHardPointEntity::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0f6d0(void* self)
{
    return g_ServerStaticDesc_165D2D110;
}

// @decomp va=0x140e0ff60 symbol=ServerEnt_GetDesc_0x140e0ff60 status=cleaned name=CHardPointFrontierEntity::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e0ff60(void* self)
{
    return g_ServerStaticDesc_165D2CD30;
}

// @decomp va=0x140e0ff70 symbol=ServerEnt_MemberThunk_0x140e0ff70 status=cleaned name=CBaseDMStart::vfunc_69 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_MemberThunk_0x140e0ff70(u8* self)
{
    return ServerEnt_Target1_140E38EB0(*(void**)(self + (2832)));
}

// @decomp va=0x140e12080 symbol=ServerEnt_GetIntField_0x140e12080 status=cleaned name=CTeam::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140e12080(u8* self)
{
    return *(u32*)(self + (2888));
}

// @decomp va=0x140e12090 symbol=ServerEnt_GetDesc_0x140e12090 status=cleaned name=CTeam::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e12090(void* self)
{
    return g_ServerStaticDesc_165D2D1A8;
}

// @decomp va=0x140e12820 symbol=ServerEnt_GetDesc_0x140e12820 status=cleaned name=CTeam::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e12820(void* self)
{
    return g_ServerStaticDesc_14172A8E0;
}

// @decomp va=0x140e13850 symbol=ServerEnt_GetIntField_0x140e13850 status=cleaned name=CTeam::vfunc_276 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetIntField_0x140e13850(u8* self)
{
    return *(u32*)(self + (3632));
}

// @decomp va=0x140e13860 symbol=ServerEnt_GetSubObj_0x140e13860 status=cleaned name=CTeam::vfunc_277 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetSubObj_0x140e13860(u8* self)
{
    return self + (2916);
}

// @decomp va=0x140e13870 symbol=ServerEnt_SetConstField_0x140e13870 status=cleaned name=CTeam::vfunc_278 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140e13870(u8* self)
{
    *(u32*)(self + (3212)) = (u32)0x0u;
}

// @decomp va=0x140e13d80 symbol=ServerEnt_GetDesc_0x140e13d80 status=cleaned name=shared_vfunc_e13d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e13d80(void* self)
{
    return g_ServerStaticDesc_141729CF0;
}

// @decomp va=0x140e14320 symbol=ServerEnt_GetDesc_0x140e14320 status=cleaned name=shared_vfunc_e14320 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e14320(void* self)
{
    return g_ServerStaticDesc_1427BC380;
}

// @decomp va=0x140e16200 symbol=ServerEnt_GetGlobalPtr_0x140e16200 status=cleaned name=shared_vfunc_e16200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetGlobalPtr_0x140e16200(void* self)
{
    return g_pServerGlobal_14D4E6F48;
}

// @decomp va=0x140e16380 symbol=ServerEnt_GetConst_0x140e16380 status=cleaned name=CTeamVehicleSpawnPoint::vfunc_278 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e16380(void* self)
{
    return 0x221400bu;
}

// @decomp va=0x140e167d0 symbol=ServerEnt_TailThunk_0x140e167d0 status=cleaned name=shared_vfunc_e167d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e167d0(void* a1)
{
    return ServerEnt_Target1_140CE5C70(a1);
}

// @decomp va=0x140e18ed0 symbol=ServerEnt_GetDesc_0x140e18ed0 status=cleaned name=CTeamVehicleSpawnPoint::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e18ed0(void* self)
{
    return g_ServerStaticDesc_14172A1D0;
}

// @decomp va=0x140e190e0 symbol=ServerEnt_GetConst_0x140e190e0 status=cleaned name=CNPCProwlerSpawnPoint::vfunc_278 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e190e0(void* self)
{
    return 0x202400bu;
}

// @decomp va=0x140e19ba0 symbol=ServerEnt_GetConst_0x140e19ba0 status=cleaned name=CTitanSpawnPoint::vfunc_278 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e19ba0(void* self)
{
    return 0x220400bu;
}

// @decomp va=0x140e1b4a0 symbol=ServerEnt_TailThunk_0x140e1b4a0 status=cleaned name=CTemplatesHook::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e1b4a0(void* a1)
{
    return ServerEnt_Target1_140E1B3A0(a1);
}

// @decomp va=0x140e1b4b0 symbol=ServerEnt_GetDesc_0x140e1b4b0 status=cleaned name=CTemplate_SaveRestoreBlockHandler::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1b4b0(void* self)
{
    return g_ServerStaticDesc_141577E68;
}

// @decomp va=0x140e1c030 symbol=ServerEnt_GetDesc_0x140e1c030 status=cleaned name=CTEBaseBeam::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1c030(void* self)
{
    return g_ServerStaticDesc_165D2D400;
}

// @decomp va=0x140e1cdd0 symbol=ServerEnt_GetDesc_0x140e1cdd0 status=cleaned name=CTEBeamEntPoint::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1cdd0(void* self)
{
    return g_ServerStaticDesc_165D2D638;
}

// @decomp va=0x140e1d470 symbol=ServerEnt_GetDesc_0x140e1d470 status=cleaned name=CTEBeamEnts::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1d470(void* self)
{
    return g_ServerStaticDesc_165D2D248;
}

// @decomp va=0x140e1d490 symbol=ServerEnt_GetDesc_0x140e1d490 status=cleaned name=CTEBeamFollow::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1d490(void* self)
{
    return g_ServerStaticDesc_165C56380;
}

// @decomp va=0x140e1d4a0 symbol=ServerEnt_GetDesc_0x140e1d4a0 status=cleaned name=CTEBeamLaser::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1d4a0(void* self)
{
    return g_ServerStaticDesc_165D2D210;
}

// @decomp va=0x140e1d930 symbol=ServerEnt_GetDesc_0x140e1d930 status=cleaned name=CTEBeamPoints::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1d930(void* self)
{
    return g_ServerStaticDesc_165C562F8;
}

// @decomp va=0x140e1dc00 symbol=ServerEnt_GetDesc_0x140e1dc00 status=cleaned name=CTEBeamRing::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1dc00(void* self)
{
    return g_ServerStaticDesc_165DAD6E8;
}

// @decomp va=0x140e1df30 symbol=ServerEnt_GetDesc_0x140e1df30 status=cleaned name=CTEBeamRingPoint::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1df30(void* self)
{
    return g_ServerStaticDesc_165D2CD08;
}

// @decomp va=0x140e1e840 symbol=ServerEnt_GetDesc_0x140e1e840 status=cleaned name=CTEBeamSpline::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1e840(void* self)
{
    return g_ServerStaticDesc_165D2D398;
}

// @decomp va=0x140e1e850 symbol=ServerEnt_GetDesc_0x140e1e850 status=cleaned name=CTEBreakModel::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1e850(void* self)
{
    return g_ServerStaticDesc_165D2D580;
}

// @decomp va=0x140e1eea0 symbol=ServerEnt_GetDesc_0x140e1eea0 status=cleaned name=CTEEffectDispatch::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1eea0(void* self)
{
    return g_ServerStaticDesc_165D2CD80;
}

// @decomp va=0x140e1f750 symbol=ServerEnt_GetDesc_0x140e1f750 status=cleaned name=CTEExplosion::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e1f750(void* self)
{
    return g_ServerStaticDesc_165D2CCE0;
}

// @decomp va=0x140e20850 symbol=ServerEnt_GetDesc_0x140e20850 status=cleaned name=CTEShatterSurface::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e20850(void* self)
{
    return g_ServerStaticDesc_165D2D5B0;
}

// @decomp va=0x140e21160 symbol=ServerEnt_GetDesc_0x140e21160 status=cleaned name=CTEPhysicsProp::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e21160(void* self)
{
    return g_ServerStaticDesc_165D2D058;
}

// @decomp va=0x140e24920 symbol=ServerEnt_GetDesc_0x140e24920 status=cleaned name=shared_vfunc_e24920 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e24920(void* self)
{
    return g_ServerStaticDesc_14172AE80;
}

// @decomp va=0x140e253a0 symbol=ServerEnt_GetDesc_0x140e253a0 status=cleaned name=shared_vfunc_e253a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e253a0(void* self)
{
    return g_ServerStaticDesc_1427BC580;
}

// @decomp va=0x140e26990 symbol=ServerEnt_GetDesc_0x140e26990 status=cleaned name=shared_vfunc_e26990 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e26990(void* self)
{
    return g_ServerStaticDesc_165D2D5D8;
}

// @decomp va=0x140e26d30 symbol=ServerEnt_TailThunk_0x140e26d30 status=cleaned name=shared_vfunc_e26d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e26d30(void* a1)
{
    return ServerEnt_Target1_140E26EE0(a1);
}

// @decomp va=0x140e26d40 symbol=ServerEnt_TailThunk_0x140e26d40 status=cleaned name=shared_vfunc_e26d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e26d40(void* a1)
{
    return ServerEnt_Target1_140E26F40(a1);
}

// @decomp va=0x140e28320 symbol=ServerEnt_GetDesc_0x140e28320 status=cleaned name=CTriggerRemove::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e28320(void* self)
{
    return g_ServerStaticDesc_141728FB0;
}

// @decomp va=0x140e28380 symbol=ServerEnt_GetDesc_0x140e28380 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e28380(void* self)
{
    return g_ServerStaticDesc_141729F30;
}

// @decomp va=0x140e293d0 symbol=ServerEnt_GetDesc_0x140e293d0 status=cleaned name=shared_vfunc_e293d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e293d0(void* self)
{
    return g_ServerStaticDesc_141729BF0;
}

// @decomp va=0x140e29a60 symbol=ServerEnt_SetConstField_0x140e29a60 status=cleaned name=sub_140e29a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerEnt_SetConstField_0x140e29a60(u8* self)
{
    *(s64*)(self + (56)) = 0LL;
}

// @decomp va=0x140e29ac0 symbol=ServerEnt_GetDesc_0x140e29ac0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e29ac0(void* self)
{
    return g_ServerStaticDesc_14172A550;
}

// @decomp va=0x140e2a180 symbol=ServerEnt_GetDesc_0x140e2a180 status=cleaned name=CTriggerPush::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2a180(void* self)
{
    return g_ServerStaticDesc_141728FF0;
}

// @decomp va=0x140e2aaf0 symbol=ServerEnt_GetDesc_0x140e2aaf0 status=cleaned name=CTriggerTeleport::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2aaf0(void* self)
{
    return g_ServerStaticDesc_14172A660;
}

// @decomp va=0x140e2ab00 symbol=ServerEnt_TailThunk_0x140e2ab00 status=cleaned name=CTriggerTeleport::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e2ab00(void* a1)
{
    return ServerEnt_Target1_140E271F0(a1);
}

// @decomp va=0x140e2b270 symbol=ServerEnt_GetDesc_0x140e2b270 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2b270(void* self)
{
    return g_ServerStaticDesc_14172A0D0;
}

// @decomp va=0x140e2b320 symbol=ServerEnt_GetDesc_0x140e2b320 status=cleaned name=CAI_ChangeTarget::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2b320(void* self)
{
    return g_ServerStaticDesc_14172A720;
}

// @decomp va=0x140e2b3d0 symbol=ServerEnt_GetDesc_0x140e2b3d0 status=cleaned name=CTriggerCamera::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2b3d0(void* self)
{
    return g_ServerStaticDesc_14172A590;
}

// @decomp va=0x140e2dc10 symbol=ServerEnt_GetDesc_0x140e2dc10 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2dc10(void* self)
{
    return g_ServerStaticDesc_14172AC80;
}

// @decomp va=0x140e2df40 symbol=ServerEnt_TailThunk_0x140e2df40 status=cleaned name=sub_140e2df40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e2df40(void* a1)
{
    return ServerEnt_Target1_140E2E860(a1);
}

// @decomp va=0x140e2f600 symbol=ServerEnt_GetDesc_0x140e2f600 status=cleaned name=CTriggerProximity::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e2f600(void* self)
{
    return g_ServerStaticDesc_14172AA80;
}

// @decomp va=0x140e300f0 symbol=ServerEnt_GetDesc_0x140e300f0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e300f0(void* self)
{
    return g_ServerStaticDesc_141728EB0;
}

// @decomp va=0x140e30d80 symbol=ServerEnt_GetDesc_0x140e30d80 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e30d80(void* self)
{
    return g_ServerStaticDesc_141729B70;
}

// @decomp va=0x140e311b0 symbol=ServerEnt_GetDesc_0x140e311b0 status=cleaned name=CTriggerPlayerMovement::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e311b0(void* self)
{
    return g_ServerStaticDesc_141728D30;
}

// @decomp va=0x140e315d0 symbol=ServerEnt_GetDesc_0x140e315d0 status=cleaned name=CTriggerWind::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e315d0(void* self)
{
    return g_ServerStaticDesc_165D2D2A0;
}

// @decomp va=0x140e31830 symbol=ServerEnt_GetDesc_0x140e31830 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e31830(void* self)
{
    return g_ServerStaticDesc_14172AD00;
}

// @decomp va=0x140e318d0 symbol=ServerEnt_GetDesc_0x140e318d0 status=cleaned name=shared_vfunc_e318d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e318d0(void* self)
{
    return g_ServerStaticDesc_141729D30;
}

// @decomp va=0x140e31920 symbol=ServerEnt_GetDesc_0x140e31920 status=cleaned name=CTriggerNoGrapple::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e31920(void* self)
{
    return g_ServerStaticDesc_165D2CCB8;
}

// @decomp va=0x140e31a10 symbol=ServerEnt_GetDesc_0x140e31a10 status=cleaned name=CTriggerNoZipline::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e31a10(void* self)
{
    return g_ServerStaticDesc_165D2D0E8;
}

// @decomp va=0x140e32220 symbol=ServerEnt_TailThunk_0x140e32220 status=cleaned name=CTriggerCylinderHeavy::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e32220(void* a1)
{
    return ServerEnt_Target1_140CE57B0(a1);
}

// @decomp va=0x140e32230 symbol=ServerEnt_GetDesc_0x140e32230 status=cleaned name=CTriggerCylinder::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e32230(void* self)
{
    return g_ServerStaticDesc_141728DB0;
}

// @decomp va=0x140e32240 symbol=ServerEnt_GetDesc_0x140e32240 status=cleaned name=CTriggerCylinder::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e32240(void* self)
{
    return g_ServerStaticDesc_1427BC680;
}

// @decomp va=0x140e34560 symbol=ServerEnt_GetDesc_0x140e34560 status=cleaned name=CTriggerCylinderHeavy::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e34560(void* self)
{
    return g_ServerStaticDesc_14172A7E0;
}

// @decomp va=0x140e34870 symbol=ServerEnt_GetDesc_0x140e34870 status=cleaned name=CTriggerCylinderHeavy::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e34870(void* self)
{
    return g_ServerStaticDesc_14279F830;
}

// @decomp va=0x140e35b00 symbol=ServerEnt_GetDesc_0x140e35b00 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e35b00(void* self)
{
    return g_ServerStaticDesc_141729D70;
}

// @decomp va=0x140e35b10 symbol=ServerEnt_GetDesc_0x140e35b10 status=cleaned name=CTriggerPointGravity::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e35b10(void* self)
{
    return g_ServerStaticDesc_1427BC700;
}

// @decomp va=0x140e39040 symbol=ServerEnt_AdjThunk_0x140e39040 status=cleaned name=CPrecacheOtherList::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_AdjThunk_0x140e39040(u8* self)
{
    return ServerEnt_Target1_140480600(self + (24));
}

// @decomp va=0x140e3a2f0 symbol=ServerEnt_GetDesc_0x140e3a2f0 status=cleaned name=CPlayerVehicle::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e3a2f0(void* self)
{
    return g_ServerStaticDesc_165D2D458;
}

// @decomp va=0x140e3b1d0 symbol=ServerEnt_GetDesc_0x140e3b1d0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e3b1d0(void* self)
{
    return g_ServerStaticDesc_14172A510;
}

// @decomp va=0x140e3b1e0 symbol=ServerEnt_GetDesc_0x140e3b1e0 status=cleaned name=CPlayerVehicle::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e3b1e0(void* self)
{
    return g_ServerStaticDesc_1427BC800;
}

// @decomp va=0x140e3f380 symbol=ServerEnt_GetDesc_0x140e3f380 status=cleaned name=CVGuiScreen::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e3f380(void* self)
{
    return g_ServerStaticDesc_165C56480;
}

// @decomp va=0x140e3f980 symbol=ServerEnt_GetDesc_0x140e3f980 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e3f980(void* self)
{
    return g_ServerStaticDesc_14172A090;
}

// @decomp va=0x140e3fdd0 symbol=ServerEnt_TailThunk_0x140e3fdd0 status=cleaned name=CVGuiScreen::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e3fdd0(void* a1)
{
    return ServerEnt_Target1_140CF9FD0(a1);
}

// @decomp va=0x140e51d80 symbol=ServerEnt_GetDesc_0x140e51d80 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e51d80(void* self)
{
    return g_ServerStaticDesc_1415828A0;
}

// @decomp va=0x140e528a0 symbol=ServerEnt_GetDesc_0x140e528a0 status=cleaned name=CVScriptPostEntitySaveRestoreBlockHandler::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e528a0(void* self)
{
    return g_ServerStaticDesc_141582888;
}

// @decomp va=0x140e54d50 symbol=ServerEnt_GetDesc_0x140e54d50 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e54d50(void* self)
{
    return g_ServerStaticDesc_14172AB40;
}

// @decomp va=0x140e54d60 symbol=ServerEnt_GetDesc_0x140e54d60 status=cleaned name=CWaterLODControl::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e54d60(void* self)
{
    return g_ServerStaticDesc_165C568D8;
}

// @decomp va=0x140e54eb0 symbol=ServerEnt_GetDesc_0x140e54eb0 status=cleaned name=CEntityFactory::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e54eb0(void* self)
{
    return g_ServerStaticDesc_14172A820;
}

// @decomp va=0x140e54ec0 symbol=ServerEnt_GetDesc_0x140e54ec0 status=cleaned name=CEntityLinkPage::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e54ec0(void* self)
{
    return g_ServerStaticDesc_165C56AA8;
}

// @decomp va=0x140e552d0 symbol=ServerEnt_GetDesc_0x140e552d0 status=cleaned name=CWorld::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e552d0(void* self)
{
    return g_ServerStaticDesc_14172A450;
}

// @decomp va=0x140e552e0 symbol=ServerEnt_GetDesc_0x140e552e0 status=cleaned name=CWorld::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_GetDesc_0x140e552e0(void* self)
{
    return g_ServerStaticDesc_165C563A8;
}

// @decomp va=0x140e56530 symbol=ServerEnt_TailThunk_0x140e56530 status=cleaned name=sub_140e56530 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ServerEnt_TailThunk_0x140e56530(void* a1)
{
    return ServerEnt_Target1_140EF9100(a1);
}

// @decomp va=0x140e56c40 symbol=ServerEnt_GetConst_0x140e56c40 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e56c40(void* self)
{
    return 0xc90u;
}

// @decomp va=0x140e56e00 symbol=ServerEnt_GetConst_0x140e56e00 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e56e00(void* self)
{
    return 0x1320u;
}

// @decomp va=0x140e57250 symbol=ServerEnt_GetConst_0x140e57250 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e57250(void* self)
{
    return 0x1290u;
}

// @decomp va=0x140e57360 symbol=ServerEnt_GetConst_0x140e57360 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e57360(void* self)
{
    return 0xd40u;
}

// @decomp va=0x140e57440 symbol=ServerEnt_GetConst_0x140e57440 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e57440(void* self)
{
    return 0xd70u;
}

// @decomp va=0x140e57a50 symbol=ServerEnt_GetConst_0x140e57a50 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e57a50(void* self)
{
    return 0xd50u;
}

// @decomp va=0x140e57de0 symbol=ServerEnt_GetConst_0x140e57de0 status=cleaned name=shared_vfunc_e57de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e57de0(void* self)
{
    return 0xbb0u;
}

// @decomp va=0x140e58080 symbol=ServerEnt_GetConst_0x140e58080 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58080(void* self)
{
    return 0xcf0u;
}

// @decomp va=0x140e58210 symbol=ServerEnt_GetConst_0x140e58210 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58210(void* self)
{
    return 0xd60u;
}

// @decomp va=0x140e58330 symbol=ServerEnt_GetConst_0x140e58330 status=cleaned name=shared_vfunc_e58330 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58330(void* self)
{
    return 0xd10u;
}

// @decomp va=0x140e58500 symbol=ServerEnt_GetConst_0x140e58500 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58500(void* self)
{
    return 0xd80u;
}

// @decomp va=0x140e587c0 symbol=ServerEnt_GetConst_0x140e587c0 status=cleaned name=shared_vfunc_e587c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e587c0(void* self)
{
    return 0x2350u;
}

// @decomp va=0x140e58d10 symbol=ServerEnt_GetConst_0x140e58d10 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58d10(void* self)
{
    return 0x2380u;
}

// @decomp va=0x140e58ea0 symbol=ServerEnt_GetConst_0x140e58ea0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e58ea0(void* self)
{
    return 0xe40u;
}

// @decomp va=0x140e59570 symbol=ServerEnt_GetConst_0x140e59570 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59570(void* self)
{
    return 0xda0u;
}

// @decomp va=0x140e59670 symbol=ServerEnt_GetConst_0x140e59670 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59670(void* self)
{
    return 0xba0u;
}

// @decomp va=0x140e598a0 symbol=ServerEnt_GetConst_0x140e598a0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e598a0(void* self)
{
    return 0x3320u;
}

// @decomp va=0x140e59c00 symbol=ServerEnt_GetConst_0x140e59c00 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59c00(void* self)
{
    return 0xcc0u;
}

// @decomp va=0x140e59cb0 symbol=ServerEnt_GetConst_0x140e59cb0 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59cb0(void* self)
{
    return 0x1450u;
}

// @decomp va=0x140e59d60 symbol=ServerEnt_GetConst_0x140e59d60 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59d60(void* self)
{
    return 0x13b0u;
}

// @decomp va=0x140e59f20 symbol=ServerEnt_GetConst_0x140e59f20 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e59f20(void* self)
{
    return 0x1340u;
}

// @decomp va=0x140e5a020 symbol=ServerEnt_GetConst_0x140e5a020 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e5a020(void* self)
{
    return 0x1370u;
}

// @decomp va=0x140e5a230 symbol=ServerEnt_GetConst_0x140e5a230 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e5a230(void* self)
{
    return 0x1330u;
}

// @decomp va=0x140e5a780 symbol=ServerEnt_GetConst_0x140e5a780 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e5a780(void* self)
{
    return 0xc00u;
}

// @decomp va=0x140e5ac40 symbol=ServerEnt_GetConst_0x140e5ac40 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e5ac40(void* self)
{
    return 0x2750u;
}

// @decomp va=0x140e5ae90 symbol=ServerEnt_GetConst_0x140e5ae90 status=cleaned name=CEntityFactory::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ServerEnt_GetConst_0x140e5ae90(void* self)
{
    return 0x7ef0u;
}
