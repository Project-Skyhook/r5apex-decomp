// @decomp-remove-flags /GT
// @decomp-flags /GA
// Server entity factory dictionary registration for world and AI entity classes.
#include "tier0/platform.h"

namespace
{
struct Factory;
struct Dictionary
{
    virtual void Install(Factory* factory, const char* name, const char* className) = 0;
};

extern "C" Dictionary* FactoryDictionary_140E36520();
extern "C" void RegisterGroup_140D458C0();
extern "C" void RegisterGroup_140D6F920();
extern "C" void RegisterGroup_140DB6150();
extern "C" void RegisterGroup_140BD89A0();

struct Factory
{
    const void* methods;
};

struct Registration
{
    FORCEINLINE Registration(Factory& factory, const void* table, const char* name, const char* className)
    {
        factory.methods = table;
        FactoryDictionary_140E36520()->Install(&factory, name, className);
    }
};

extern "C" const u8 g_Table_CAI_BaseNPC[]; // 0x1415931E0
extern "C" const u8 g_Table_CAI_ChangeTarget[]; // 0x1415619E8
extern "C" const u8 g_Table_CAI_DynamicLink[]; // 0x141590F10
extern "C" const u8 g_Table_CAI_DynamicLinkController[]; // 0x1415964F0
extern "C" const u8 g_Table_CAI_Hint[]; // 0x1415993B8
extern "C" const u8 g_Table_CAI_NetworkManager[]; // 0x1415931B8
extern "C" const u8 g_Table_CAI_RadialLinkController[]; // 0x14159AEA8
extern "C" const u8 g_Table_CAI_SkitNode[]; // 0x141510520
extern "C" const u8 g_Table_CAI_TestHull[]; // 0x1415982A8
extern "C" const u8 g_Table_CAmbientGeneric[]; // 0x14150BBE8
extern "C" const u8 g_Table_CAssaultPoint[]; // 0x14159A488
extern "C" const u8 g_Table_CBaseAnimating[]; // 0x1415104F8
extern "C" const u8 g_Table_CBaseDMStart[]; // 0x14155C7F0
extern "C" const u8 g_Table_CBaseEntity[]; // 0x14150EE80
extern "C" const u8 g_Table_CBaseGrenade[]; // 0x1414DB5F8
extern "C" const u8 g_Table_CBaseTrigger[]; // 0x141537E28
extern "C" const u8 g_Table_CBaseViewModel[]; // 0x1414D64B8
extern "C" const u8 g_Table_CBeam[]; // 0x1414DA880
extern "C" const u8 g_Table_CBoneFollower[]; // 0x141524BB0
extern "C" const u8 g_Table_CBreakable[]; // 0x141532F78
extern "C" const u8 g_Table_CBreakableSurface[]; // 0x141520F50
extern "C" const u8 g_Table_CColorCorrection[]; // 0x14151E910
extern "C" const u8 g_Table_CCrossbowBolt[]; // 0x1415A1108
extern "C" const u8 g_Table_CDeathBoxProp[]; // 0x14153B938
extern "C" const u8 g_Table_CDropPodProp[]; // 0x14153CCF8
extern "C" const u8 g_Table_CDropPodSpawnPoint[]; // 0x141536B78
extern "C" const u8 g_Table_CDropPoint[]; // 0x14153C330
extern "C" const u8 g_Table_CDropShipSpawnPoint[]; // 0x141536AF0
extern "C" const u8 g_Table_CDynamicLight[]; // 0x14151DF90
extern "C" const u8 g_Table_CDynamicProp[]; // 0x1415469A8
extern "C" const u8 g_Table_CDynamicPropLightweight[]; // 0x141546980
extern "C" const u8 g_Table_CEnableMotionFixup[]; // 0x14153B030
extern "C" const u8 g_Table_CEntityBlocker[]; // 0x1414D80C0
extern "C" const u8 g_Table_CEntityDissolve[]; // 0x141527F10
extern "C" const u8 g_Table_CEntityLinkPage[]; // 0x141538918
extern "C" const u8 g_Table_CEnvBeam[]; // 0x14151A060
extern "C" const u8 g_Table_CEnvDropZone[]; // 0x141540240
extern "C" const u8 g_Table_CEnvExplosion[]; // 0x14152B260
extern "C" const u8 g_Table_CEnvLaser[]; // 0x1415224E8
extern "C" const u8 g_Table_CEnvLight[]; // 0x1414F8960
extern "C" const u8 g_Table_CEnvShake[]; // 0x14151D6C8
extern "C" const u8 g_Table_CEnvSoundscape[]; // 0x1415460B8
extern "C" const u8 g_Table_CEnvSoundscapeProxy[]; // 0x14153EC28
extern "C" const u8 g_Table_CEnvSoundscapeTriggerable[]; // 0x141549960
extern "C" const u8 g_Table_CEnvWind[]; // 0x1415290C0
extern "C" const u8 g_Table_CFirstPersonProxy[]; // 0x1415A3570
extern "C" const u8 g_Table_CFuncBrush[]; // 0x14151B438
extern "C" const u8 g_Table_CFuncBrushLightweight[]; // 0x14152A948
extern "C" const u8 g_Table_CFuncMoveLinear[]; // 0x14151A980
extern "C" const u8 g_Table_CGameGibManager[]; // 0x1414EB520
extern "C" const u8 g_Table_CGameOperator[]; // 0x141518348
extern "C" const u8 g_Table_CGamePlayerEquip[]; // 0x141520430
extern "C" const u8 g_Table_CGamePlayerTeam[]; // 0x141520E50
extern "C" const u8 g_Table_CGameRulesProxy[]; // 0x1414DB3A8
extern "C" const u8 g_Table_CGameText[]; // 0x1415254B8
extern "C" const u8 g_Table_CGameUIEntity[]; // 0x14151AA40
extern "C" const u8 g_Table_CGib[]; // 0x14151F228
extern "C" const u8 g_Table_CGlobalNonRewinding[]; // 0x1414DB668
extern "C" const u8 g_Table_CGrappleHook[]; // 0x1415A10A8
extern "C" const u8 g_Table_CHardPointEntity[]; // 0x141545728
extern "C" const u8 g_Table_CHardPointFrontierEntity[]; // 0x141548E68
extern "C" const u8 g_Table_CHealthKit[]; // 0x1414F6CC0
extern "C" const u8 g_Table_CHumanSizeNPCSpawnPoint[]; // 0x141543120
extern "C" const u8 g_Table_CHumanSpawnPoint[]; // 0x141537FB0
extern "C" const u8 g_Table_CImportantOnEntSound[]; // 0x141552B70
extern "C" const u8 g_Table_CInfoCameraLink[]; // 0x14152B238
extern "C" const u8 g_Table_CInfoIntermission[]; // 0x141531510
extern "C" const u8 g_Table_CInfoPlacementHelper[]; // 0x14159C838
extern "C" const u8 g_Table_CInfoTarget[]; // 0x1414D89F0
extern "C" const u8 g_Table_CInfoTargetMinimap[]; // 0x1414DA7B8
extern "C" const u8 g_Table_CLight[]; // 0x1414F77F8
extern "C" const u8 g_Table_CMessageEntity[]; // 0x14151E938
extern "C" const u8 g_Table_CMissile[]; // 0x1415A5F88
extern "C" const u8 g_Table_CMovementSpeedMod[]; // 0x141545768
extern "C" const u8 g_Table_CMovieDisplay[]; // 0x14151AA68
extern "C" const u8 g_Table_CNPCProwlerSpawnPoint[]; // 0x141540B68
extern "C" const u8 g_Table_CNPC_Bullseye[]; // 0x14159C1E0
extern "C" const u8 g_Table_CNPC_Drone[]; // 0x14151D6A0
extern "C" const u8 g_Table_CNPC_Dropship[]; // 0x14151D5D8
extern "C" const u8 g_Table_CNPC_Flyer[]; // 0x14151A038
extern "C" const u8 g_Table_CNPC_Goliath[]; // 0x141518240
extern "C" const u8 g_Table_CNPC_Gunship[]; // 0x141520CF8
extern "C" const u8 g_Table_CNPC_Marvin[]; // 0x1415AC228
extern "C" const u8 g_Table_CNPC_MeleeOnly[]; // 0x141518308
extern "C" const u8 g_Table_CNPC_Pilot[]; // 0x1415AD410
extern "C" const u8 g_Table_CNPC_SentryTurret[]; // 0x1415B2C08
extern "C" const u8 g_Table_CNPC_Soldier[]; // 0x1415AF2F0
extern "C" const u8 g_Table_CNPC_Spectre[]; // 0x1415AF2C8
extern "C" const u8 g_Table_CNPC_SuperSpectre[]; // 0x141522510
extern "C" const u8 g_Table_CNPC_Titan[]; // 0x1415B0098
extern "C" const u8 g_Table_CNodeEnt[]; // 0x141596E50
extern "C" const u8 g_Table_CNullEntity[]; // 0x141535900
extern "C" const u8 g_Table_CParticleSystem[]; // 0x1415221D8
extern "C" const u8 g_Table_CPathCorner[]; // 0x1415182E0
extern "C" const u8 g_Table_CPathCornerCrash[]; // 0x141533EA0
extern "C" const u8 g_Table_CPathTrack[]; // 0x141516F70
extern "C" const u8 g_Table_CPatrolPath[]; // 0x141520EF8
extern "C" const u8 g_Table_CPhysBox[]; // 0x141556C00
extern "C" const u8 g_Table_CPhysExplosion[]; // 0x14155C7C8
extern "C" const u8 g_Table_CPhysImpact[]; // 0x141536B18
extern "C" const u8 g_Table_CPhysicsEntitySolver[]; // 0x14154FE00
extern "C" const u8 g_Table_CPhysicsNPCSolver[]; // 0x141560820
extern "C" const u8 g_Table_CPhysicsProp[]; // 0x14153EF18
extern "C" const u8 g_Table_CPlayerResource[]; // 0x14153C3D0
extern "C" const u8 g_Table_CPlayerTasklist[]; // 0x1414EF9E8
extern "C" const u8 g_Table_CPlayerVehicle[]; // 0x14153C358
extern "C" const u8 g_Table_CPlayerWaypoint[]; // 0x1414F5B68
extern "C" const u8 g_Table_CPointBroadcastClientCommand[]; // 0x141518268
extern "C" const u8 g_Table_CPointCamera[]; // 0x1415374A8
extern "C" const u8 g_Table_CPointClientCommand[]; // 0x14152A920
extern "C" const u8 g_Table_CPointEntity[]; // 0x14153D738
extern "C" const u8 g_Table_CPointPlayerMoveConstraint[]; // 0x14155A180
extern "C" const u8 g_Table_CPointServerCommand[]; // 0x14151D678
extern "C" const u8 g_Table_CPointSpotlight[]; // 0x1415388F0
extern "C" const u8 g_Table_CPointTemplate[]; // 0x14153EE70
extern "C" const u8 g_Table_CPortal_PointPush[]; // 0x14159DA78
extern "C" const u8 g_Table_CPostProcessController[]; // 0x141556B88
extern "C" const u8 g_Table_CPredictedFirstPersonProxy[]; // 0x1415A6A50
extern "C" const u8 g_Table_CPropDoor[]; // 0x1414DC158
extern "C" const u8 g_Table_CPropSurvival[]; // 0x141549838
extern "C" const u8 g_Table_CPushable[]; // 0x1415181E8
extern "C" const u8 g_Table_CRevertSaved[]; // 0x141556B60
extern "C" const u8 g_Table_CRopeKeyframe[]; // 0x141563530
extern "C" const u8 g_Table_CScriptMover[]; // 0x1414EDD80
extern "C" const u8 g_Table_CScriptMoverTrainNode[]; // 0x1414EB3E8
extern "C" const u8 g_Table_CScriptNetDataGlobal[]; // 0x1414F1638
extern "C" const u8 g_Table_CScriptNetData_SNDC_DEATH_BOX[]; // 0x1414F2BA0
extern "C" const u8 g_Table_CScriptNetData_SNDC_GLOBAL[]; // 0x1414F1610
extern "C" const u8 g_Table_CScriptNetData_SNDC_PLAYER_EXCLUSIVE[]; // 0x1414F03D8
extern "C" const u8 g_Table_CScriptNetData_SNDC_PLAYER_GLOBAL[]; // 0x1414EB588
extern "C" const u8 g_Table_CScriptNetData_SNDC_TITAN_SOUL[]; // 0x1414EB4B8
extern "C" const u8 g_Table_CScriptProp[]; // 0x14154FDD8
extern "C" const u8 g_Table_CScriptTraceVolume[]; // 0x1415A6990
extern "C" const u8 g_Table_CSearchPath[]; // 0x14151A088
extern "C" const u8 g_Table_CShieldProp[]; // 0x14154E310
extern "C" const u8 g_Table_CSimplePhysicsBrush[]; // 0x14154FE40
extern "C" const u8 g_Table_CSimplePhysicsProp[]; // 0x14155C818
extern "C" const u8 g_Table_CSkyCamera[]; // 0x14153EF68
extern "C" const u8 g_Table_CSkyboxSwapper[]; // 0x14154CFE8
extern "C" const u8 g_Table_CSoundEnt[]; // 0x14153EEB0
extern "C" const u8 g_Table_CSpawnPointFlag[]; // 0x14153ED88
extern "C" const u8 g_Table_CSpawner[]; // 0x14153C3A8
extern "C" const u8 g_Table_CSpotlightEnd[]; // 0x141543AE0
extern "C" const u8 g_Table_CSprite[]; // 0x1414F0370
extern "C" const u8 g_Table_CSpriteOriented[]; // 0x1414EDD58
extern "C" const u8 g_Table_CStatusEffectPlugin[]; // 0x1414F3D98
extern "C" const u8 g_Table_CTeam[]; // 0x141564850
extern "C" const u8 g_Table_CTeamSpawnPoint[]; // 0x14154D9B0
extern "C" const u8 g_Table_CTeamVehicleSpawnPoint[]; // 0x141564828
extern "C" const u8 g_Table_CTempEntTester[]; // 0x141522310
extern "C" const u8 g_Table_CTitanSoul[]; // 0x1415B09E0
extern "C" const u8 g_Table_CTitanSpawnPoint[]; // 0x141565388
extern "C" const u8 g_Table_CTraverseRef[]; // 0x141596380
extern "C" const u8 g_Table_CTriggerAutoCrouch[]; // 0x141536AC8
extern "C" const u8 g_Table_CTriggerBrush[]; // 0x14151E960
extern "C" const u8 g_Table_CTriggerCamera[]; // 0x14155A148
extern "C" const u8 g_Table_CTriggerCylinder[]; // 0x14154A258
extern "C" const u8 g_Table_CTriggerCylinderHeavy[]; // 0x141565360
extern "C" const u8 g_Table_CTriggerGravity[]; // 0x14153B058
extern "C" const u8 g_Table_CTriggerHurt[]; // 0x141552A98
extern "C" const u8 g_Table_CTriggerImpact[]; // 0x14154D9D8
extern "C" const u8 g_Table_CTriggerLocation[]; // 0x14153EF90
extern "C" const u8 g_Table_CTriggerLocationSP[]; // 0x141556288
extern "C" const u8 g_Table_CTriggerLook[]; // 0x14153EED8
extern "C" const u8 g_Table_CTriggerMultiple[]; // 0x141551020
extern "C" const u8 g_Table_CTriggerNoGrapple[]; // 0x14153E1A8
extern "C" const u8 g_Table_CTriggerNoZipline[]; // 0x141555058
extern "C" const u8 g_Table_CTriggerOnce[]; // 0x141556260
extern "C" const u8 g_Table_CTriggerPlayerMovement[]; // 0x141564988
extern "C" const u8 g_Table_CTriggerPointGravity[]; // 0x14154FE80
extern "C" const u8 g_Table_CTriggerProximity[]; // 0x14155AB68
extern "C" const u8 g_Table_CTriggerPush[]; // 0x14154BC98
extern "C" const u8 g_Table_CTriggerRemove[]; // 0x14155C7A0
extern "C" const u8 g_Table_CTriggerSlip[]; // 0x1414F1768
extern "C" const u8 g_Table_CTriggerSoundscape[]; // 0x141539E08
extern "C" const u8 g_Table_CTriggerTeleport[]; // 0x14153D7B0
extern "C" const u8 g_Table_CTriggerViewProxy[]; // 0x14153C380
extern "C" const u8 g_Table_CTriggerWind[]; // 0x14153CDE8
extern "C" const u8 g_Table_CTurret[]; // 0x1415A8600
extern "C" const u8 g_Table_CVGuiScreen[]; // 0x14154FEA8
extern "C" const u8 g_Table_CVortexSphere[]; // 0x1415A3FD0
extern "C" const u8 g_Table_CWallrunCurve[]; // 0x1415A8628
extern "C" const u8 g_Table_CWaterLODControl[]; // 0x14153D760
extern "C" const u8 g_Table_CWeaponX[]; // 0x1415AB178
extern "C" const u8 g_Table_CWindowHint[]; // 0x1415A73A8
extern "C" const u8 g_Table_CWindowPane[]; // 0x14151AA90
extern "C" const u8 g_Table_CWorld[]; // 0x14155FF40
extern "C" const u8 g_Table_CWorldItem[]; // 0x14152B298
extern "C" const u8 g_Table_CZipline[]; // 0x1415A6A28
extern "C" const u8 g_Table_CZiplineEnd[]; // 0x1415A8F30
extern "C" const u8 g_Table_DoorMover[]; // 0x1414EDDE8
extern "C" const u8 g_Table_ScriptMoverLightweight[]; // 0x1414F0400

extern "C" Factory g_Factory_script_net_data_SNDC_GLOBAL; // 0x142870DC0
extern "C" Factory g_Factory_script_net_data_SNDC_PLAYER_GLOBAL; // 0x142871888
extern "C" Factory g_Factory_script_net_data_SNDC_PLAYER_EXCLUSIVE; // 0x1428719E8
extern "C" Factory g_Factory_script_net_data_SNDC_TITAN_SOUL; // 0x142871788
extern "C" Factory g_Factory_script_net_data_SNDC_DEATH_BOX; // 0x142870788
extern "C" Factory g_Factory_base_npc; // 0x14287A260
extern "C" Factory g_Factory_assault_assaultpoint; // 0x14287A298
extern "C" Factory g_Factory_info_node_link_controller; // 0x14287A588
extern "C" Factory g_Factory_info_node_link; // 0x14287A818
extern "C" Factory g_Factory_info_radial_link_controller; // 0x14287A000
extern "C" Factory g_Factory_ai_hint; // 0x14287A7D8
extern "C" Factory g_Factory_info_hint; // 0x14287A1F0
extern "C" Factory g_Factory_info_node; // 0x14287A600
extern "C" Factory g_Factory_info_node_hint; // 0x14287A2F0
extern "C" Factory g_Factory_info_node_air; // 0x14287A258
extern "C" Factory g_Factory_info_node_air_hint; // 0x14287A598
extern "C" Factory g_Factory_info_node_climb; // 0x14287A698
extern "C" Factory g_Factory_info_node_cover_left; // 0x14287A390
extern "C" Factory g_Factory_info_node_cover_right; // 0x14287A810
extern "C" Factory g_Factory_info_node_cover_stand; // 0x14287A388
extern "C" Factory g_Factory_info_node_cover_crouch; // 0x142879FC8
extern "C" Factory g_Factory_info_node_cover_vantage; // 0x14287A068
extern "C" Factory g_Factory_info_node_sniper; // 0x14287A6E0
extern "C" Factory g_Factory_info_node_safe_hint; // 0x14287A590
extern "C" Factory g_Factory_traverse; // 0x14287A6A0
extern "C" Factory g_Factory_aitesthull; // 0x14287A4B8
extern "C" Factory g_Factory_info_frontline; // 0x14287A6D8
extern "C" Factory g_Factory_ai_network; // 0x14287A4F0
extern "C" Factory g_Factory_ai_skit_node; // 0x142872DA8
extern "C" Factory g_Factory_ambient_generic; // 0x1428728A8
extern "C" Factory g_Factory_base_animating; // 0x142873248
extern "C" Factory g_Factory_base_entity; // 0x142872CD8
extern "C" Factory g_Factory_point_clientcommand; // 0x142873588
extern "C" Factory g_Factory_point_servercommand; // 0x142873CC8
extern "C" Factory g_Factory_point_broadcastclientcommand; // 0x142873D40
extern "C" Factory g_Factory_color_correction; // 0x142873AF8
extern "C" Factory g_Factory_light_dynamic; // 0x1428737D0
extern "C" Factory g_Factory_env_wind; // 0x142873FA0
extern "C" Factory g_Factory_env_entity_dissolver; // 0x142874010
extern "C" Factory g_Factory_info_placement_helper; // 0x14287A8B8
extern "C" Factory g_Factory_env_beam; // 0x142873E50
extern "C" Factory g_Factory_env_laser; // 0x142874008
extern "C" Factory g_Factory_env_shake; // 0x1428739E8
extern "C" Factory g_Factory_te_tester; // 0x1428738A0
extern "C" Factory g_Factory_env_explosion; // 0x142873C38
extern "C" Factory g_Factory_func_breakable; // 0x142873938
extern "C" Factory g_Factory_func_pushable; // 0x1428735F8
extern "C" Factory g_Factory_window_pane; // 0x142873600
extern "C" Factory g_Factory_func_breakable_surf; // 0x142873940
extern "C" Factory g_Factory_func_movelinear; // 0x142873810
extern "C" Factory g_Factory_game_ui; // 0x142873880
extern "C" Factory g_Factory_game_operator; // 0x142873658
extern "C" Factory g_Factory_gib; // 0x142873F98
extern "C" Factory g_Factory_item_healthcore; // 0x142872510
extern "C" Factory g_Factory_item_titan_battery; // 0x142872520
extern "C" Factory g_Factory_item_flag; // 0x142872528
extern "C" Factory g_Factory_item_bomb; // 0x142872518
extern "C" Factory g_Factory_item_powerup; // 0x142872530
extern "C" Factory g_Factory_item_blackbox; // 0x142872508
extern "C" Factory g_Factory_npc_bullseye; // 0x14287A850
extern "C" Factory g_Factory_info_camera_link; // 0x142873C40
extern "C" Factory g_Factory_info_intermission; // 0x142873D08
extern "C" Factory g_Factory_world_items; // 0x142873CD0
extern "C" Factory g_Factory_light; // 0x142872570
extern "C" Factory g_Factory_light_spot; // 0x142872568
extern "C" Factory g_Factory_light_environment; // 0x142872578
extern "C" Factory g_Factory_game_text; // 0x142873C48
extern "C" Factory g_Factory_game_player_equip; // 0x142873B68
extern "C" Factory g_Factory_game_player_team; // 0x142873888
extern "C" Factory g_Factory_point_message; // 0x1428736D8
extern "C" Factory g_Factory_func_brush; // 0x142873C50
extern "C" Factory g_Factory_func_brush_lightweight; // 0x142873808
extern "C" Factory g_Factory_trigger_brush; // 0x142873668
extern "C" Factory g_Factory_npc_operator; // 0x142873DE8
extern "C" Factory g_Factory_npc_drone; // 0x142873890
extern "C" Factory g_Factory_npc_drone_worker; // 0x142873B60
extern "C" Factory g_Factory_npc_drone_cloak; // 0x142873EF0
extern "C" Factory g_Factory_npc_gunship_scripted; // 0x1428739E0
extern "C" Factory g_Factory_npc_flyer; // 0x142873898
extern "C" Factory g_Factory_npc_gunship; // 0x142873590
extern "C" Factory g_Factory_npc_prowler; // 0x142873C88
extern "C" Factory g_Factory_npc_goliath; // 0x142873D48
extern "C" Factory g_Factory_npc_frag_drone; // 0x142874018
extern "C" Factory g_Factory_npc_super_spectre; // 0x142873F60
extern "C" Factory g_Factory_info_particle_system; // 0x142873F28
extern "C" Factory g_Factory_path_corner; // 0x142873818
extern "C" Factory g_Factory_path_patrol_point; // 0x142873D50
extern "C" Factory g_Factory_path_search_point; // 0x1428739F0
extern "C" Factory g_Factory_path_corner_crash; // 0x142873A28
extern "C" Factory g_Factory_search_path; // 0x142873C90
extern "C" Factory g_Factory_patrol_path; // 0x142873E88
extern "C" Factory g_Factory_path_track; // 0x1428739A8
extern "C" Factory g_Factory_phys_bone_follower; // 0x1428736A0
extern "C" Factory g_Factory_physics_npc_solver; // 0x142875180
extern "C" Factory g_Factory_physics_entity_solver; // 0x1428755C0
extern "C" Factory g_Factory_func_physbox; // 0x142874D68
extern "C" Factory g_Factory_env_physexplosion; // 0x142879798
extern "C" Factory g_Factory_env_physimpact; // 0x142879A90
extern "C" Factory g_Factory_simple_physics_brush; // 0x1428742E8
extern "C" Factory g_Factory_simple_physics_prop; // 0x142875188
extern "C" Factory g_Factory_player_loadsaved; // 0x1428750E0
extern "C" Factory g_Factory_player_speedmod; // 0x142879DD0
extern "C" Factory g_Factory_player_manager; // 0x1428749F8
extern "C" Factory g_Factory_point_camera; // 0x142874FD0
extern "C" Factory g_Factory_point_playermoveconstraint; // 0x142879B38
extern "C" Factory g_Factory_point_spotlight; // 0x1428754F8
extern "C" Factory g_Factory_point_template; // 0x142879E88
extern "C" Factory g_Factory_point_template_droppod; // 0x142879C18
extern "C" Factory g_Factory_env_dropzone; // 0x1428751D8
extern "C" Factory g_Factory_point_droppoint; // 0x142874920
extern "C" Factory g_Factory_point_push; // 0x14287A8C0
extern "C" Factory g_Factory_postprocess_controller; // 0x142874918
extern "C" Factory g_Factory_point_enable_motion_fixup; // 0x142874A38
extern "C" Factory g_Factory_dynamic_prop; // 0x142874758
extern "C" Factory g_Factory_prop_dynamic; // 0x1428751E0
extern "C" Factory g_Factory_prop_dynamic_lightweight; // 0x1428751D0
extern "C" Factory g_Factory_prop_survival; // 0x142879C88
extern "C" Factory g_Factory_prop_weapon_rack; // 0x142875608
extern "C" Factory g_Factory_prop_exfil_panel; // 0x1428753A8
extern "C" Factory g_Factory_prop_refuel_pump; // 0x142874298
extern "C" Factory g_Factory_prop_dynamic_override; // 0x1428755B8
extern "C" Factory g_Factory_prop_control_panel; // 0x142874460
extern "C" Factory g_Factory_prop_script; // 0x142875460
extern "C" Factory g_Factory_prop_death_box; // 0x142879F28
extern "C" Factory g_Factory_prop_shield; // 0x142874720
extern "C" Factory g_Factory_info_spawnpoint_control_panel; // 0x1428746E8
extern "C" Factory g_Factory_info_spawnpoint_marvin_barrel; // 0x1428744D8
extern "C" Factory g_Factory_prop_droppod; // 0x142879A88
extern "C" Factory g_Factory_physics_prop; // 0x142874F98
extern "C" Factory g_Factory_prop_physics; // 0x1428797A0
extern "C" Factory g_Factory_prop_physics_override; // 0x1428796F0
extern "C" Factory g_Factory_npc_marvin; // 0x14287B760
extern "C" Factory g_Factory_npc_soldier; // 0x14287B798
extern "C" Factory g_Factory_npc_support; // 0x14287B790
extern "C" Factory g_Factory_npc_anchor; // 0x14287B7E0
extern "C" Factory g_Factory_npc_bish; // 0x14287B7A0
extern "C" Factory g_Factory_npc_sarah; // 0x14287B780
extern "C" Factory g_Factory_npc_saito; // 0x14287B778
extern "C" Factory g_Factory_npc_spectre; // 0x14287B7E8
extern "C" Factory g_Factory_npc_stalker; // 0x14287B788
extern "C" Factory g_Factory_npc_spider; // 0x142873660
extern "C" Factory g_Factory_npc_dummie; // 0x14287B768
extern "C" Factory g_Factory_npc_pilot; // 0x14287B7D8
extern "C" Factory g_Factory_npc_pilot_elite; // 0x14287B770
extern "C" Factory g_Factory_npc_titan; // 0x14287B880
extern "C" Factory g_Factory_titan_soul; // 0x14287B8B8
extern "C" Factory g_Factory_npc_turret_sentry; // 0x14287B8C8
extern "C" Factory g_Factory_npc_turret_mega; // 0x14287B8C0
extern "C" Factory g_Factory_move_rope; // 0x142874FD8
extern "C" Factory g_Factory_keyframe_rope; // 0x142879EF0
extern "C" Factory g_Factory_skybox_swapper; // 0x142879878
extern "C" Factory g_Factory_sky_camera; // 0x142875220
extern "C" Factory g_Factory_soundent; // 0x142875510
extern "C" Factory g_Factory_env_soundscape_proxy; // 0x142875170
extern "C" Factory g_Factory_env_soundscape; // 0x142874F90
extern "C" Factory g_Factory_env_soundscape_triggerable; // 0x142874DD0
extern "C" Factory g_Factory_trigger_soundscape; // 0x142875198
extern "C" Factory g_Factory_spawner; // 0x1428742A0
extern "C" Factory g_Factory_spotlight_end; // 0x142874458
extern "C" Factory g_Factory_info_null; // 0x142874A30
extern "C" Factory g_Factory_info_lightprobe; // 0x142874168
extern "C" Factory g_Factory_info_player_deathmatch; // 0x142874468
extern "C" Factory g_Factory_info_player_start; // 0x142874BD8
extern "C" Factory g_Factory_info_landmark; // 0x142879B30
extern "C" Factory g_Factory_info_hardpoint; // 0x142874050
extern "C" Factory g_Factory_info_hardpoint_frontier; // 0x142879DB8
extern "C" Factory g_Factory_team_manager; // 0x1428750F0
extern "C" Factory g_Factory_info_player_teamspawn; // 0x142875058
extern "C" Factory g_Factory_info_vehicle_groundspawn; // 0x142874E78
extern "C" Factory g_Factory_info_spawnpoint_dropship; // 0x1428755F8
extern "C" Factory g_Factory_info_spawnpoint_dropship_start; // 0x1428798F8
extern "C" Factory g_Factory_info_spawnpoint_marvin; // 0x1428742A8
extern "C" Factory g_Factory_info_spawnpoint_spectre; // 0x142875580
extern "C" Factory g_Factory_info_spawnpoint_prowler; // 0x142879D40
extern "C" Factory g_Factory_info_spawnpoint_droppod; // 0x142875168
extern "C" Factory g_Factory_info_spawnpoint_droppod_start; // 0x1428750D8
extern "C" Factory g_Factory_info_spawnpoint_human; // 0x1428741D0
extern "C" Factory g_Factory_info_spawnpoint_human_start; // 0x142874D30
extern "C" Factory g_Factory_info_spawnpoint_turret; // 0x142875218
extern "C" Factory g_Factory_info_spawnpoint_mega_turret; // 0x142874F28
extern "C" Factory g_Factory_info_spawnpoint_titan; // 0x142874870
extern "C" Factory g_Factory_info_spawnpoint_titan_start; // 0x142875508
extern "C" Factory g_Factory_info_replacement_titan_spawn; // 0x142874838
extern "C" Factory g_Factory_info_spawnpoint_flag; // 0x142875420
extern "C" Factory g_Factory_trigger; // 0x142874CA0
extern "C" Factory g_Factory_trigger_remove; // 0x142875368
extern "C" Factory g_Factory_trigger_hurt; // 0x1428744D0
extern "C" Factory g_Factory_trigger_multiple; // 0x142875600
extern "C" Factory g_Factory_trigger_startpoint; // 0x142874BC8
extern "C" Factory g_Factory_trigger_spawn; // 0x142879AC8
extern "C" Factory g_Factory_trigger_flag_set; // 0x142874830
extern "C" Factory g_Factory_trigger_flag_clear; // 0x142879888
extern "C" Factory g_Factory_trigger_capture_point; // 0x1428740C0
extern "C" Factory g_Factory_trigger_player_flashlight_zone; // 0x142879C90
extern "C" Factory g_Factory_trigger_player_flashlight_on; // 0x142874D28
extern "C" Factory g_Factory_trigger_player_flashlight_off; // 0x142874BD0
extern "C" Factory g_Factory_trigger_weaponless; // 0x142879E80
extern "C" Factory g_Factory_trigger_door; // 0x142879C98
extern "C" Factory g_Factory_trigger_hardpoint; // 0x142879D48
extern "C" Factory g_Factory_trigger_indoor_area; // 0x1428750E8
extern "C" Factory g_Factory_trigger_out_of_bounds; // 0x142879D08
extern "C" Factory g_Factory_trigger_mp_spawn_zone; // 0x142879DD8
extern "C" Factory g_Factory_trigger_once; // 0x142875518
extern "C" Factory g_Factory_trigger_look; // 0x142875458
extern "C" Factory g_Factory_trigger_push; // 0x142879DC8
extern "C" Factory g_Factory_trigger_teleport; // 0x142879FC0
extern "C" Factory g_Factory_trigger_slip; // 0x142872378
extern "C" Factory g_Factory_info_teleport_destination; // 0x142875100
extern "C" Factory g_Factory_trigger_gravity; // 0x142875418
extern "C" Factory g_Factory_ai_changetarget; // 0x1428750D0
extern "C" Factory g_Factory_point_viewcontrol; // 0x1428753B0
extern "C" Factory g_Factory_point_viewproxy; // 0x142874D20
extern "C" Factory g_Factory_trigger_proximity; // 0x1428753A0
extern "C" Factory g_Factory_logic_proximity; // 0x1428750F8
extern "C" Factory g_Factory_trigger_wind; // 0x142874798
extern "C" Factory g_Factory_trigger_impact; // 0x142874CA8
extern "C" Factory g_Factory_trigger_playermovement; // 0x142874EB0
extern "C" Factory g_Factory_trigger_auto_crouch; // 0x142874760
extern "C" Factory g_Factory_trigger_location; // 0x142879BA8
extern "C" Factory g_Factory_trigger_location_sp; // 0x142879A20
extern "C" Factory g_Factory_trigger_no_grapple; // 0x142875178
extern "C" Factory g_Factory_trigger_no_zipline; // 0x142879B70
extern "C" Factory g_Factory_trigger_cylinder; // 0x1428742E0
extern "C" Factory g_Factory_trigger_cylinder_heavy; // 0x142875190
extern "C" Factory g_Factory_trigger_point_gravity; // 0x142875500
extern "C" Factory g_Factory_water_lod_control; // 0x142874CE0
extern "C" Factory g_Factory_worldspawn; // 0x142879DC0
extern "C" Factory g_Factory_entity_link_page; // 0x142874CE8
extern "C" Factory g_Factory_grenade; // 0x14286FF48
extern "C" Factory g_Factory_viewmodel; // 0x14286F0A8
extern "C" Factory g_Factory_info_target; // 0x14286EE78
extern "C" Factory g_Factory_script_ref; // 0x14286F298
extern "C" Factory g_Factory_script_startpoint; // 0x14286FF40
extern "C" Factory g_Factory_script_marvin_job; // 0x14286EC58
extern "C" Factory g_Factory_script_ref_minimap; // 0x14286FD70
extern "C" Factory g_Factory_beam; // 0x1428702F8
extern "C" Factory g_Factory_entity_blocker; // 0x14286FD68
extern "C" Factory g_Factory_gamerules; // 0x142870028
extern "C" Factory g_Factory_global_non_rewinding; // 0x14286FF38
extern "C" Factory g_Factory_player_waypoint; // 0x142871FF8
extern "C" Factory g_Factory_game_gib_manager; // 0x142871088
extern "C" Factory g_Factory_first_person_proxy; // 0x14287B498
extern "C" Factory g_Factory_predicted_first_person_proxy; // 0x14287B268
extern "C" Factory g_Factory_func_window_hint; // 0x14287B1F0
extern "C" Factory g_Factory_func_wallrun_curve; // 0x14287B458
extern "C" Factory g_Factory_grapple_hook; // 0x14287A998
extern "C" Factory g_Factory_trace_volume; // 0x14287B348
extern "C" Factory g_Factory_turret; // 0x14287B490
extern "C" Factory g_Factory_vortex_sphere; // 0x14287AA68
extern "C" Factory g_Factory_crossbow_bolt; // 0x14287AE68
extern "C" Factory g_Factory_rpg_missile; // 0x14287AC40
extern "C" Factory g_Factory_weaponx; // 0x14287B728
extern "C" Factory g_Factory_zipline; // 0x14287B1B8
extern "C" Factory g_Factory_zipline_end; // 0x14287AC38
extern "C" Factory g_Factory_script_net_data_global; // 0x142871890
extern "C" Factory g_Factory_script_mover; // 0x142870CE8
extern "C" Factory g_Factory_script_mover_lightweight; // 0x142871F38
extern "C" Factory g_Factory_script_mover_train_node; // 0x1428711F8
extern "C" Factory g_Factory_door_mover; // 0x142872308
extern "C" Factory g_Factory_prop_door; // 0x14286F378
extern "C" Factory g_Factory_env_sprite; // 0x142871F40
extern "C" Factory g_Factory_env_sprite_oriented; // 0x142870718
extern "C" Factory g_Factory_status_effect_plugin; // 0x142871158
extern "C" Factory g_Factory_player_tasklist; // 0x142872168
extern "C" Factory g_Factory_player_vehicle; // 0x142874FE0
extern "C" Factory g_Factory_important_on_ent_sound; // 0x142879E78
extern "C" Factory g_Factory_vgui_screen; // 0x142879880
extern "C" Factory g_Factory_vgui_screen_team; // 0x1428750C8
extern "C" Factory g_Factory_vgui_movie_display; // 0x142873BD0
}

#define REGISTER_ENTITY(name, type) \
    static Registration installed_##name(g_Factory_##name, g_Table_##type, #name, #type)

// @decomp va=0x140d396d0 symbol=RegisterServerEntityFactories_140D396D0 status=cleaned name=ServerEntityFactories::RegisterAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterServerEntityFactories_140D396D0()
{
    REGISTER_ENTITY(script_net_data_SNDC_GLOBAL, CScriptNetData_SNDC_GLOBAL);
    REGISTER_ENTITY(script_net_data_SNDC_PLAYER_GLOBAL, CScriptNetData_SNDC_PLAYER_GLOBAL);
    REGISTER_ENTITY(script_net_data_SNDC_PLAYER_EXCLUSIVE, CScriptNetData_SNDC_PLAYER_EXCLUSIVE);
    REGISTER_ENTITY(script_net_data_SNDC_TITAN_SOUL, CScriptNetData_SNDC_TITAN_SOUL);
    REGISTER_ENTITY(script_net_data_SNDC_DEATH_BOX, CScriptNetData_SNDC_DEATH_BOX);
    REGISTER_ENTITY(base_npc, CAI_BaseNPC);
    REGISTER_ENTITY(assault_assaultpoint, CAssaultPoint);
    REGISTER_ENTITY(info_node_link_controller, CAI_DynamicLinkController);
    REGISTER_ENTITY(info_node_link, CAI_DynamicLink);
    REGISTER_ENTITY(info_radial_link_controller, CAI_RadialLinkController);
    REGISTER_ENTITY(ai_hint, CAI_Hint);
    REGISTER_ENTITY(info_hint, CNodeEnt);
    REGISTER_ENTITY(info_node, CNodeEnt);
    REGISTER_ENTITY(info_node_hint, CNodeEnt);
    REGISTER_ENTITY(info_node_air, CNodeEnt);
    REGISTER_ENTITY(info_node_air_hint, CNodeEnt);
    REGISTER_ENTITY(info_node_climb, CNodeEnt);
    REGISTER_ENTITY(info_node_cover_left, CNodeEnt);
    REGISTER_ENTITY(info_node_cover_right, CNodeEnt);
    REGISTER_ENTITY(info_node_cover_stand, CNodeEnt);
    REGISTER_ENTITY(info_node_cover_crouch, CNodeEnt);
    REGISTER_ENTITY(info_node_cover_vantage, CNodeEnt);
    REGISTER_ENTITY(info_node_sniper, CNodeEnt);
    REGISTER_ENTITY(info_node_safe_hint, CNodeEnt);
    REGISTER_ENTITY(traverse, CTraverseRef);
    REGISTER_ENTITY(aitesthull, CAI_TestHull);
    REGISTER_ENTITY(info_frontline, CPointEntity);
    REGISTER_ENTITY(ai_network, CAI_NetworkManager);
    REGISTER_ENTITY(ai_skit_node, CAI_SkitNode);
    REGISTER_ENTITY(ambient_generic, CAmbientGeneric);
    REGISTER_ENTITY(base_animating, CBaseAnimating);
    REGISTER_ENTITY(base_entity, CBaseEntity);
    REGISTER_ENTITY(point_clientcommand, CPointClientCommand);
    REGISTER_ENTITY(point_servercommand, CPointServerCommand);
    REGISTER_ENTITY(point_broadcastclientcommand, CPointBroadcastClientCommand);
    REGISTER_ENTITY(color_correction, CColorCorrection);
    REGISTER_ENTITY(light_dynamic, CDynamicLight);
    REGISTER_ENTITY(env_wind, CEnvWind);
    REGISTER_ENTITY(env_entity_dissolver, CEntityDissolve);
    REGISTER_ENTITY(info_placement_helper, CInfoPlacementHelper);
    REGISTER_ENTITY(env_beam, CEnvBeam);
    REGISTER_ENTITY(env_laser, CEnvLaser);
    REGISTER_ENTITY(env_shake, CEnvShake);
    RegisterGroup_140D458C0();
    REGISTER_ENTITY(te_tester, CTempEntTester);
    REGISTER_ENTITY(env_explosion, CEnvExplosion);
    REGISTER_ENTITY(func_breakable, CBreakable);
    REGISTER_ENTITY(func_pushable, CPushable);
    REGISTER_ENTITY(window_pane, CWindowPane);
    REGISTER_ENTITY(func_breakable_surf, CBreakableSurface);
    REGISTER_ENTITY(func_movelinear, CFuncMoveLinear);
    REGISTER_ENTITY(game_ui, CGameUIEntity);
    REGISTER_ENTITY(game_operator, CGameOperator);
    REGISTER_ENTITY(gib, CGib);
    REGISTER_ENTITY(item_healthcore, CHealthKit);
    REGISTER_ENTITY(item_titan_battery, CHealthKit);
    REGISTER_ENTITY(item_flag, CHealthKit);
    REGISTER_ENTITY(item_bomb, CHealthKit);
    REGISTER_ENTITY(item_powerup, CHealthKit);
    REGISTER_ENTITY(item_blackbox, CHealthKit);
    REGISTER_ENTITY(npc_bullseye, CNPC_Bullseye);
    REGISTER_ENTITY(info_camera_link, CInfoCameraLink);
    REGISTER_ENTITY(info_intermission, CInfoIntermission);
    REGISTER_ENTITY(world_items, CWorldItem);
    REGISTER_ENTITY(light, CLight);
    REGISTER_ENTITY(light_spot, CLight);
    REGISTER_ENTITY(light_environment, CEnvLight);
    REGISTER_ENTITY(game_text, CGameText);
    REGISTER_ENTITY(game_player_equip, CGamePlayerEquip);
    REGISTER_ENTITY(game_player_team, CGamePlayerTeam);
    REGISTER_ENTITY(point_message, CMessageEntity);
    REGISTER_ENTITY(func_brush, CFuncBrush);
    REGISTER_ENTITY(func_brush_lightweight, CFuncBrushLightweight);
    REGISTER_ENTITY(trigger_brush, CTriggerBrush);
    REGISTER_ENTITY(npc_operator, CNPC_Drone);
    REGISTER_ENTITY(npc_drone, CNPC_Drone);
    REGISTER_ENTITY(npc_drone_worker, CNPC_Drone);
    REGISTER_ENTITY(npc_drone_cloak, CNPC_Drone);
    RegisterGroup_140D6F920();
    REGISTER_ENTITY(npc_gunship_scripted, CNPC_Dropship);
    REGISTER_ENTITY(npc_flyer, CNPC_Flyer);
    REGISTER_ENTITY(npc_gunship, CNPC_Gunship);
    REGISTER_ENTITY(npc_prowler, CNPC_MeleeOnly);
    REGISTER_ENTITY(npc_goliath, CNPC_Goliath);
    REGISTER_ENTITY(npc_frag_drone, CNPC_MeleeOnly);
    REGISTER_ENTITY(npc_super_spectre, CNPC_SuperSpectre);
    REGISTER_ENTITY(info_particle_system, CParticleSystem);
    REGISTER_ENTITY(path_corner, CPathCorner);
    REGISTER_ENTITY(path_patrol_point, CPathCorner);
    REGISTER_ENTITY(path_search_point, CPathCorner);
    REGISTER_ENTITY(path_corner_crash, CPathCornerCrash);
    REGISTER_ENTITY(search_path, CSearchPath);
    REGISTER_ENTITY(patrol_path, CPatrolPath);
    REGISTER_ENTITY(path_track, CPathTrack);
    REGISTER_ENTITY(phys_bone_follower, CBoneFollower);
    REGISTER_ENTITY(physics_npc_solver, CPhysicsNPCSolver);
    REGISTER_ENTITY(physics_entity_solver, CPhysicsEntitySolver);
    REGISTER_ENTITY(func_physbox, CPhysBox);
    REGISTER_ENTITY(env_physexplosion, CPhysExplosion);
    REGISTER_ENTITY(env_physimpact, CPhysImpact);
    REGISTER_ENTITY(simple_physics_brush, CSimplePhysicsBrush);
    REGISTER_ENTITY(simple_physics_prop, CSimplePhysicsProp);
    RegisterGroup_140DB6150();
    REGISTER_ENTITY(player_loadsaved, CRevertSaved);
    REGISTER_ENTITY(player_speedmod, CMovementSpeedMod);
    REGISTER_ENTITY(player_manager, CPlayerResource);
    REGISTER_ENTITY(point_camera, CPointCamera);
    REGISTER_ENTITY(point_playermoveconstraint, CPointPlayerMoveConstraint);
    REGISTER_ENTITY(point_spotlight, CPointSpotlight);
    REGISTER_ENTITY(point_template, CPointTemplate);
    REGISTER_ENTITY(point_template_droppod, CPointTemplate);
    REGISTER_ENTITY(env_dropzone, CEnvDropZone);
    REGISTER_ENTITY(point_droppoint, CDropPoint);
    REGISTER_ENTITY(point_push, CPortal_PointPush);
    REGISTER_ENTITY(postprocess_controller, CPostProcessController);
    REGISTER_ENTITY(point_enable_motion_fixup, CEnableMotionFixup);
    REGISTER_ENTITY(dynamic_prop, CDynamicProp);
    REGISTER_ENTITY(prop_dynamic, CDynamicProp);
    REGISTER_ENTITY(prop_dynamic_lightweight, CDynamicPropLightweight);
    REGISTER_ENTITY(prop_survival, CPropSurvival);
    REGISTER_ENTITY(prop_weapon_rack, CDynamicProp);
    REGISTER_ENTITY(prop_exfil_panel, CDynamicProp);
    REGISTER_ENTITY(prop_refuel_pump, CDynamicProp);
    REGISTER_ENTITY(prop_dynamic_override, CDynamicProp);
    REGISTER_ENTITY(prop_control_panel, CScriptProp);
    REGISTER_ENTITY(prop_script, CScriptProp);
    REGISTER_ENTITY(prop_death_box, CDeathBoxProp);
    REGISTER_ENTITY(prop_shield, CShieldProp);
    REGISTER_ENTITY(info_spawnpoint_control_panel, CPointEntity);
    REGISTER_ENTITY(info_spawnpoint_marvin_barrel, CPointEntity);
    REGISTER_ENTITY(prop_droppod, CDropPodProp);
    REGISTER_ENTITY(physics_prop, CPhysicsProp);
    REGISTER_ENTITY(prop_physics, CPhysicsProp);
    REGISTER_ENTITY(prop_physics_override, CPhysicsProp);
    REGISTER_ENTITY(npc_marvin, CNPC_Marvin);
    REGISTER_ENTITY(npc_soldier, CNPC_Soldier);
    REGISTER_ENTITY(npc_support, CNPC_Soldier);
    REGISTER_ENTITY(npc_anchor, CNPC_Soldier);
    REGISTER_ENTITY(npc_bish, CNPC_Soldier);
    REGISTER_ENTITY(npc_sarah, CNPC_Soldier);
    REGISTER_ENTITY(npc_saito, CNPC_Soldier);
    REGISTER_ENTITY(npc_spectre, CNPC_Spectre);
    REGISTER_ENTITY(npc_stalker, CNPC_Spectre);
    REGISTER_ENTITY(npc_spider, CNPC_MeleeOnly);
    REGISTER_ENTITY(npc_dummie, CNPC_Spectre);
    REGISTER_ENTITY(npc_pilot, CNPC_Pilot);
    REGISTER_ENTITY(npc_pilot_elite, CNPC_Spectre);
    REGISTER_ENTITY(npc_titan, CNPC_Titan);
    REGISTER_ENTITY(titan_soul, CTitanSoul);
    REGISTER_ENTITY(npc_turret_sentry, CNPC_SentryTurret);
    REGISTER_ENTITY(npc_turret_mega, CNPC_SentryTurret);
    REGISTER_ENTITY(move_rope, CRopeKeyframe);
    REGISTER_ENTITY(keyframe_rope, CRopeKeyframe);
    REGISTER_ENTITY(skybox_swapper, CSkyboxSwapper);
    REGISTER_ENTITY(sky_camera, CSkyCamera);
    REGISTER_ENTITY(soundent, CSoundEnt);
    REGISTER_ENTITY(env_soundscape_proxy, CEnvSoundscapeProxy);
    REGISTER_ENTITY(env_soundscape, CEnvSoundscape);
    REGISTER_ENTITY(env_soundscape_triggerable, CEnvSoundscapeTriggerable);
    REGISTER_ENTITY(trigger_soundscape, CTriggerSoundscape);
    REGISTER_ENTITY(spawner, CSpawner);
    REGISTER_ENTITY(spotlight_end, CSpotlightEnd);
    REGISTER_ENTITY(info_null, CNullEntity);
    REGISTER_ENTITY(info_lightprobe, CNullEntity);
    REGISTER_ENTITY(info_player_deathmatch, CBaseDMStart);
    REGISTER_ENTITY(info_player_start, CPointEntity);
    REGISTER_ENTITY(info_landmark, CPointEntity);
    REGISTER_ENTITY(info_hardpoint, CHardPointEntity);
    REGISTER_ENTITY(info_hardpoint_frontier, CHardPointFrontierEntity);
    REGISTER_ENTITY(team_manager, CTeam);
    REGISTER_ENTITY(info_player_teamspawn, CTeamSpawnPoint);
    REGISTER_ENTITY(info_vehicle_groundspawn, CTeamVehicleSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_dropship, CDropShipSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_dropship_start, CDropShipSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_marvin, CHumanSizeNPCSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_spectre, CHumanSizeNPCSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_prowler, CNPCProwlerSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_droppod, CDropPodSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_droppod_start, CDropPodSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_human, CHumanSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_human_start, CHumanSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_turret, CPointEntity);
    REGISTER_ENTITY(info_spawnpoint_mega_turret, CPointEntity);
    REGISTER_ENTITY(info_spawnpoint_titan, CTitanSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_titan_start, CTitanSpawnPoint);
    REGISTER_ENTITY(info_replacement_titan_spawn, CTitanSpawnPoint);
    REGISTER_ENTITY(info_spawnpoint_flag, CSpawnPointFlag);
    REGISTER_ENTITY(trigger, CBaseTrigger);
    REGISTER_ENTITY(trigger_remove, CTriggerRemove);
    REGISTER_ENTITY(trigger_hurt, CTriggerHurt);
    REGISTER_ENTITY(trigger_multiple, CTriggerMultiple);
    REGISTER_ENTITY(trigger_startpoint, CTriggerMultiple);
    REGISTER_ENTITY(trigger_spawn, CTriggerMultiple);
    REGISTER_ENTITY(trigger_flag_set, CTriggerMultiple);
    REGISTER_ENTITY(trigger_flag_clear, CTriggerMultiple);
    REGISTER_ENTITY(trigger_capture_point, CTriggerMultiple);
    REGISTER_ENTITY(trigger_player_flashlight_zone, CTriggerMultiple);
    REGISTER_ENTITY(trigger_player_flashlight_on, CTriggerMultiple);
    REGISTER_ENTITY(trigger_player_flashlight_off, CTriggerMultiple);
    REGISTER_ENTITY(trigger_weaponless, CTriggerMultiple);
    REGISTER_ENTITY(trigger_door, CTriggerMultiple);
    REGISTER_ENTITY(trigger_hardpoint, CTriggerMultiple);
    REGISTER_ENTITY(trigger_indoor_area, CTriggerMultiple);
    REGISTER_ENTITY(trigger_out_of_bounds, CTriggerMultiple);
    REGISTER_ENTITY(trigger_mp_spawn_zone, CTriggerMultiple);
    REGISTER_ENTITY(trigger_once, CTriggerOnce);
    REGISTER_ENTITY(trigger_look, CTriggerLook);
    REGISTER_ENTITY(trigger_push, CTriggerPush);
    REGISTER_ENTITY(trigger_teleport, CTriggerTeleport);
    REGISTER_ENTITY(trigger_slip, CTriggerSlip);
    REGISTER_ENTITY(info_teleport_destination, CPointEntity);
    REGISTER_ENTITY(trigger_gravity, CTriggerGravity);
    REGISTER_ENTITY(ai_changetarget, CAI_ChangeTarget);
    REGISTER_ENTITY(point_viewcontrol, CTriggerCamera);
    REGISTER_ENTITY(point_viewproxy, CTriggerViewProxy);
    REGISTER_ENTITY(trigger_proximity, CTriggerProximity);
    REGISTER_ENTITY(logic_proximity, CPointEntity);
    REGISTER_ENTITY(trigger_wind, CTriggerWind);
    REGISTER_ENTITY(trigger_impact, CTriggerImpact);
    REGISTER_ENTITY(trigger_playermovement, CTriggerPlayerMovement);
    REGISTER_ENTITY(trigger_auto_crouch, CTriggerAutoCrouch);
    REGISTER_ENTITY(trigger_location, CTriggerLocation);
    REGISTER_ENTITY(trigger_location_sp, CTriggerLocationSP);
    REGISTER_ENTITY(trigger_no_grapple, CTriggerNoGrapple);
    REGISTER_ENTITY(trigger_no_zipline, CTriggerNoZipline);
    REGISTER_ENTITY(trigger_cylinder, CTriggerCylinder);
    REGISTER_ENTITY(trigger_cylinder_heavy, CTriggerCylinderHeavy);
    REGISTER_ENTITY(trigger_point_gravity, CTriggerPointGravity);
    REGISTER_ENTITY(water_lod_control, CWaterLODControl);
    REGISTER_ENTITY(worldspawn, CWorld);
    REGISTER_ENTITY(entity_link_page, CEntityLinkPage);
    REGISTER_ENTITY(grenade, CBaseGrenade);
    REGISTER_ENTITY(viewmodel, CBaseViewModel);
    REGISTER_ENTITY(info_target, CInfoTarget);
    REGISTER_ENTITY(script_ref, CInfoTarget);
    REGISTER_ENTITY(script_startpoint, CInfoTarget);
    REGISTER_ENTITY(script_marvin_job, CInfoTarget);
    REGISTER_ENTITY(script_ref_minimap, CInfoTargetMinimap);
    REGISTER_ENTITY(beam, CBeam);
    REGISTER_ENTITY(entity_blocker, CEntityBlocker);
    REGISTER_ENTITY(gamerules, CGameRulesProxy);
    REGISTER_ENTITY(global_non_rewinding, CGlobalNonRewinding);
    RegisterGroup_140BD89A0();
    REGISTER_ENTITY(player_waypoint, CPlayerWaypoint);
    REGISTER_ENTITY(game_gib_manager, CGameGibManager);
    REGISTER_ENTITY(first_person_proxy, CFirstPersonProxy);
    REGISTER_ENTITY(predicted_first_person_proxy, CPredictedFirstPersonProxy);
    REGISTER_ENTITY(func_window_hint, CWindowHint);
    REGISTER_ENTITY(func_wallrun_curve, CWallrunCurve);
    REGISTER_ENTITY(grapple_hook, CGrappleHook);
    REGISTER_ENTITY(trace_volume, CScriptTraceVolume);
    REGISTER_ENTITY(turret, CTurret);
    REGISTER_ENTITY(vortex_sphere, CVortexSphere);
    REGISTER_ENTITY(crossbow_bolt, CCrossbowBolt);
    REGISTER_ENTITY(rpg_missile, CMissile);
    REGISTER_ENTITY(weaponx, CWeaponX);
    REGISTER_ENTITY(zipline, CZipline);
    REGISTER_ENTITY(zipline_end, CZiplineEnd);
    REGISTER_ENTITY(script_net_data_global, CScriptNetDataGlobal);
    REGISTER_ENTITY(script_mover, CScriptMover);
    REGISTER_ENTITY(script_mover_lightweight, ScriptMoverLightweight);
    REGISTER_ENTITY(script_mover_train_node, CScriptMoverTrainNode);
    REGISTER_ENTITY(door_mover, DoorMover);
    REGISTER_ENTITY(prop_door, CPropDoor);
    REGISTER_ENTITY(env_sprite, CSprite);
    REGISTER_ENTITY(env_sprite_oriented, CSpriteOriented);
    REGISTER_ENTITY(status_effect_plugin, CStatusEffectPlugin);
    REGISTER_ENTITY(player_tasklist, CPlayerTasklist);
    REGISTER_ENTITY(player_vehicle, CPlayerVehicle);
    REGISTER_ENTITY(important_on_ent_sound, CImportantOnEntSound);
    REGISTER_ENTITY(vgui_screen, CVGuiScreen);
    REGISTER_ENTITY(vgui_screen_team, CVGuiScreen);
    REGISTER_ENTITY(vgui_movie_display, CMovieDisplay);
    RegisterGroup_140BD89A0();
    RegisterGroup_140D458C0();
    RegisterGroup_140D6F920();
    RegisterGroup_140DB6150();
}

#undef REGISTER_ENTITY
