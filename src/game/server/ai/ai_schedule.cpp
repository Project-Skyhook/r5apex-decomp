// Server AI Schedule Selection, Conditions, Memory & Squad Helpers
// Source Engine server AI module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cfloat>

struct CAI_ScheduleDesc
{
    s32 m_iScheduleID;           // +0x00
};

struct CAI_ProfileData
{
    u8 _pad00[0x1c];
    f32 m_flField1C;             // +0x1c
};

struct CAI_SquadEx
{
    u8 _pad00[0x50];
    s32 m_nMemberCount;          // +0x50
    u8 _pad54[0xbc];
    f32 m_flField110;            // +0x110
    u32 m_nSquadFlags;           // +0x114
};

struct CAI_NavStateEx
{
    u8 _pad00[0x18];
    s32 m_nNavMode;              // +0x18
};

struct CAI_EnemyMemEntry
{
    u8 _pad00[0x38];
    f32 m_flLastSeenTime;        // +0x38
    u8 _pad3c[0x15];
    u8 m_bFlag51;                // +0x51
};

struct CAI_EnemyMapSlot
{
    u8 _pad00[0x10];
    CAI_EnemyMemEntry* m_pEntry; // +0x10
};
static_assert(sizeof(CAI_EnemyMapSlot) == 0x18, "CAI_EnemyMapSlot size mismatch");

struct CAI_EnemiesList
{
    u8 _pad00[0x18];
    u8 m_MapHeader[0x08];        // +0x18
    CAI_EnemyMapSlot* m_pSlots;  // +0x20
};

struct CAI_BehaviorVtbl
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void _v16() = 0; virtual void _v17() = 0; virtual void _v18() = 0; virtual void _v19() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0; virtual void _v23() = 0;
    virtual void _v24() = 0; virtual void _v25() = 0; virtual void _v26() = 0; virtual void _v27() = 0;
    virtual void OnBehaviorE0() = 0; // slot 28 = +0xe0
    virtual void _v29() = 0; virtual void _v30() = 0; virtual void _v31() = 0;
    virtual void* OnBehavior100() = 0; // slot 32 = +0x100
};

struct CAI_EventPair
{
    s32 m_nEventId;
    f32 m_flTime;
};

struct CAI_ActorVtbl
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void _v16() = 0; virtual void _v17() = 0; virtual void _v18() = 0; virtual void _v19() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0; virtual void _v23() = 0;
    virtual void _v24() = 0; virtual void _v25() = 0; virtual void _v26() = 0; virtual void _v27() = 0;
    virtual void _v28() = 0; virtual void _v29() = 0; virtual void _v30() = 0; virtual void _v31() = 0;
    virtual void _v32() = 0; virtual void _v33() = 0; virtual void _v34() = 0; virtual void _v35() = 0;
    virtual void _v36() = 0; virtual void _v37() = 0; virtual void _v38() = 0; virtual void _v39() = 0;
    virtual void _v40() = 0; virtual void _v41() = 0; virtual void _v42() = 0; virtual void _v43() = 0;
    virtual void _v44() = 0; virtual void _v45() = 0; virtual void _v46() = 0; virtual void _v47() = 0;
    virtual void _v48() = 0; virtual void _v49() = 0; virtual void _v50() = 0; virtual void _v51() = 0;
    virtual void _v52() = 0; virtual void _v53() = 0; virtual void _v54() = 0; virtual void _v55() = 0;
    virtual void _v56() = 0; virtual void _v57() = 0; virtual void _v58() = 0; virtual void _v59() = 0;
    virtual void _v60() = 0; virtual void _v61() = 0; virtual void _v62() = 0; virtual void _v63() = 0;
    virtual void _v64() = 0; virtual void _v65() = 0; virtual void _v66() = 0; virtual void _v67() = 0;
    virtual void _v68() = 0; virtual void _v69() = 0; virtual void _v70() = 0; virtual void _v71() = 0;
    virtual void _v72() = 0; virtual void _v73() = 0; virtual void _v74() = 0; virtual void _v75() = 0;
    virtual void _v76() = 0; virtual void _v77() = 0; virtual void _v78() = 0; virtual void _v79() = 0;
    virtual void _v80() = 0; virtual void _v81() = 0; virtual void _v82() = 0; virtual void _v83() = 0;
    virtual void _v84() = 0;
    virtual bool IsNavCapable() = 0; // slot 85 = +0x2a8
    virtual void _v86() = 0; virtual void _v87() = 0; virtual void _v88() = 0; virtual void _v89() = 0;
    virtual void _v90() = 0; virtual void _v91() = 0; virtual void _v92() = 0; virtual void _v93() = 0;
    virtual void _v94() = 0; virtual void _v95() = 0; virtual void _v96() = 0; virtual void _v97() = 0;
    virtual void _v98() = 0; virtual void _v99() = 0; virtual void _v100() = 0; virtual void _v101() = 0;
    virtual void _v102() = 0; virtual void _v103() = 0; virtual void _v104() = 0; virtual void _v105() = 0;
    virtual void _v106() = 0; virtual void _v107() = 0; virtual void _v108() = 0; virtual void _v109() = 0;
    virtual void _v110() = 0; virtual void _v111() = 0; virtual void _v112() = 0; virtual void _v113() = 0;
    virtual void _v114() = 0; virtual void _v115() = 0; virtual void _v116() = 0; virtual void _v117() = 0;
    virtual void _v118() = 0; virtual void _v119() = 0; virtual void _v120() = 0; virtual void _v121() = 0;
    virtual void _v122() = 0; virtual void _v123() = 0; virtual void _v124() = 0; virtual void _v125() = 0;
    virtual void* GetEnemy3F0() = 0; // slot 126 = +0x3f0
    virtual void* GetEnemy3F8() = 0; // slot 127 = +0x3f8
    virtual void _v128() = 0; virtual void _v129() = 0; virtual void _v130() = 0; virtual void _v131() = 0;
    virtual void _v132() = 0; virtual void _v133() = 0; virtual void _v134() = 0; virtual void _v135() = 0;
    virtual void _v136() = 0; virtual void _v137() = 0; virtual void _v138() = 0; virtual void _v139() = 0;
    virtual void _v140() = 0; virtual void _v141() = 0; virtual void _v142() = 0; virtual void _v143() = 0;
    virtual void _v144() = 0; virtual void _v145() = 0; virtual void _v146() = 0; virtual void _v147() = 0;
    virtual void _v148() = 0; virtual void _v149() = 0; virtual void _v150() = 0; virtual void _v151() = 0;
    virtual void _v152() = 0; virtual void _v153() = 0; virtual void _v154() = 0; virtual void _v155() = 0;
    virtual void _v156() = 0;
    virtual void OnForward4E8(void* pArg) = 0; // slot 157 = +0x4e8
    virtual void _v158() = 0; virtual void _v159() = 0; virtual void _v160() = 0; virtual void _v161() = 0;
    virtual void _v162() = 0; virtual void _v163() = 0; virtual void _v164() = 0; virtual void _v165() = 0;
    virtual void _v166() = 0; virtual void _v167() = 0; virtual void _v168() = 0; virtual void _v169() = 0;
    virtual void _v170() = 0; virtual void _v171() = 0; virtual void _v172() = 0; virtual void _v173() = 0;
    virtual void _v174() = 0; virtual void _v175() = 0; virtual void _v176() = 0; virtual void _v177() = 0;
    virtual void _v178() = 0; virtual void _v179() = 0; virtual void _v180() = 0; virtual void _v181() = 0;
    virtual void _v182() = 0; virtual void _v183() = 0; virtual void _v184() = 0; virtual void _v185() = 0;
    virtual void _v186() = 0; virtual void _v187() = 0; virtual void _v188() = 0; virtual void _v189() = 0;
    virtual void _v190() = 0; virtual void _v191() = 0; virtual void _v192() = 0; virtual void _v193() = 0;
    virtual void _v194() = 0; virtual void _v195() = 0; virtual void _v196() = 0; virtual void _v197() = 0;
    virtual void _v198() = 0; virtual void _v199() = 0; virtual void _v200() = 0; virtual void _v201() = 0;
    virtual void _v202() = 0; virtual void _v203() = 0; virtual void _v204() = 0; virtual void _v205() = 0;
    virtual void _v206() = 0; virtual void _v207() = 0; virtual void _v208() = 0; virtual void _v209() = 0;
    virtual void _v210() = 0; virtual void _v211() = 0; virtual void _v212() = 0; virtual void _v213() = 0;
    virtual void _v214() = 0; virtual void _v215() = 0; virtual void _v216() = 0; virtual void _v217() = 0;
    virtual void _v218() = 0; virtual void _v219() = 0; virtual void _v220() = 0; virtual void _v221() = 0;
    virtual void _v222() = 0; virtual void _v223() = 0; virtual void _v224() = 0; virtual void _v225() = 0;
    virtual void _v226() = 0; virtual void _v227() = 0; virtual void _v228() = 0; virtual void _v229() = 0;
    virtual void _v230() = 0; virtual void _v231() = 0; virtual void _v232() = 0; virtual void _v233() = 0;
    virtual void _v234() = 0; virtual void _v235() = 0; virtual void _v236() = 0; virtual void _v237() = 0;
    virtual void _v238() = 0; virtual void _v239() = 0; virtual void _v240() = 0; virtual void _v241() = 0;
    virtual void _v242() = 0; virtual void _v243() = 0; virtual void _v244() = 0; virtual void _v245() = 0;
    virtual void _v246() = 0; virtual void _v247() = 0; virtual void _v248() = 0; virtual void _v249() = 0;
    virtual void _v250() = 0; virtual void _v251() = 0; virtual void _v252() = 0; virtual void _v253() = 0;
    virtual void _v254() = 0; virtual void _v255() = 0; virtual void _v256() = 0; virtual void _v257() = 0;
    virtual void _v258() = 0; virtual void _v259() = 0; virtual void _v260() = 0; virtual void _v261() = 0;
    virtual void _v262() = 0; virtual void _v263() = 0; virtual void _v264() = 0; virtual void _v265() = 0;
    virtual void _v266() = 0; virtual void _v267() = 0; virtual void _v268() = 0; virtual void _v269() = 0;
    virtual void _v270() = 0; virtual void _v271() = 0; virtual void _v272() = 0; virtual void _v273() = 0;
    virtual void _v274() = 0; virtual void _v275() = 0; virtual void _v276() = 0; virtual void _v277() = 0;
    virtual void _v278() = 0; virtual void _v279() = 0; virtual void _v280() = 0; virtual void _v281() = 0;
    virtual void _v282() = 0; virtual void _v283() = 0; virtual void _v284() = 0; virtual void _v285() = 0;
    virtual void _v286() = 0; virtual void _v287() = 0; virtual void _v288() = 0; virtual void _v289() = 0;
    virtual void _v290() = 0; virtual void _v291() = 0; virtual void _v292() = 0; virtual void _v293() = 0;
    virtual void _v294() = 0; virtual void _v295() = 0; virtual void _v296() = 0; virtual void _v297() = 0;
    virtual void _v298() = 0; virtual void _v299() = 0; virtual void _v300() = 0; virtual void _v301() = 0;
    virtual void _v302() = 0; virtual void _v303() = 0; virtual void _v304() = 0; virtual void _v305() = 0;
    virtual void _v306() = 0; virtual void _v307() = 0; virtual void _v308() = 0; virtual void _v309() = 0;
    virtual void _v310() = 0; virtual void _v311() = 0; virtual void _v312() = 0; virtual void _v313() = 0;
    virtual void _v314() = 0; virtual void _v315() = 0; virtual void _v316() = 0; virtual void _v317() = 0;
    virtual void _v318() = 0; virtual void _v319() = 0; virtual void _v320() = 0; virtual void _v321() = 0;
    virtual void _v322() = 0; virtual void _v323() = 0; virtual void _v324() = 0; virtual void _v325() = 0;
    virtual void _v326() = 0; virtual void _v327() = 0; virtual void _v328() = 0; virtual void _v329() = 0;
    virtual void _v330() = 0; virtual void _v331() = 0; virtual void _v332() = 0; virtual void _v333() = 0;
    virtual void _v334() = 0; virtual void _v335() = 0; virtual void _v336() = 0; virtual void _v337() = 0;
    virtual void _v338() = 0; virtual void _v339() = 0; virtual void _v340() = 0; virtual void _v341() = 0;
    virtual void _v342() = 0; virtual void _v343() = 0; virtual void _v344() = 0; virtual void _v345() = 0;
    virtual void _v346() = 0; virtual void _v347() = 0; virtual void _v348() = 0; virtual void _v349() = 0;
    virtual void _v350() = 0; virtual void _v351() = 0; virtual void _v352() = 0; virtual void _v353() = 0;
    virtual void _v354() = 0; virtual void _v355() = 0; virtual void _v356() = 0; virtual void _v357() = 0;
    virtual void _v358() = 0; virtual void _v359() = 0; virtual void _v360() = 0; virtual void _v361() = 0;
    virtual void _v362() = 0; virtual void _v363() = 0; virtual void _v364() = 0; virtual void _v365() = 0;
    virtual void _v366() = 0; virtual void _v367() = 0; virtual void _v368() = 0; virtual void _v369() = 0;
    virtual void _v370() = 0; virtual void _v371() = 0; virtual void _v372() = 0; virtual void _v373() = 0;
    virtual void _v374() = 0; virtual void _v375() = 0; virtual void _v376() = 0; virtual void _v377() = 0;
    virtual void _v378() = 0; virtual void _v379() = 0; virtual void _v380() = 0; virtual void _v381() = 0;
    virtual void _v382() = 0; virtual void _v383() = 0; virtual void _v384() = 0; virtual void _v385() = 0;
    virtual void _v386() = 0; virtual void _v387() = 0; virtual void _v388() = 0; virtual void _v389() = 0;
    virtual void _v390() = 0; virtual void _v391() = 0; virtual void _v392() = 0; virtual void _v393() = 0;
    virtual void _v394() = 0; virtual void _v395() = 0; virtual void _v396() = 0; virtual void _v397() = 0;
    virtual void _v398() = 0; virtual void _v399() = 0; virtual void _v400() = 0;
    virtual void OnEventC88(const CAI_EventPair* pEvt) = 0; // slot 401 = +0xc88
    virtual void _v402() = 0; virtual void _v403() = 0; virtual void _v404() = 0; virtual void _v405() = 0;
    virtual void _v406() = 0; virtual void _v407() = 0; virtual void _v408() = 0; virtual void _v409() = 0;
    virtual s32 GetOverrideSchedule() = 0; // slot 410 = +0xcd0
};

struct CAI_EntityRef
{
    u8 _pad00[0x08];
    u32 m_hHandle;               // +0x08
};

struct CAI_ActorSched : CAI_ActorVtbl
{
    u8 _pad08[0x60];
    void* m_pField68;            // +0x68
    u8 _pad70[0x08];
    const char* m_pszName;       // +0x78
    u8 _pad80[0x338];
    void* m_pField3B8;           // +0x3b8
    u8 _pad3c0[0xd9];
    u8 m_bDormant;               // +0x499
    u8 _pad49a[0x11e];
    f32 m_flField5B8;            // +0x5b8
    u8 _pad5bc[0x558];
    f32 m_flFieldB14;            // +0xb14
    u8 _padb18[0x1dc];
    u8 m_bFlagCF4;               // +0xcf4
    u8 _padcf5[0x0f];
    s32 m_nFieldD04;             // +0xd04
    u8 _padD08[0xb8];
    u8 m_bFlagDC0;               // +0xdc0
    u8 _padDC1[0x21f];
    s32 m_nFieldFE0;             // +0xfe0
    u8 _padFE4[0x4994];
    CAI_ScheduleDesc* m_pPrevSched; // +0x5978
    CAI_ScheduleDesc* m_pCurSched;  // +0x5980
    s32 m_nNamedSchedId;         // +0x5988
    u8 _pad598c[0x08];
    s32 m_nTaskStatus;           // +0x5994
    u8 _pad5998[0x08];
    s32 m_nState59A0;            // +0x59a0
    u8 _pad59a4[0x64];
    CAI_BehaviorVtbl* m_pBehavior; // +0x5a08
    u8 _pad5a10[0x20];
    u8 m_bFlag5A30;              // +0x5a30
    u8 _pad5a31[0x03];
    u32 m_nCond5A34;             // +0x5a34
    u32 m_nCond5A38;             // +0x5a38
    u8 _pad5a3c[0x30];
    s32 m_nState5A6C;            // +0x5a6c
    u8 _pad5a70[0x26];
    u8 m_bFlag5A96;              // +0x5a96
    u8 _pad5a97[0x1d];
    s32 m_nField5AB4;            // +0x5ab4
    u8 _pad5ab8[0x88];
    s32 m_nSettingsIdx;          // +0x5b40
    u32 _pad5b44;                // +0x5b44
    CAI_ProfileData* m_pProfile; // +0x5b48
    u8 _pad5b50[0x48];
    u32 m_hTarget5B98;           // +0x5b98
    u8 _pad5b9c[0x4c];
    f32 m_flTime5BE8;            // +0x5be8
    u8 _pad5bec[0x10];
    u32 m_nFlags5BFC;            // +0x5bfc
    u8 _pad5c00[0x28];
    CAI_NavStateEx* m_pNav;      // +0x5c28
    u8 _pad5c30[0x28];
    f32 m_flTimer5C58;           // +0x5c58
    u8 _pad5c5c[0x0c];
    f32 m_flField5C68;           // +0x5c68
    u8 _pad5c6c[0x64];
    CAI_EnemiesList* m_pEnemies; // +0x5cd0
    u32 m_nFlags5CD8;            // +0x5cd8
    u8 _pad5cdc[0x38];
    f32 m_flCooldown5D14;        // +0x5d14
    f32 m_flCooldown5D18;        // +0x5d18
    u8 _pad5d1c[0xb4];
    CAI_SquadEx* m_pSquad;       // +0x5dd0
    u8 _pad5dd8[0x48];
    u8 m_TaskSubObj5E20[0x94];   // +0x5e20
    f32 m_flEnemyDistMin;        // +0x5eb4
    f32 m_flEnemyDistMax;        // +0x5eb8
    u8 _pad5ebc[0x74];
    void* m_pField5F30;          // +0x5f30
    u8 _pad5f38[0x8c];
    Vector m_vecTarget5FC4;      // +0x5fc4
    s32 m_nTargetMode5FD0;       // +0x5fd0
    u32 _pad5fd4;                // +0x5fd4
    s32 m_nActionSlot5FD8;       // +0x5fd8
    u8 _pad5fdc[0x40c];
    void* m_pSavedPtr63E8;       // +0x63e8
    u8 _pad63f0[0x0d];
    u8 m_bFlag63FD;              // +0x63fd
    u8 _pad63fe[0x1ca];
    f32 m_flDist65C8;            // +0x65c8
    u8 _pad65cc[0x24];
    void* m_pField65F0;          // +0x65f0
};

struct CAI_SettingsSched
{
    u8 _pad00[0xbd4];
    f32 m_flFieldBD4;            // +0xbd4
    f32 m_flFieldBD8;            // +0xbd8
    u8 _padbdc[0x500];
    s32 m_nField10DC;            // +0x10dc
    u8 _pad10e0[0x802];
    bool m_bFlag18E2;            // +0x18e2
    u8 _pad18e3[0x45];
    f32 m_flField1928;           // +0x1928
    u8 _pad192c[0x124];
    u8 m_bFlag1A50;              // +0x1a50
    u8 _pad1a51[0x3bf];
};
static_assert(sizeof(CAI_SettingsSched) == 0x1e10, "CAI_SettingsSched size mismatch");

struct CAI_GlobalVars
{
    u8 _pad00[0x10];
    f32 m_flCurTime;             // +0x10
};

struct CAI_NamedSchedRec
{
    s32 m_nId;                   // +0x00
    u8 _pad04[0xb4];
};
static_assert(sizeof(CAI_NamedSchedRec) == 0xb8, "CAI_NamedSchedRec size mismatch");

struct CAI_VecResult
{
    u32 m_nHeader;               // +0x00
    Vector m_vecA;               // +0x04
    Vector m_vecB;               // +0x10
};

extern "C" {
extern CAI_SettingsSched* g_pAISettingsSched;
extern CAI_GlobalVars* g_pAIGlobals;
extern const char* g_pszSchedNamesArr[];
extern void* g_pSchedNameLookup;
extern CAI_NamedSchedRec g_NamedSchedTable[];
extern const char g_szAIEmpty[];
extern const char g_szAISquadErrA[];
extern const char g_szAISquadErrB[];
extern const char g_szAISquadErrC[];
extern const char g_szAIProfileNegErr[];

void CAI_FinishReset5C68(CAI_ActorSched* self);
void CAI_HandleModifier(void* self, s32 nIdx);
void Script_RaiseErrorAI(const char* pszFmt, ...);
void* CAI_DefaultBehavior100(CAI_ActorSched* self);
void CAI_DefaultBehaviorE0(CAI_ActorSched* self);
bool CAI_CheckPreCondition(void* self);
void CAI_RunPostAction(void* self);
void CAI_Enemies_OpA(CAI_EnemiesList* pList, void* pEnemy);
void CAI_Enemies_OpB(CAI_EnemiesList* pList, void* pEnemy);
void CAI_Enemies_OpC(CAI_EnemiesList* pList, void* pEnemy);
void CAI_UpdateThinkState(CAI_ActorSched* self);
void CAI_RestoreBase3B8(CAI_ActorSched* self);
void CAI_ClearStateA(void* self, s32 a2, s32 a3);
void CAI_ForwardStateB(void* self, s32 nArg);
void CAI_ClearSubObj5E20(void* pSubObj);
void CAI_LeaveCurrentSquad(CAI_ActorSched* self);
u8* CAI_FindActionSlot(CAI_ActorSched* self);
void CAI_SetEnemyLKPInternal(CAI_ActorSched* self, void* pEnt, const Vector* pPos, s32 nFlags, void* pExtra);
CAI_VecResult* CAI_QueryVecArg(void* pVM, void* pActor, s32* pOutRet);
void sq_pushvector_ai(void* pVM, const Vector* pVec);
void CAI_OnEnterSched4B(CAI_ActorSched* self, s32 nArg);
f32 CAI_SquadGetTime(CAI_SquadEx* pSquad);
s32 CAI_LookupSchedName(void* pTable, const char* pszName);
u8 CAI_EnemyMap_Find(void* pMap, void** pKey);
}

// @decomp va=0x140ed95f0 symbol=CAI_CheckSchedule1D status=cleaned name=sub_140ed95f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_CheckSchedule1D(const CAI_ActorSched* self)
{
    if (self->m_bFlag5A96 != 0)
        return 0;
    return (self->m_nState59A0 != 0x1d) ? 0x1d : 0;
}

// @decomp va=0x140ed9660 symbol=CAI_GetEnemySchedFlag status=cleaned name=sub_140ed9660 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_GetEnemySchedFlag(CAI_ActorSched* self)
{
    return self->GetEnemy3F8() ? 0x20 : 0;
}

// @decomp va=0x140ebf200 symbol=CAI_ValidateModifierIndex status=cleaned name=sub_140ebf200 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ValidateModifierIndex(void* self, s32 nIdx)
{
    if ((u32)nIdx <= 0x22U)
    {
        CAI_HandleModifier(self, nIdx);
        return;
    }
    Script_RaiseErrorAI("modifier with value %d does not index %d", nIdx, 0x23);
}

// @decomp va=0x140ebfe20 symbol=CAI_ForwardAndReturnArg status=cleaned name=sub_140ebfe20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_ForwardAndReturnArg(CAI_ActorSched* self, void* pArg)
{
    self->OnForward4E8(pArg);
    return pArg;
}

// @decomp va=0x140edbb90 symbol=CAI_GetOverrideOrDefaultSched status=cleaned name=sub_140edbb90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_GetOverrideOrDefaultSched(CAI_ActorSched* self)
{
    s32 nSched = self->GetOverrideSchedule();
    return nSched ? nSched : 12;
}

// @decomp va=0x140e81350 symbol=CAI_PushEventPair status=cleaned name=sub_140e81350 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_PushEventPair(CAI_ActorSched* self, s32 nEventId, f32 flTime)
{
    CAI_EventPair evt;
    evt.m_nEventId = nEventId;
    evt.m_flTime = flTime;
    self->OnEventC88(&evt);
}

// @decomp va=0x140ede250 symbol=CAI_DelegateBehavior100 status=cleaned name=shared_vfunc_ede250 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_DelegateBehavior100(CAI_ActorSched* self)
{
    CAI_BehaviorVtbl* pBeh = self->m_pBehavior;
    if (pBeh)
        return pBeh->OnBehavior100();
    return CAI_DefaultBehavior100(self);
}

// @decomp va=0x140ede280 symbol=CAI_DelegateBehaviorE0 status=cleaned name=shared_vfunc_ede280 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_DelegateBehaviorE0(CAI_ActorSched* self)
{
    CAI_BehaviorVtbl* pBeh = self->m_pBehavior;
    self->m_bFlag5A30 = 1;
    if (pBeh)
    {
        pBeh->OnBehaviorE0();
        return;
    }
    CAI_DefaultBehaviorE0(self);
}

// @decomp va=0x140e9a7e0 symbol=CAI_SetEnemyDistMin status=cleaned name=sub_140e9a7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetEnemyDistMin(CAI_ActorSched* self, f32 flDist)
{
    if (flDist < 0.0f)
    {
        Script_RaiseErrorAI("enemyDist(%f) must be greater than or equal to 0", (f64)flDist);
        return;
    }
    self->m_flEnemyDistMin = flDist;
}

// @decomp va=0x140e9a850 symbol=CAI_SetEnemyDistMax status=cleaned name=sub_140e9a850 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetEnemyDistMax(CAI_ActorSched* self, f32 flDist)
{
    if (flDist < 0.0f)
    {
        Script_RaiseErrorAI("enemyDist(%f) must be greater than or equal to 0", (f64)flDist);
        return;
    }
    self->m_flEnemyDistMax = flDist;
}

// @decomp va=0x140ea4750 symbol=CAI_EnemiesUpdateA status=cleaned name=shared_vfunc_ea4750 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_EnemiesUpdateA(CAI_ActorSched* self)
{
    CAI_EnemiesList* pList = self->m_pEnemies;
    CAI_Enemies_OpA(pList, self->GetEnemy3F0());
}

// @decomp va=0x140ea4780 symbol=CAI_EnemiesUpdateB status=cleaned name=shared_vfunc_ea4780 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_EnemiesUpdateB(CAI_ActorSched* self)
{
    CAI_EnemiesList* pList = self->m_pEnemies;
    CAI_Enemies_OpB(pList, self->GetEnemy3F0());
}

// @decomp va=0x140ea49e0 symbol=CAI_EnemiesUpdateC status=cleaned name=sub_140ea49e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_EnemiesUpdateC(CAI_ActorSched* self)
{
    CAI_EnemiesList* pList = self->m_pEnemies;
    CAI_Enemies_OpC(pList, self->GetEnemy3F8());
}

// @decomp va=0x140ec0750 symbol=CAI_HasTargetOrEnemy status=cleaned name=sub_140ec0750 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_HasTargetOrEnemy(CAI_ActorSched* self)
{
    if (self->m_nTargetMode5FD0 != 0)
        return true;
    return self->GetEnemy3F8() != nullptr;
}

// @decomp va=0x140e98e30 symbol=CAI_CheckAndThink status=cleaned name=shared_vfunc_e98e30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CheckAndThink(CAI_ActorSched* self)
{
    if (self->m_bDormant == 0 && self->m_pField68 != nullptr && self->m_pField3B8 == nullptr)
    {
        CAI_UpdateThinkState(self);
    }
    return true;
}

// @decomp va=0x140ebfd70 symbol=CAI_SetProfileFloat1C status=cleaned name=sub_140ebfd70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetProfileFloat1C(CAI_ActorSched* self, f32 flVal)
{
    CAI_ProfileData* pProfile = self->m_pProfile;
    if (flVal < 0.0f)
    {
        Script_RaiseErrorAI(g_szAIProfileNegErr, (f64)flVal);
        return;
    }
    pProfile->m_flField1C = flVal;
}

// @decomp va=0x140ed8730 symbol=CAI_SetTimer5C58 status=cleaned name=sub_140ed8730 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetTimer5C58(CAI_ActorSched* self, bool bEnable)
{
    if (bEnable)
    {
        self->m_flTimer5C58 = g_pAIGlobals->m_flCurTime;
        return;
    }
    self->m_flTimer5C58 = FLT_MAX;
}

// @decomp va=0x140e976a0 symbol=CAI_RestoreField3B8 status=cleaned name=shared_vfunc_e976a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_RestoreField3B8(CAI_ActorSched* self)
{
    if (!self->m_pField3B8 && self->m_pSavedPtr63E8)
        self->m_pField3B8 = self->m_pSavedPtr63E8;
    self->m_pSavedPtr63E8 = nullptr;
    CAI_RestoreBase3B8(self);
}

// @decomp va=0x140eb88c0 symbol=CAI_ClearAndForwardState status=cleaned name=shared_vfunc_eb88c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ClearAndForwardState(void* self, s32 nArg)
{
    CAI_ClearStateA(self, 0, 0);
    CAI_ForwardStateB(self, nArg);
}

// @decomp va=0x140e9a020 symbol=CAI_ResetTaskSubObj status=cleaned name=sub_140e9a020 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ResetTaskSubObj(CAI_ActorSched* self)
{
    CAI_ClearSubObj5E20(self->m_TaskSubObj5E20);
    if (self->m_nTaskStatus != 4)
        self->m_nTaskStatus = 3;
}

// @decomp va=0x140ea41c0 symbol=CAI_SetTargetHandle5B98 status=cleaned name=sub_140ea41c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetTargetHandle5B98(CAI_ActorSched* self, const CAI_EntityRef* pEnt)
{
    if (pEnt)
    {
        self->m_hTarget5B98 = pEnt->m_hHandle;
        self->m_flTime5BE8 = -1.0f;
        return;
    }
    self->m_hTarget5B98 = 0xFFFFFFFFU;
    self->m_flTime5BE8 = -1.0f;
}

// @decomp va=0x140e9a820 symbol=CAI_GetEnemyDistMax status=cleaned name=sub_140e9a820 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetEnemyDistMax(const CAI_ActorSched* self)
{
    f32 flOverride = self->m_flEnemyDistMax;
    if (flOverride >= 0.0f)
        return flOverride;
    return g_pAISettingsSched[self->m_nSettingsIdx].m_flField1928;
}

// @decomp va=0x140edd4f0 symbol=CAI_SetSquad status=cleaned name=shared_vfunc_edd4f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetSquad(CAI_ActorSched* self, CAI_SquadEx* pSquad)
{
    if (self->m_pSquad != pSquad)
    {
        CAI_LeaveCurrentSquad(self);
        self->m_pSquad = pSquad;
    }
}

// @decomp va=0x140ec0a70 symbol=CAI_ResetActionSlot status=cleaned name=sub_140ec0a70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ResetActionSlot(CAI_ActorSched* self)
{
    u8* pSlot = CAI_FindActionSlot(self);
    if (pSlot)
    {
        *(u32*)(((uintptr_t)pSlot + 0x11) & ~3ULL) = 0xFFFFFFFFU;
    }
    self->m_nActionSlot5FD8 = 0;
}

// @decomp va=0x140ebf660 symbol=CAI_SquadSetFlag2 status=cleaned name=sub_140ebf660 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SquadSetFlag2(CAI_ActorSched* self)
{
    CAI_SquadEx* pSquad = self->m_pSquad;
    if (!pSquad)
    {
        Script_RaiseErrorAI(g_szAISquadErrA, self->m_pszName ? self->m_pszName : g_szAIEmpty);
        return;
    }
    pSquad->m_nSquadFlags |= 2U;
}

// @decomp va=0x140ebf6a0 symbol=CAI_SquadClearFlag2 status=cleaned name=sub_140ebf6a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SquadClearFlag2(CAI_ActorSched* self)
{
    CAI_SquadEx* pSquad = self->m_pSquad;
    if (!pSquad)
    {
        Script_RaiseErrorAI(g_szAISquadErrB, self->m_pszName ? self->m_pszName : g_szAIEmpty);
        return;
    }
    pSquad->m_nSquadFlags &= ~2U;
}

// @decomp va=0x140ec0e50 symbol=CAI_SetEnemyLKP status=cleaned name=sub_140ec0e50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetEnemyLKP(
    CAI_ActorSched* self, void* pEnt, const Vector* pPos)
{
    if (!pEnt)
    {
        Script_RaiseErrorAI("SetEnemyLKP: argument is not a valid entity");
        return;
    }
    CAI_SetEnemyLKPInternal(self, pEnt, pPos, 7, nullptr);
}

// @decomp va=0x140e991b0 symbol=CAI_SetCooldown5D14 status=cleaned name=sub_140e991b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetCooldown5D14(CAI_ActorSched* self)
{
    self->m_flCooldown5D14 = g_pAISettingsSched[self->m_nSettingsIdx].m_flFieldBD4 + g_pAIGlobals->m_flCurTime;
}

// @decomp va=0x140e991f0 symbol=CAI_SetCooldown5D18 status=cleaned name=sub_140e991f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetCooldown5D18(CAI_ActorSched* self)
{
    self->m_flCooldown5D18 = g_pAISettingsSched[self->m_nSettingsIdx].m_flFieldBD8 + g_pAIGlobals->m_flCurTime;
}

// @decomp va=0x140ebc5f0 symbol=CAI_GetFallbackSchedule status=cleaned name=sub_140ebc5f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_GetFallbackSchedule(const CAI_ActorSched* self)
{
    if (self->m_bFlag63FD != 0)
        return 0x4c;
    return (g_pAISettingsSched[self->m_nSettingsIdx].m_bFlag1A50 != 0) ? 4 : 3;
}

// @decomp va=0x140ebfb70 symbol=CAI_PushVectorArg4 status=cleaned name=sub_140ebfb70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_PushVectorArg4(void* pActor, void* pVM)
{
    s32 nRet;
    CAI_VecResult* pRes = CAI_QueryVecArg(pVM, pActor, &nRet);
    if (pRes)
        sq_pushvector_ai(pVM, &pRes->m_vecA);
    return nRet;
}

// @decomp va=0x140ebfbb0 symbol=CAI_PushVectorArg10 status=cleaned name=sub_140ebfbb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_PushVectorArg10(void* pActor, void* pVM)
{
    s32 nRet;
    CAI_VecResult* pRes = CAI_QueryVecArg(pVM, pActor, &nRet);
    if (pRes)
        sq_pushvector_ai(pVM, &pRes->m_vecB);
    return nRet;
}

// @decomp va=0x140e8e250 symbol=CAI_CheckSetting18E2Sched41 status=cleaned name=shared_vfunc_e8e250 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CheckSetting18E2Sched41(const CAI_ActorSched* self, bool bForce)
{
    if (!bForce && self->m_pCurSched && self->m_pCurSched->m_iScheduleID == 0x41)
        return false;
    return g_pAISettingsSched[self->m_nSettingsIdx].m_bFlag18E2;
}

// @decomp va=0x140ebf600 symbol=CAI_SquadEnableAndSetTime status=cleaned name=sub_140ebf600 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SquadEnableAndSetTime(CAI_ActorSched* self)
{
    CAI_SquadEx* pSquad = self->m_pSquad;
    if (!pSquad)
    {
        Script_RaiseErrorAI(g_szAISquadErrC, self->m_pszName ? self->m_pszName : g_szAIEmpty);
        return;
    }
    pSquad->m_nSquadFlags |= 2U;
    pSquad->m_flField110 = CAI_SquadGetTime(pSquad);
}

// @decomp va=0x140ec1040 symbol=CAI_SetTargetPosMode1 status=cleaned name=sub_140ec1040 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetTargetPosMode1(CAI_ActorSched* self, const Vector* pPos)
{
    if (!self->GetEnemy3F8())
        self->m_nCond5A34 |= 0x40000000U;
    self->m_vecTarget5FC4.x = pPos->x;
    self->m_vecTarget5FC4.y = pPos->y;
    self->m_vecTarget5FC4.z = pPos->z;
    self->m_nTargetMode5FD0 = 1;
}

// @decomp va=0x140ec10a0 symbol=CAI_SetTargetPosMode2 status=cleaned name=sub_140ec10a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetTargetPosMode2(CAI_ActorSched* self, const Vector* pPos)
{
    if (!self->GetEnemy3F8())
        self->m_nCond5A34 |= 0x40000000U;
    self->m_vecTarget5FC4.x = pPos->x;
    self->m_vecTarget5FC4.y = pPos->y;
    self->m_vecTarget5FC4.z = pPos->z;
    self->m_nTargetMode5FD0 = 2;
}

// @decomp va=0x140ea4980 symbol=CAI_MarkEnemyMemorySeen status=cleaned name=sub_140ea4980 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_MarkEnemyMemorySeen(CAI_ActorSched* self)
{
    CAI_EnemiesList* pList = self->m_pEnemies;
    void* pEnemy = self->GetEnemy3F8();
    void* pKey = (pEnemy == (void*)1) ? nullptr : pEnemy;
    u8 nSlot = CAI_EnemyMap_Find(pList->m_MapHeader, &pKey);
    if (nSlot != 0xFF)
    {
        CAI_EnemyMemEntry* pEntry = pList->m_pSlots[nSlot].m_pEntry;
        if (pEntry)
            pEntry->m_bFlag51 = 1;
    }
}

// @decomp va=0x140ebf7c0 symbol=CAI_GetEnemyMemoryTime status=cleaned name=sub_140ebf7c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetEnemyMemoryTime(CAI_ActorSched* self, void* pEnemy)
{
    CAI_EnemiesList* pList = self->m_pEnemies;
    void* pKey = (pEnemy == (void*)1) ? nullptr : pEnemy;
    u8 nSlot = CAI_EnemyMap_Find(pList->m_MapHeader, &pKey);
    if (nSlot != 0xFF)
    {
        CAI_EnemyMemEntry* pEntry = pList->m_pSlots[nSlot].m_pEntry;
        if (pEntry)
            return pEntry->m_flLastSeenTime;
    }
    return 0.0f;
}
