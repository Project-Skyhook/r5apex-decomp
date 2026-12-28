#include <intrin.h>
// Server AI Navigation, Navigator, Motor, Flyer & Network Helpers
// Source Engine server AI module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct IUniformRandomStream
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual f32 RandomFloat(f32 flMin, f32 flMax) = 0; // +0x10
    virtual s32 RandomInt(s32 nMin, s32 nMax) = 0;     // +0x18
};

struct CAI_NavPathEx
{
    u8 _pad00[0x5c];
    s32 m_nGoalType5C;           // +0x5c
    u8 _pad60[0x3c];
    s32 m_nGoal9C;               // +0x9c
    s32 m_nGoalA0;               // +0xa0
    u8 _padA4[0x54];
    s32 m_nGoalF8;               // +0xf8
};

struct CAI_MotorOuterVtbl
{
    virtual void _v000() = 0; virtual void _v001() = 0; virtual void _v002() = 0; virtual void _v003() = 0;
    virtual void _v004() = 0; virtual void _v005() = 0; virtual void _v006() = 0; virtual void _v007() = 0;
    virtual void _v008() = 0; virtual void _v009() = 0; virtual void _v010() = 0; virtual void _v011() = 0;
    virtual void _v012() = 0; virtual void _v013() = 0; virtual void _v014() = 0; virtual void _v015() = 0;
    virtual void _v016() = 0; virtual void _v017() = 0; virtual void _v018() = 0; virtual void _v019() = 0;
    virtual void _v020() = 0; virtual void _v021() = 0; virtual void _v022() = 0; virtual void _v023() = 0;
    virtual void _v024() = 0; virtual void _v025() = 0; virtual void _v026() = 0; virtual void _v027() = 0;
    virtual void _v028() = 0; virtual void _v029() = 0; virtual void _v030() = 0; virtual void _v031() = 0;
    virtual void _v032() = 0; virtual void _v033() = 0; virtual void _v034() = 0; virtual void _v035() = 0;
    virtual void _v036() = 0; virtual void _v037() = 0; virtual void _v038() = 0; virtual void _v039() = 0;
    virtual void _v040() = 0; virtual void _v041() = 0; virtual void _v042() = 0; virtual void _v043() = 0;
    virtual void _v044() = 0; virtual void _v045() = 0; virtual void _v046() = 0; virtual void _v047() = 0;
    virtual void _v048() = 0; virtual void _v049() = 0; virtual void _v050() = 0; virtual void _v051() = 0;
    virtual void _v052() = 0; virtual void _v053() = 0; virtual void _v054() = 0; virtual void _v055() = 0;
    virtual void _v056() = 0; virtual void _v057() = 0; virtual void _v058() = 0; virtual void _v059() = 0;
    virtual void _v060() = 0; virtual void _v061() = 0; virtual void _v062() = 0; virtual void _v063() = 0;
    virtual void _v064() = 0; virtual void _v065() = 0; virtual void _v066() = 0; virtual void _v067() = 0;
    virtual void _v068() = 0; virtual void _v069() = 0; virtual void _v070() = 0; virtual void _v071() = 0;
    virtual void _v072() = 0; virtual void _v073() = 0; virtual void _v074() = 0; virtual void _v075() = 0;
    virtual void _v076() = 0; virtual void _v077() = 0; virtual void _v078() = 0; virtual void _v079() = 0;
    virtual void _v080() = 0; virtual void _v081() = 0; virtual void _v082() = 0; virtual void _v083() = 0;
    virtual void _v084() = 0; virtual void _v085() = 0; virtual void _v086() = 0; virtual void _v087() = 0;
    virtual void _v088() = 0; virtual void _v089() = 0; virtual void _v090() = 0; virtual void _v091() = 0;
    virtual void _v092() = 0; virtual void _v093() = 0; virtual void _v094() = 0; virtual void _v095() = 0;
    virtual void _v096() = 0; virtual void _v097() = 0; virtual void _v098() = 0; virtual void _v099() = 0;
    virtual void _v100() = 0; virtual void _v101() = 0; virtual void _v102() = 0; virtual void _v103() = 0;
    virtual void _v104() = 0; virtual void _v105() = 0; virtual void _v106() = 0; virtual void _v107() = 0;
    virtual void _v108() = 0; virtual void _v109() = 0; virtual void _v110() = 0; virtual void _v111() = 0;
    virtual void _v112() = 0; virtual void _v113() = 0; virtual void _v114() = 0; virtual void _v115() = 0;
    virtual void _v116() = 0; virtual void _v117() = 0; virtual void _v118() = 0; virtual void _v119() = 0;
    virtual void _v120() = 0; virtual void _v121() = 0; virtual void _v122() = 0; virtual void _v123() = 0;
    virtual void _v124() = 0; virtual void _v125() = 0; virtual void _v126() = 0; virtual void _v127() = 0;
    virtual void _v128() = 0; virtual void _v129() = 0; virtual void _v130() = 0; virtual void _v131() = 0;
    virtual void _v132() = 0; virtual void _v133() = 0; virtual void _v134() = 0; virtual void _v135() = 0;
    virtual void _v136() = 0; virtual void _v137() = 0; virtual void _v138() = 0; virtual void _v139() = 0;
    virtual void _v140() = 0; virtual void _v141() = 0; virtual void _v142() = 0; virtual void _v143() = 0;
    virtual void _v144() = 0; virtual void _v145() = 0; virtual void _v146() = 0; virtual void _v147() = 0;
    virtual void _v148() = 0; virtual void _v149() = 0; virtual void _v150() = 0; virtual void _v151() = 0;
    virtual void _v152() = 0; virtual void _v153() = 0; virtual void _v154() = 0; virtual void _v155() = 0;
    virtual void _v156() = 0; virtual void _v157() = 0; virtual void _v158() = 0; virtual void _v159() = 0;
    virtual void _v160() = 0; virtual void _v161() = 0; virtual void _v162() = 0; virtual void _v163() = 0;
    virtual void _v164() = 0; virtual void _v165() = 0; virtual void _v166() = 0; virtual void _v167() = 0;
    virtual void _v168() = 0; virtual void _v169() = 0; virtual void _v170() = 0; virtual void _v171() = 0;
    virtual void _v172() = 0; virtual void _v173() = 0; virtual void _v174() = 0; virtual void _v175() = 0;
    virtual void _v176() = 0; virtual void _v177() = 0; virtual void _v178() = 0; virtual void _v179() = 0;
    virtual void _v180() = 0; virtual void _v181() = 0; virtual void _v182() = 0; virtual void _v183() = 0;
    virtual void _v184() = 0; virtual void _v185() = 0; virtual void _v186() = 0; virtual void _v187() = 0;
    virtual void _v188() = 0; virtual void _v189() = 0; virtual void _v190() = 0; virtual void _v191() = 0;
    virtual void _v192() = 0; virtual void _v193() = 0; virtual void _v194() = 0; virtual void _v195() = 0;
    virtual void _v196() = 0; virtual void _v197() = 0; virtual void _v198() = 0; virtual void _v199() = 0;
    virtual void _v200() = 0; virtual void _v201() = 0; virtual void _v202() = 0; virtual void _v203() = 0;
    virtual void _v204() = 0; virtual void _v205() = 0; virtual void _v206() = 0; virtual void _v207() = 0;
    virtual void _v208() = 0; virtual void _v209() = 0; virtual void _v210() = 0; virtual void _v211() = 0;
    virtual void _v212() = 0; virtual void _v213() = 0; virtual void _v214() = 0; virtual void _v215() = 0;
    virtual void _v216() = 0; virtual void _v217() = 0; virtual void _v218() = 0; virtual void _v219() = 0;
    virtual void _v220() = 0; virtual void _v221() = 0; virtual void _v222() = 0; virtual void _v223() = 0;
    virtual void _v224() = 0; virtual void _v225() = 0; virtual void _v226() = 0; virtual void _v227() = 0;
    virtual void _v228() = 0; virtual void _v229() = 0; virtual void _v230() = 0; virtual void _v231() = 0;
    virtual void _v232() = 0; virtual void _v233() = 0; virtual void _v234() = 0; virtual void _v235() = 0;
    virtual void _v236() = 0; virtual void _v237() = 0; virtual void _v238() = 0; virtual void _v239() = 0;
    virtual void _v240() = 0; virtual void _v241() = 0; virtual void _v242() = 0; virtual void _v243() = 0;
    virtual void _v244() = 0; virtual void _v245() = 0; virtual void _v246() = 0; virtual void _v247() = 0;
    virtual void _v248() = 0; virtual void _v249() = 0; virtual void _v250() = 0; virtual void _v251() = 0;
    virtual void _v252() = 0; virtual void _v253() = 0; virtual void _v254() = 0; virtual void _v255() = 0;
    virtual void _v256() = 0; virtual void _v257() = 0; virtual void _v258() = 0; virtual void _v259() = 0;
    virtual void _v260() = 0; virtual void _v261() = 0; virtual void _v262() = 0; virtual void _v263() = 0;
    virtual void _v264() = 0; virtual void _v265() = 0; virtual void _v266() = 0; virtual void _v267() = 0;
    virtual void _v268() = 0; virtual void _v269() = 0; virtual void _v270() = 0; virtual void _v271() = 0;
    virtual void _v272() = 0; virtual void _v273() = 0; virtual void _v274() = 0; virtual void _v275() = 0;
    virtual void _v276() = 0; virtual void _v277() = 0; virtual void _v278() = 0; virtual void _v279() = 0;
    virtual void _v280() = 0; virtual void _v281() = 0; virtual void _v282() = 0; virtual void _v283() = 0;
    virtual void _v284() = 0; virtual void _v285() = 0; virtual void _v286() = 0; virtual void _v287() = 0;
    virtual void _v288() = 0; virtual void _v289() = 0; virtual void _v290() = 0; virtual void _v291() = 0;
    virtual void _v292() = 0; virtual void _v293() = 0; virtual void _v294() = 0; virtual void _v295() = 0;
    virtual void _v296() = 0; virtual void _v297() = 0; virtual void _v298() = 0; virtual void _v299() = 0;
    virtual void _v300() = 0; virtual void _v301() = 0; virtual void _v302() = 0; virtual void _v303() = 0;
    virtual void _v304() = 0; virtual void _v305() = 0; virtual void _v306() = 0; virtual void _v307() = 0;
    virtual void _v308() = 0; virtual void _v309() = 0; virtual void _v310() = 0; virtual void _v311() = 0;
    virtual void _v312() = 0; virtual void _v313() = 0; virtual void _v314() = 0; virtual void _v315() = 0;
    virtual void _v316() = 0; virtual void _v317() = 0; virtual void _v318() = 0; virtual void _v319() = 0;
    virtual void _v320() = 0; virtual void _v321() = 0; virtual void _v322() = 0; virtual void _v323() = 0;
    virtual void _v324() = 0; virtual void _v325() = 0; virtual void _v326() = 0; virtual void _v327() = 0;
    virtual void _v328() = 0; virtual void _v329() = 0; virtual void _v330() = 0; virtual void _v331() = 0;
    virtual void _v332() = 0; virtual void _v333() = 0; virtual void _v334() = 0; virtual void _v335() = 0;
    virtual void _v336() = 0; virtual void _v337() = 0; virtual void _v338() = 0; virtual void _v339() = 0;
    virtual void _v340() = 0; virtual void _v341() = 0; virtual void _v342() = 0; virtual void _v343() = 0;
    virtual void _v344() = 0; virtual void _v345() = 0; virtual void _v346() = 0; virtual void _v347() = 0;
    virtual void _v348() = 0; virtual void _v349() = 0; virtual void _v350() = 0; virtual void _v351() = 0;
    virtual void _v352() = 0; virtual void _v353() = 0; virtual void _v354() = 0; virtual void _v355() = 0;
    virtual void _v356() = 0; virtual void _v357() = 0; virtual void _v358() = 0; virtual void _v359() = 0;
    virtual void _v360() = 0; virtual void _v361() = 0; virtual void _v362() = 0; virtual void _v363() = 0;
    virtual void _v364() = 0; virtual void _v365() = 0; virtual void _v366() = 0; virtual void _v367() = 0;
    virtual void _v368() = 0; virtual void _v369() = 0; virtual void _v370() = 0; virtual void _v371() = 0;
    virtual void _v372() = 0; virtual void _v373() = 0; virtual void _v374() = 0; virtual void _v375() = 0;
    virtual void _v376() = 0; virtual void _v377() = 0; virtual void _v378() = 0; virtual void _v379() = 0;
    virtual void _v380() = 0; virtual void _v381() = 0; virtual void _v382() = 0; virtual void _v383() = 0;
    virtual void _v384() = 0; virtual void _v385() = 0; virtual void _v386() = 0; virtual void _v387() = 0;
    virtual void _v388() = 0; virtual void _v389() = 0; virtual void _v390() = 0; virtual void _v391() = 0;
    virtual void _v392() = 0; virtual void _v393() = 0; virtual void _v394() = 0; virtual void _v395() = 0;
    virtual void _v396() = 0; virtual void _v397() = 0; virtual void _v398() = 0; virtual void _v399() = 0;
    virtual void _v400() = 0; virtual void _v401() = 0; virtual void _v402() = 0; virtual void _v403() = 0;
    virtual void _v404() = 0; virtual void _v405() = 0; virtual void _v406() = 0; virtual void _v407() = 0;
    virtual void _v408() = 0; virtual void _v409() = 0; virtual void _v410() = 0; virtual void _v411() = 0;
    virtual void _v412() = 0; virtual void _v413() = 0; virtual void _v414() = 0; virtual void _v415() = 0;
    virtual void _v416() = 0; virtual void _v417() = 0; virtual void _v418() = 0; virtual void _v419() = 0;
    virtual void _v420() = 0; virtual void _v421() = 0; virtual void _v422() = 0; virtual void _v423() = 0;
    virtual void _v424() = 0; virtual void _v425() = 0; virtual void _v426() = 0; virtual void _v427() = 0;
    virtual void _v428() = 0; virtual void _v429() = 0; virtual void _v430() = 0; virtual void _v431() = 0;
    virtual void _v432() = 0;
    virtual f32 GetMaxYawSpeed() = 0; // slot 433 = +0xd88
};

struct CAI_NavActor : CAI_MotorOuterVtbl
{
    u8 _pad08[0x320];
    u8 m_CollisionProp[0x800];   // +0x328
    s32 m_nNodeIdxB28;           // +0xb28
    u8 _padB2c[0x294];
    u8 m_bFlagDC0;               // +0xdc0
    u8 _padDC1[0x4bd3];
    s32 m_nTaskStatus;           // +0x5994
    u8 _pad5998[0xa4];
    u32 m_nCond5A3C;             // +0x5a3c
    u8 _pad5a40[0x48];
    s32 m_nFlyerState5A88;       // +0x5a88
    s32 m_nFlyerField5A8C;       // +0x5a8c
    u8 _pad5a90[0x14];
    s32 m_nFlyerFlag5AA4;        // +0x5aa4
    u8 _pad5aa8[0x150];
    u32 m_nNavFlags5BF8;         // +0x5bf8
    u8 _pad5bfc[0x2c];
    struct CAI_NavigatorEx* m_pNavigator; // +0x5c28
    void* m_pMoveProbe;          // +0x5c30
    u8 _pad5c38[0x08];
    void* m_pMotor;              // +0x5c40
    void* m_pLocalNav;           // +0x5c48
    u8 _pad5c50[0x1b2];
    u8 m_nMoveState5E02;         // +0x5e02
    u8 _pad5e03[0x1d];
    u8 m_TaskSubObj5E20[0x11c];  // +0x5e20
    s32 m_nBurstCount5F3C;       // +0x5f3c
    f32 m_flBurstTime5F40;       // +0x5f40
    u8 _pad5f44[0x4af];
    u8 m_bFlag63F3;              // +0x63f3
    u8 _pad63f4[0x2b0];
    u8 m_FlyerSub66A4[0x84];     // +0x66a4
    u8 m_FlyerComp6728[0xb1];    // +0x6728
    u8 m_bFlyerReady67D9;        // +0x67d9
    u8 _pad67da[0x36];
    u8 m_FlyerComp6810[0x138];   // +0x6810
    u8 m_FlyerComp6948[0x50];    // +0x6948
    u8 m_FlyerComp6998[0x10];    // +0x6998
};

struct CAI_NavigatorEx
{
    u8 _pad00[0x08];
    CAI_NavActor* m_pOuter;      // +0x08
    u8 _pad10[0x0c];
    u8 m_bDirty1C;               // +0x1c
    u8 _pad1d[0x03];
    void* m_pLocalNav;           // +0x20
    void* m_pMotor;              // +0x28
    void* m_pMoveProbe;          // +0x30
    void* m_pNetwork;            // +0x38
    CAI_NavPathEx* m_pPath;      // +0x40
    u8 _pad48[0x34];
    s32 m_nNavState7C;           // +0x7c
};

struct CAI_MotorEx
{
    u8 _pad00[0x08];
    CAI_NavActor* m_pOuter;      // +0x08
    u8 _pad10[0x10];
    Vector m_vecMoveVel;         // +0x20
    f32 m_flMoveSpeed;           // +0x2c
    u8 _pad30[0x5a];
    u8 m_bMoving;                // +0x8a
    u8 _pad8b[0x11];
    f32 m_flYawSpeed;            // +0x9c
};

struct CAI_FollowBehaviorEx
{
    u8 _pad00[0x08];
    CAI_NavActor* m_pOuter;      // +0x08
    u8 _pad10[0x84];
    s32 m_nFollowSeq;            // +0x94
    u8 m_bFollowActive;          // +0x98
    u8 _pad99[0x67];
    u8 m_Timer100[0x10];         // +0x100
};

struct CAI_NavNodeLink
{
    s16 m_iSrcID;                // +0x00
    s16 m_iDestID;               // +0x02
};

struct CAI_NavNodeEx
{
    s32 m_nNodeID;               // +0x00
    u8 _pad04[0x2c];
    s32 m_nStates[5];            // +0x30..0x44
    u8 _pad44[0x1c];
    CAI_NavNodeLink** m_ppLinks; // +0x60
    u8 _pad68[0x10];
    s32 m_nNumLinks;             // +0x78
};

struct CAI_NavNetworkEx
{
    u8 _pad00[0x1068];
    s32 m_nNumNodes;             // +0x1068
    u32 _pad106c;                // +0x106c
    CAI_NavNodeEx** m_ppNodes;   // +0x1070
};

struct CAI_NavMeshSlotObj
{
    u8 _pad00[0x24];
    s32 m_nState24;              // +0x24
};

struct CAI_NavMeshHolder
{
    u8 _pad00[0x68];
    CAI_NavMeshSlotObj** m_ppSlot; // +0x68
};

struct CAI_NavEntityLink
{
    u8 _pad00[0x38];
    void* m_pLink38;             // +0x38
    u8 _pad40[0xad0];
    struct CAI_LinkOwner* m_pOwnerB10; // +0xb10
};

struct CAI_LinkOwner
{
    u8 _pad00[0x10];
    u32 m_nFlags10;              // +0x10
};

struct CAI_HullEntryNav
{
    Vector m_vecExtents;         // +0x00
    u8 _pad0c[0x34];
};
static_assert(sizeof(CAI_HullEntryNav) == 0x40, "CAI_HullEntryNav size mismatch");

struct CAI_GoalPosInit
{
    u64 m_nReserved;             // +0x00
    Vector m_vecPos;             // +0x08
};

struct CAI_SmallSetU16
{
    u16 m_Elements[36];          // +0x00
    s64 m_nCount;                // +0x48
};

struct CAI_SimpleTimer
{
    f32 m_flNextTime;            // +0x00
    u8 m_bActive;                // +0x04
};

struct CAI_GlobalVarsNav
{
    u8 _pad00[0x10];
    f32 m_flCurTime;             // +0x10
};

struct CAI_TaskInfo
{
    s32 m_iTask;                 // +0x00
};

struct CAI_CompFlagObj
{
    u8 _pad00[0xb1];
    u8 m_bFlagB1;                // +0xb1
};

struct IConVarMgrVtbl
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void SetInt(s32 nVal) = 0; // slot 16 = +0x80
};

struct IEngineCmdVtbl
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void _v16() = 0; virtual void _v17() = 0; virtual void _v18() = 0; virtual void _v19() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0;
    virtual void ExecuteCommand(const char* pszCmd) = 0; // slot 23 = +0xb8
};

extern "C" {
extern u8 g_AIRandomStream[];
extern CAI_NavNetworkEx* g_pAINavNetwork;
extern CAI_HullEntryNav g_AIHullTable[];
extern Vector g_vecAIZero;
extern CAI_GlobalVarsNav* g_pAINavGlobals;
extern IConVarMgrVtbl* g_pAINavConVar;
extern IEngineCmdVtbl* g_pAIEngineServer;
extern const char g_szAINavRebuildCmd[];
extern u8 g_AITableMgr[];
extern const char g_szAICompErrFmt[];

void CAI_NavLinkCleanup(CAI_NavEntityLink* self);
u8* CEntityFactory_AllocObj(void* self);
void CNPC_Flyer_CleanupSub(void* pSub);
void CNPC_Flyer_OnRemoveBase(CAI_NavActor* self);
void CAI_NavForwardTarget(void* a1, void* a2, void* a3, void* a4, u32 bFlag, void* pZero);
void CCollisionProp_SetSolid(void* pCol, s32 nSolid);
void CBaseEntity_AddEffects(CAI_NavActor* self, s32 nEffects);
void CBaseEntity_SetMoveType(CAI_NavActor* self, s32 nType, s32 nCollide);
void CAI_Navigator_ClearPath(CAI_NavigatorEx* self);
void CAI_NavMeshSlot_Release(CAI_NavMeshSlotObj* pSlot);
void* CAI_Motor_GetValidTarget(CAI_NavActor* pOuter);
void CAI_FollowTimer_Reset(void* pTimer);
void CNPC_Flyer_RegisterComp(CAI_NavActor* self, void* pComp);
void* CAI_Table_Find(void* pTable, void* pKey);
void* CAI_Table_Create(void* pMgr, void* pKey);
void CAI_Table_Insert(void* pEntry, void* pVal);
void CAI_Base_StartTask(CAI_NavActor* self, const CAI_TaskInfo* pTask);
void CAI_Navigator_SetNavType(CAI_NavigatorEx* pNav, s32 nType);
void CAI_ClearTaskSubObj5E20(void* pSubObj);
bool CAI_FindCompObj(CAI_NavActor* self, CAI_CompFlagObj** ppOut);
const char* CAI_GetDebugName(CAI_NavActor* self);
void Script_RaiseErrorNav(const char* pszFmt, const char* pszName);
}

// @decomp va=0x140f0f8b0 symbol=CAI_NavPath_SetGoalType status=cleaned name=sub_140f0f8b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NavPath_SetGoalType(CAI_NavigatorEx* self, s32 nGoal)
{
    *(u64*)&self->m_pPath->m_nGoal9C = 0xFFFFFFFFFFFFFFFFULL;
    self->m_pPath->m_nGoalA0 = nGoal;
}

// @decomp va=0x140f1da50 symbol=CAI_NavEntity_ClearLink status=cleaned name=sub_140f1da50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NavEntity_ClearLink(CAI_NavEntityLink* self)
{
    CAI_LinkOwner* pOwner = self->m_pOwnerB10;
    self->m_pLink38 = nullptr;
    pOwner->m_nFlags10 &= 0xEFFFFFFFU;
    CAI_NavLinkCleanup(self);
}

// @decomp va=0x140ef9c50 symbol=CAI_RandomUnitFloat status=cleaned name=sub_140ef9c50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_RandomUnitFloat()
{
    return ((IUniformRandomStream*)g_AIRandomStream)->RandomFloat(0.0f, 1.0f);
}

// @decomp va=0x140ebf0a0 symbol=CAI_NavForward5 status=cleaned name=sub_140ebf0a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NavForward5(
    void* a1, void* a2, void* a3, void* a4, u8 bFlag)
{
    CAI_NavForwardTarget(a1, a2, a3, a4, (u32)bFlag, nullptr);
}

// @decomp va=0x140f04f60 symbol=CAI_Motor_UpdateYawSpeed status=cleaned name=sub_140f04f60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_UpdateYawSpeed(CAI_MotorEx* self)
{
    self->m_flYawSpeed = self->m_pOuter->GetMaxYawSpeed();
}

// @decomp va=0x140ec1ee0 symbol=CNPC_Flyer_ResetState status=cleaned name=CNPC_Flyer::vfunc_419 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CNPC_Flyer_ResetState(CAI_NavActor* self)
{
    self->m_nFlyerField5A8C = 0;
    self->m_nFlyerState5A88 = (self->m_nFlyerFlag5AA4 != 0) ? 5 : 1;
}

// @decomp va=0x140efaec0 symbol=CAI_RadialLinkController_Spawn status=cleaned name=CAI_RadialLinkController::vfunc_23 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_RadialLinkController_Spawn(CAI_NavActor* self)
{
    CCollisionProp_SetSolid(self->m_CollisionProp, 0);
    CBaseEntity_AddEffects(self, 0x20);
}

// @decomp va=0x140f20f10 symbol=CAI_NetworkManager_Spawn status=cleaned name=CAI_NetworkManager::vfunc_23 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NetworkManager_Spawn(CAI_NavActor* self)
{
    CCollisionProp_SetSolid(self->m_CollisionProp, 0);
    CBaseEntity_SetMoveType(self, 0, 0);
}

// @decomp va=0x140f0d8b0 symbol=CAI_Navigator_InitComponents status=cleaned name=CAI_Navigator::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_InitComponents(CAI_NavigatorEx* self, void* pNetwork)
{
    CAI_NavActor* pOuter = self->m_pOuter;
    self->m_pLocalNav = pOuter->m_pLocalNav;
    self->m_pMotor = pOuter->m_pMotor;
    self->m_pMoveProbe = pOuter->m_pMoveProbe;
    self->m_pNetwork = pNetwork;
}

// @decomp va=0x140f112b0 symbol=CAI_Navigator_ResetMoveState status=cleaned name=sub_140f112b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_ResetMoveState(CAI_NavigatorEx* self)
{
    CAI_Navigator_ClearPath(self);
    CAI_NavActor* pOuter = self->m_pOuter;
    self->m_bDirty1C = 1;
    if (pOuter->m_nMoveState5E02 == 2)
        pOuter->m_nMoveState5E02 = 0;
}

// @decomp va=0x140efe620 symbol=CAI_NavNetwork_GetNodeByIndex status=cleaned name=sub_140efe620 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE CAI_NavNodeEx* CAI_NavNetwork_GetNodeByIndex(const CAI_NavActor* self)
{
    s32 nIdx = self->m_nNodeIdxB28;
    if (nIdx == -1 || _mm_cvtsi128_si32(_mm_cvtsi32_si128(nIdx)) < 0)
        return nullptr;
    CAI_NavNetworkEx* pNet = g_pAINavNetwork;
    if (nIdx >= pNet->m_nNumNodes)
        return nullptr;
    return pNet->m_ppNodes[_mm_cvtsi128_si32(_mm_cvtsi32_si128(nIdx))];
}

// @decomp va=0x140efec40 symbol=CAI_Hull_GetHalfExtents status=cleaned name=sub_140efec40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector CAI_Hull_GetHalfExtents(s32 nHullType)
{
    Vector v = g_AIHullTable[nHullType].m_vecExtents;
    v.z *= 0.5f;
    return v;
}

// @decomp va=0x140f20f40 symbol=CAI_NetworkManager_NotifyRebuild status=cleaned name=sub_140f20f40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NetworkManager_NotifyRebuild()
{
    g_pAINavConVar->SetInt(1);
    g_pAIEngineServer->ExecuteCommand(g_szAINavRebuildCmd);
}

// @decomp va=0x140ee2ef0 symbol=CAI_FollowBehavior_BeginFollow status=cleaned name=CAI_FollowBehavior::vfunc_13 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_BeginFollow(CAI_FollowBehaviorEx* self)
{
    CAI_FollowTimer_Reset(self->m_Timer100);
    self->m_pOuter->m_nCond5A3C |= 0x100U;
    self->m_nFollowSeq++;
    self->m_bFollowActive = 0;
}

// @decomp va=0x140f04180 symbol=CAI_Motor_ResetMoveVel status=cleaned name=CAI_Motor::vfunc_10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_ResetMoveVel(CAI_MotorEx* self)
{
    self->m_vecMoveVel.x = g_vecAIZero.x;
    self->m_vecMoveVel.y = g_vecAIZero.y;
    self->m_vecMoveVel.z = g_vecAIZero.z;
    self->m_flMoveSpeed = 0.0f;
    self->m_bMoving = 0;
}

// @decomp va=0x140ec1e80 symbol=CNPC_Flyer_RegisterComponents status=cleaned name=CNPC_Flyer::vfunc_417 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CNPC_Flyer_RegisterComponents(CAI_NavActor* self)
{
    CNPC_Flyer_RegisterComp(self, self->m_FlyerComp6728);
    CNPC_Flyer_RegisterComp(self, self->m_FlyerComp6810);
    CNPC_Flyer_RegisterComp(self, self->m_FlyerComp6948);
    CNPC_Flyer_RegisterComp(self, self->m_FlyerComp6998);
    self->m_bFlyerReady67D9 = 1;
    return true;
}

// @decomp va=0x140e81000 symbol=CAI_Timer_SetRandom status=cleaned name=sub_140e81000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Timer_SetRandom(CAI_SimpleTimer* self, f32 flMin, f32 flMax)
{
    self->m_bActive = 1;
    if (flMax == 0.0f)
    {
        self->m_flNextTime = flMin + g_pAINavGlobals->m_flCurTime;
        return;
    }
    f32 flDelta = ((IUniformRandomStream*)g_AIRandomStream)->RandomFloat(flMin, flMax);
    self->m_flNextTime = flDelta + g_pAINavGlobals->m_flCurTime;
}

// @decomp va=0x140ec22e0 symbol=CNPC_Flyer_StartTask status=cleaned name=CNPC_Flyer::vfunc_401 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CNPC_Flyer_StartTask(CAI_NavActor* self, const CAI_TaskInfo* pTask)
{
    s32 nTask = pTask->m_iTask;
    if (nTask != 0x24 && nTask != 0x27)
    {
        CAI_Base_StartTask(self, pTask);
        return;
    }
    CAI_Navigator_SetNavType(self->m_pNavigator, 2);
    CAI_ClearTaskSubObj5E20(self->m_TaskSubObj5E20);
    if (self->m_nTaskStatus != 4)
        self->m_nTaskStatus = 3;
}

