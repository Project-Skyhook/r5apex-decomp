// MSVC vcall thunks for virtual member-function pointers.

struct CBaseEntity_VCall
{
    virtual void v0() = 0;
};

#define VTABLE_PAD(n) virtual void _pad_##n() = 0;

struct CBaseVCallTable
{
    virtual void f_000() = 0; virtual void f_008() = 0; virtual void f_010() = 0; virtual void f_018() = 0;
    virtual void f_020() = 0; virtual void f_028() = 0; virtual void f_030() = 0; virtual void f_038() = 0;
    virtual void f_040() = 0; virtual void f_048() = 0; virtual void f_050() = 0; virtual void f_058() = 0;
    virtual void f_060() = 0; virtual void f_068() = 0; virtual void f_070() = 0; virtual void f_078() = 0;
    virtual void f_080() = 0; virtual void f_088() = 0; virtual void f_090() = 0; virtual void f_098() = 0;
    virtual void f_0a0() = 0; virtual void f_0a8() = 0; virtual void f_0b0() = 0; virtual void f_0b8() = 0;
    virtual void f_0c0() = 0; virtual void f_0c8() = 0; virtual void f_0d0() = 0; virtual void f_0d8() = 0;
    virtual void f_0e0() = 0; virtual void f_0e8() = 0; virtual void f_0f0() = 0; virtual void f_0f8() = 0;
    virtual void f_100() = 0; virtual void f_108() = 0; virtual void f_110() = 0; virtual void f_118() = 0;
    virtual void f_120() = 0; virtual void f_128() = 0; virtual void f_130() = 0; virtual void f_138() = 0;
    virtual void f_140() = 0; virtual void f_148() = 0; virtual void f_150() = 0; virtual void f_158() = 0;
    virtual void f_160() = 0; virtual void f_168() = 0; virtual void f_170() = 0; virtual void f_178() = 0;
    virtual void f_180() = 0; virtual void f_188() = 0; virtual void f_190() = 0; virtual void f_198() = 0;
    virtual void f_1a0() = 0; virtual void f_1a8() = 0; virtual void f_1b0() = 0; virtual void f_1b8() = 0;
    virtual void f_1c0() = 0; virtual void f_1c8() = 0; virtual void f_1d0() = 0; virtual void f_1d8() = 0;
    virtual void f_1e0() = 0; virtual void f_1e8() = 0; virtual void f_1f0() = 0; virtual void f_1f8() = 0;
    virtual void f_200() = 0; virtual void f_208() = 0; virtual void f_210() = 0; virtual void f_218() = 0;
    virtual void f_220() = 0; virtual void f_228() = 0; virtual void f_230() = 0; virtual void f_238() = 0;
    virtual void f_240() = 0; virtual void f_248() = 0; virtual void f_250() = 0; virtual void f_258() = 0;
    virtual void f_260() = 0; virtual void f_268() = 0; virtual void f_270() = 0; virtual void f_278() = 0;
    virtual void f_280() = 0; virtual void f_288() = 0; virtual void f_290() = 0; virtual void f_298() = 0;
    virtual void f_2a0() = 0; virtual void f_2a8() = 0; virtual void f_2b0() = 0; virtual void f_2b8() = 0;
    virtual void f_2c0() = 0; virtual void f_2c8() = 0; virtual void IsMechanical() = 0; // 0x2d0
    virtual void f_2d8() = 0; virtual void f_2e0() = 0; virtual void f_2e8() = 0; virtual void f_2f0() = 0;
    virtual void f_2f8() = 0;
    virtual void f_300() = 0; virtual void f_308() = 0; virtual void f_310() = 0; virtual void f_318() = 0;
    virtual void f_320() = 0; virtual void f_328() = 0; virtual void f_330() = 0; virtual void f_338() = 0;
    virtual void f_340() = 0; virtual void f_348() = 0; virtual void f_350() = 0; virtual void f_358() = 0;
    virtual void f_360() = 0; virtual void f_368() = 0; virtual void f_370() = 0; virtual void f_378() = 0;
    virtual void f_380() = 0; virtual void f_388() = 0; virtual void f_390() = 0; virtual void f_398() = 0;
    virtual void f_3a0() = 0; virtual void f_3a8() = 0; virtual void f_3b0() = 0; virtual void f_3b8() = 0;
    virtual void f_3c0() = 0; virtual void f_3c8() = 0; virtual void f_3d0() = 0; virtual void f_3d8() = 0;
    virtual void f_3e0() = 0; virtual void f_3e8() = 0; virtual void f_3f0() = 0; virtual void f_3f8() = 0;
    virtual void f_400() = 0; virtual void f_408() = 0; virtual void f_410() = 0; virtual void f_418() = 0;
    virtual void f_420() = 0; virtual void f_428() = 0; virtual void f_430() = 0; virtual void f_438() = 0;
    virtual void f_440() = 0; virtual void f_448() = 0; virtual void f_450() = 0; virtual void f_458() = 0;
    virtual void f_460() = 0; virtual void f_468() = 0; virtual void f_470() = 0; virtual void f_478() = 0;
    virtual void f_480() = 0; virtual void f_488() = 0; virtual void f_490() = 0; virtual void f_498() = 0;
    virtual void f_4a0() = 0; virtual void f_4a8() = 0; virtual void f_4b0() = 0; virtual void f_4b8() = 0;
    virtual void f_4c0() = 0; virtual void f_4c8() = 0; virtual void f_4d0() = 0; virtual void f_4d8() = 0;
    virtual void f_4e0() = 0; virtual void f_4e8() = 0; virtual void f_4f0() = 0; virtual void f_4f8() = 0;
    virtual void f_500() = 0; virtual void f_508() = 0; virtual void f_510() = 0; virtual void f_518() = 0;
    virtual void f_520() = 0; virtual void f_528() = 0; virtual void GetBoundingMins() = 0; // 0x530
    virtual void f_538() = 0; virtual void f_540() = 0; virtual void f_548() = 0;
    virtual void f_550() = 0; virtual void f_558() = 0; virtual void f_560() = 0; virtual void f_568() = 0;
    virtual void f_570() = 0; virtual void f_578() = 0; virtual void f_580() = 0; virtual void f_588() = 0;
    virtual void f_590() = 0; virtual void f_598() = 0; virtual void f_5a0() = 0; virtual void f_5a8() = 0;
    virtual void f_5b0() = 0; virtual void f_5b8() = 0; virtual void f_5c0() = 0; virtual void f_5c8() = 0;
    virtual void f_5d0() = 0; virtual void f_5d8() = 0; virtual void f_5e0() = 0; virtual void f_5e8() = 0;
    virtual void f_5f0() = 0; virtual void f_5f8() = 0;
    virtual void f_600() = 0; virtual void f_608() = 0; virtual void f_610() = 0; virtual void f_618() = 0;
    virtual void f_620() = 0; virtual void f_628() = 0; virtual void f_630() = 0; virtual void f_638() = 0;
    virtual void f_640() = 0; virtual void f_648() = 0; virtual void f_650() = 0; virtual void f_658() = 0;
    virtual void f_660() = 0; virtual void f_668() = 0; virtual void f_670() = 0; virtual void f_678() = 0;
    virtual void f_680() = 0; virtual void f_688() = 0; virtual void f_690() = 0; virtual void f_698() = 0;
    virtual void f_6a0() = 0; virtual void f_6a8() = 0; virtual void f_6b0() = 0; virtual void f_6b8() = 0;
    virtual void f_6c0() = 0; virtual void f_6c8() = 0; virtual void f_6d0() = 0; virtual void f_6d8() = 0;
    virtual void f_6e0() = 0; virtual void f_6e8() = 0; virtual void f_6f0() = 0; virtual void f_6f8() = 0;
    virtual void f_700() = 0; virtual void f_708() = 0; virtual void f_710() = 0; virtual void f_718() = 0;
    virtual void f_720() = 0; virtual void f_728() = 0; virtual void f_730() = 0; virtual void f_738() = 0;
    virtual void f_740() = 0; virtual void f_748() = 0; virtual void f_750() = 0; virtual void f_758() = 0;
    virtual void f_760() = 0; virtual void f_768() = 0; virtual void f_770() = 0; virtual void f_778() = 0;
    virtual void f_780() = 0; virtual void f_788() = 0; virtual void f_790() = 0; virtual void f_798() = 0;
    virtual void f_7a0() = 0; virtual void f_7a8() = 0; virtual void f_7b0() = 0; virtual void f_7b8() = 0;
    virtual void f_7c0() = 0; virtual void f_7c8() = 0; virtual void f_7d0() = 0; virtual void f_7d8() = 0;
    virtual void f_7e0() = 0; virtual void f_7e8() = 0; virtual void f_7f0() = 0; virtual void f_7f8() = 0;
    virtual void f_800() = 0; virtual void f_808() = 0; virtual void f_810() = 0; virtual void f_818() = 0;
    virtual void f_820() = 0; virtual void f_828() = 0; virtual void f_830() = 0; virtual void f_838() = 0;
    virtual void f_840() = 0; virtual void f_848() = 0; virtual void f_850() = 0; virtual void f_858() = 0;
    virtual void f_860() = 0; virtual void f_868() = 0; virtual void f_870() = 0; virtual void f_878() = 0;
    virtual void f_880() = 0; virtual void f_888() = 0; virtual void GetTitle() = 0; // 0x890
    virtual void f_898() = 0; virtual void f_8a0() = 0; virtual void f_8a8() = 0; virtual void f_8b0() = 0;
    virtual void InputStartTouch() = 0; // 0x8b8
    virtual void f_8c0() = 0; virtual void f_8c8() = 0; virtual void f_8d0() = 0; virtual void f_8d8() = 0;
    virtual void f_8e0() = 0; virtual void f_8e8() = 0; virtual void f_8f0() = 0; virtual void f_8f8() = 0;
    virtual void f_900() = 0; virtual void f_908() = 0; virtual void f_910() = 0; virtual void f_918() = 0;
    virtual void f_920() = 0; virtual void f_928() = 0; virtual void f_930() = 0; virtual void f_938() = 0;
    virtual void f_940() = 0; virtual void f_948() = 0; virtual void f_950() = 0; virtual void f_958() = 0;
    virtual void f_960() = 0; virtual void f_968() = 0; virtual void f_970() = 0; virtual void f_978() = 0;
    virtual void f_980() = 0; virtual void f_988() = 0; virtual void f_990() = 0; virtual void f_998() = 0;
    virtual void f_9a0() = 0; virtual void f_9a8() = 0; virtual void f_9b0() = 0; virtual void f_9b8() = 0;
    virtual void f_9c0() = 0; virtual void f_9c8() = 0; virtual void f_9d0() = 0; virtual void f_9d8() = 0;
    virtual void f_9e0() = 0; virtual void f_9e8() = 0; virtual void f_9f0() = 0; virtual void f_9f8() = 0;
    virtual void f_a00() = 0; virtual void f_a08() = 0; virtual void f_a10() = 0; virtual void f_a18() = 0;
    virtual void f_a20() = 0; virtual void f_a28() = 0; virtual void f_a30() = 0; virtual void f_a38() = 0;
    virtual void f_a40() = 0; virtual void f_a48() = 0; virtual void f_a50() = 0; virtual void f_a58() = 0;
    virtual void f_a60() = 0; virtual void f_a68() = 0; virtual void f_a70() = 0;
    virtual void Weapon_ClearOffhand() = 0; // 0xa78
    virtual void f_a80() = 0; virtual void f_a88() = 0; virtual void f_a90() = 0; virtual void f_a98() = 0;
    virtual void f_aa0() = 0;
    virtual void TakeWeaponNow() = 0; // 0xaa8
    virtual void GetPlayerOrNPCViewVector() = 0; // 0xab0
    virtual void f_ab8() = 0; virtual void f_ac0() = 0; virtual void f_ac8() = 0; virtual void f_ad0() = 0;
    virtual void f_ad8() = 0; virtual void f_ae0() = 0; virtual void f_ae8() = 0; virtual void f_af0() = 0;
    virtual void f_af8() = 0;
    virtual void f_b00() = 0; virtual void f_b08() = 0; virtual void f_b10() = 0; virtual void f_b18() = 0;
    virtual void f_b20() = 0; virtual void f_b28() = 0; virtual void f_b30() = 0; virtual void f_b38() = 0;
    virtual void f_b40() = 0; virtual void f_b48() = 0; virtual void f_b50() = 0; virtual void f_b58() = 0;
    virtual void f_b60() = 0; virtual void f_b68() = 0; virtual void f_b70() = 0; virtual void f_b78() = 0;
    virtual void f_b80() = 0; virtual void f_b88() = 0; virtual void f_b90() = 0; virtual void f_b98() = 0;
    virtual void f_ba0() = 0; virtual void f_ba8() = 0; virtual void f_bb0() = 0; virtual void f_bb8() = 0;
    virtual void f_bc0() = 0; virtual void f_bc8() = 0;
    virtual void PlayerMelee_ExecutionStartAttacker() = 0; // 0xbd0
    virtual void PlayerMelee_ExecutionStartTarget() = 0; // 0xbd8
    virtual void f_be0() = 0; virtual void f_be8() = 0; virtual void f_bf0() = 0; virtual void f_bf8() = 0;
    virtual void Event_LeechEnd() = 0; // 0xc00
};

using VCallPmf = void (CBaseVCallTable::*)();

// Reference the member-function pointers so MSVC emits exact 9-byte vcall thunks (??_9CBaseVCallTable@@$B...@AA)
// @decomp va=0x1404ae3dc symbol=??_9CBaseVCallTable@@$BILI@AA status=cleaned name=CBaseTrigger::InputStartTouch subsys=vgui_and_input
// @decomp va=0x1404fe4ac symbol=??_9CBaseVCallTable@@$BIJA@AA status=cleaned name=CBaseEntity::GetTitle subsys=vgui_and_input
// @decomp va=0x140d2a0f0 symbol=??_9CBaseVCallTable@@$BFDA@AA status=cleaned name=CBaseEntity::GetBoundingMins subsys=server_and_world
// @decomp va=0x140d2a138 symbol=??_9CBaseVCallTable@@$BKHI@AA status=cleaned name=CBaseCombatCharacter::Weapon_ClearOffhand subsys=server_and_world
// @decomp va=0x140d2a168 symbol=??_9CBaseVCallTable@@$BKKI@AA status=cleaned name=CBaseCombatCharacter::TakeWeaponNow subsys=server_and_world
// @decomp va=0x140d2a198 symbol=??_9CBaseVCallTable@@$BLNA@AA status=cleaned name=CBaseCombatCharacter::PlayerMelee_ExecutionStartAttacker subsys=server_and_world
// @decomp va=0x140d2a1c8 symbol=??_9CBaseVCallTable@@$BMAA@AA status=cleaned name=CBaseCombatCharacter::Event_LeechEnd subsys=server_and_world
// @decomp va=0x140d2a1f8 symbol=??_9CBaseVCallTable@@$BCNA@AA status=cleaned name=CBaseEntity::IsMechanical subsys=server_and_world
// @decomp va=0x140d2a228 symbol=??_9CBaseVCallTable@@$BKLA@AA status=cleaned name=CBaseCombatCharacter::GetPlayerOrNPCViewVector subsys=server_and_world
// @decomp va=0x140d2a264 symbol=??_9CBaseVCallTable@@$BLNI@AA status=cleaned name=CBaseCombatCharacter::PlayerMelee_ExecutionStartTarget subsys=server_and_world
extern "C" VCallPmf Get_InputStartTouch_1404AE3DC() { return &CBaseVCallTable::InputStartTouch; }
extern "C" VCallPmf Get_GetTitle_1404FE4AC() { return &CBaseVCallTable::GetTitle; }
extern "C" VCallPmf Get_GetBoundingMins_140D2A0F0() { return &CBaseVCallTable::GetBoundingMins; }
extern "C" VCallPmf Get_Weapon_ClearOffhand_140D2A138() { return &CBaseVCallTable::Weapon_ClearOffhand; }
extern "C" VCallPmf Get_TakeWeaponNow_140D2A168() { return &CBaseVCallTable::TakeWeaponNow; }
extern "C" VCallPmf Get_PlayerMelee_ExecutionStartAttacker_140D2A198() { return &CBaseVCallTable::PlayerMelee_ExecutionStartAttacker; }
extern "C" VCallPmf Get_Event_LeechEnd_140D2A1C8() { return &CBaseVCallTable::Event_LeechEnd; }
extern "C" VCallPmf Get_IsMechanical_140D2A1F8() { return &CBaseVCallTable::IsMechanical; }
extern "C" VCallPmf Get_GetPlayerOrNPCViewVector_140D2A228() { return &CBaseVCallTable::GetPlayerOrNPCViewVector; }
extern "C" VCallPmf Get_PlayerMelee_ExecutionStartTarget_140D2A264() { return &CBaseVCallTable::PlayerMelee_ExecutionStartTarget; }
