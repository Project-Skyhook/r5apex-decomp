// Particle & Game Script Bindings (DataTable, ScriptDamageInfo, Playlist & Team VM Wrappers)
// Source Engine particles / script binding module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct CScriptDamageInfo2
{
    u8 _pad00[0x4c];
    u32 m_nField4C;          // +0x4c
};

struct CScriptDamageInfoHolder2
{
    CScriptDamageInfo2* m_pMutable;        // +0x00
    const CScriptDamageInfo2* m_pReadOnly; // +0x08
};

struct SQObject2
{
    union
    {
        struct
        {
            u32 m_nType;     // +0x00
            u32 m_nPad;      // +0x04
            union
            {
                u64 raw;
                s32 i;
                f32 f;
                u8* ptr;
            };
        };
        struct
        {
            u32 m_nVecType;  // +0x00
            f32 x;           // +0x04
            f32 y;           // +0x08
            f32 z;           // +0x0c
        } vec;
    };
};

struct SQSharedState2
{
    u8 _pad00[0x4428];
    void* m_pErrorContext;   // +0x4428
    s32 m_nAllocBucket;      // +0x4430
    u32 _pad4434;
    s32 m_nErrorFlag;        // +0x4438
};

struct HSQUIRRELVM2
{
    u8 _pad00[0x58];
    SQObject2* m_pStackBase; // +0x58
    SQSharedState2* m_pSS;   // +0x60
};

struct SScriptHistoryEntry
{
    char m_szNameA[0x41];    // +0x00
    char m_szNameB[0x243];   // +0x41
}; // sizeof = 0x284

struct SGlobalState8021
{
    u8 _pad00[0x8021];
    u8 m_bFlag8021;          // +0x8021
};

class CPlayerScriptEnt
{
public:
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
    virtual void _v84() = 0; virtual void _v85() = 0; virtual void _v86() = 0; virtual void _v87() = 0;
    virtual void _v88() = 0; virtual void _v89() = 0; virtual void _v90() = 0; virtual void _v91() = 0;
    virtual void _v92() = 0;
    virtual u8 IsPlayer() = 0; // +0x2e8 (slot 93)
};

class ITeamNameObj
{
public:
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
    virtual void _v276() = 0;
    virtual const char* GetTeamName() = 0; // +0x8a8 (slot 277)
};

class IPlaylistHistorySink
{
public:
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0;
    virtual void OnMapName(const char* pszName) = 0; // +0x70 (slot 14)
};

class IEnginePlaylistScript
{
public:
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
    virtual void _v076() = 0; virtual void _v077() = 0;
    virtual const char* GetPlaylistNameByIndex(s32 nIdx) = 0;              // +0x270 (slot 78)
    virtual const char* GetPlaylistVarA(const char* a, const char* b) = 0; // +0x278 (slot 79)
    virtual const char* GetPlaylistVarB(const char* a, const char* b) = 0; // +0x280 (slot 80)
    virtual void _v081() = 0; virtual void _v082() = 0; virtual void _v083() = 0; virtual void _v084() = 0;
    virtual void _v085() = 0; virtual void _v086() = 0; virtual void _v087() = 0; virtual void _v088() = 0;
    virtual const char* GetPlaylistVarC(const char* a, const char* b) = 0; // +0x2c8 (slot 89)
    virtual void _v090() = 0;
    virtual const char* GetCurrentPlaylistName() = 0;                      // +0x2d8 (slot 91)
    virtual void _v092() = 0; virtual void _v093() = 0; virtual void _v094() = 0; virtual void _v095() = 0;
    virtual void _v096() = 0;
    virtual const char* GetCurrentPlaylistGamemode(u8 nIdx) = 0;           // +0x308 (slot 97)
    virtual const char* GetPlaylistGamemode(const char* pszName, u8 nIdx) = 0; // +0x310 (slot 98)
    virtual void _v099() = 0; virtual void _v100() = 0; virtual void _v101() = 0; virtual void _v102() = 0;
    virtual void _v103() = 0; virtual void _v104() = 0; virtual void _v105() = 0; virtual void _v106() = 0;
    virtual u8 QueryFlag358() = 0;                                         // +0x358 (slot 107)
    virtual void _v108() = 0; virtual void _v109() = 0; virtual void _v110() = 0;
    virtual u8 QueryFlag378() = 0;                                         // +0x378 (slot 111)
    virtual u8 QueryFlag380() = 0;                                         // +0x380 (slot 112)
    virtual void _v113() = 0; virtual void _v114() = 0; virtual void _v115() = 0; virtual void _v116() = 0;
    virtual void _v117() = 0; virtual void _v118() = 0; virtual void _v119() = 0; virtual void _v120() = 0;
    virtual void _v121() = 0; virtual void _v122() = 0; virtual void _v123() = 0; virtual void _v124() = 0;
    virtual void _v125() = 0; virtual void _v126() = 0; virtual void _v127() = 0; virtual void _v128() = 0;
    virtual void _v129() = 0; virtual void _v130() = 0; virtual void _v131() = 0; virtual void _v132() = 0;
    virtual void _v133() = 0; virtual void _v134() = 0; virtual void _v135() = 0; virtual void _v136() = 0;
    virtual void _v137() = 0; virtual void _v138() = 0; virtual void _v139() = 0; virtual void _v140() = 0;
    virtual void _v141() = 0; virtual void _v142() = 0; virtual void _v143() = 0; virtual void _v144() = 0;
    virtual void _v145() = 0; virtual void _v146() = 0; virtual void _v147() = 0; virtual void _v148() = 0;
    virtual void _v149() = 0; virtual void _v150() = 0; virtual void _v151() = 0; virtual void _v152() = 0;
    virtual u8 QueryFlag4C8() = 0;                                         // +0x4c8 (slot 153)
    virtual u8 QueryFlag4D0() = 0;                                         // +0x4d0 (slot 154)
};

extern "C" {
extern u8 g_ScriptDamageInfoClass2[16];
extern u8 g_ScriptEntityClass2[16];
extern u8 g_bScriptGlobalFlagCEE8;
extern u32 g_nHistoryHeadIdx;
extern SScriptHistoryEntry g_HistoryEntries[100];
extern IPlaylistHistorySink* g_pHistorySink;
extern ITeamNameObj** g_ppTeams2;
extern s32 g_nTeamCount2;
extern IEnginePlaylistScript* g_pEnginePlaylist;
extern SGlobalState8021* g_pGlobalState8021;
extern const char g_szDefaultEmptyStr[];

u8 DamageInfo_IsHeadshotHelper(const SQObject2* pObj);
void* DamageInfo_GetWeaponEnt(const SQObject2* pObj);
void* DamageInfo_GetInflictorEnt(const SQObject2* pObj);
void* DamageInfo_GetAttackerEnt(const SQObject2* pObj);
void SQ_PushEntity(HSQUIRRELVM2* v, void* pEnt);
void Script_OnStringAndEntity(const char* pszStr, void* pEnt);

s32 DataTable_SetActiveHelper(HSQUIRRELVM2* v);
void Script_TwoStringsHelper(const char* a, const char* b);
void Script_VoidAction5370();
void Script_TwoInts5270(s32 a, s32 b);
void Script_TwoInts5200(s32 a, s32 b);
void Script_Strncpy(char* pDst, const char* pSrc, size_t nMax);
void Script_SetFlagIntBool810(s32 nIdx, u8 bVal);
void Script_SetFlagIntBool760(s32 nIdx, u8 bVal);
u8 Script_CheckTwoIntsA40(s32 a, s32 b);
u8 Script_CheckTwoInts920(s32 a, s32 b);
const char* Script_GetString660();
const char* Script_GetStrByStrTwoInts(const char* pszStr, s32 a, s32 b);
const char* Script_GetStrByTwoInts(s32 a, s32 b);
const char* Script_GetStrByStrIntStr(const char* a, s32 b, const char* c);
void* Script_SpawnParticleEffect(s32 nEffectIdx, const Vector* pOrigin, const Vector* pAngles);
}

static __forceinline s32 SQ_ArgToInt(const SQObject2& obj)
{
    if (obj.m_nType == 0x5000002u)
        return obj.i;
    return (s32)obj.f;
}

static __forceinline s32 SQ_FinishReturn(HSQUIRRELVM2* v, s32 nRet)
{
    SQSharedState2* pSS = v->m_pSS;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    ScriptNative::PopPendingError(pSS->m_pErrorContext, v);
    return -1;
}

static __forceinline s32 SQ_FinishReturnVar(HSQUIRRELVM2* v, s32 nRet)
{
    SQSharedState2* pSS = v->m_pSS;
    if (pSS->m_nErrorFlag != 0)
    {
        ScriptNative::PopPendingError(pSS->m_pErrorContext, v);
        return -1;
    }
    return nRet;
}

// ============================================================================
// DataTable & ScriptDamageInfo VM Bindings
// ============================================================================

// @decomp va=0x140bc29f0 symbol=SQ_DataTable_SetActive status=cleaned name=SQ_DataTable_SetActive subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DataTable_SetActive(HSQUIRRELVM2* v)
{
    s32 nRet = DataTable_SetActiveHelper(v);
    return SQ_FinishReturnVar(v, nRet);
}

// @decomp va=0x140bc4ce0 symbol=SQ_DamageInfo_GetWeaponFlag26D status=cleaned name=SQ_DamageInfo_GetWeaponFlag26D subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetWeaponFlag26D(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    const SQObject2* pArg0 = (arg0.m_nType == 0x1000001u) ? nullptr : &arg0;
    u8 bVal = DamageInfo_IsHeadshotHelper(pArg0);
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc4fb0 symbol=SQ_DamageInfo_IsField4CBit21Clear status=cleaned name=SQ_DamageInfo_IsField4CBit21Clear subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_IsField4CBit21Clear(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    u32 bVal;
    if (arg0.m_nType != 0x1000001u)
    {
        CScriptDamageInfoHolder2* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder2>(v, &arg0, g_ScriptDamageInfoClass2);
        if (pHolder)
        {
            bVal = (~(pHolder->m_pReadOnly->m_nField4C >> 21)) & 1u;
            goto push_bool;
        }
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    bVal = 0;
push_bool:
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc5e10 symbol=SQ_DamageInfo_GetWeapon status=cleaned name=SQ_DamageInfo_GetWeapon subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetWeapon(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    const SQObject2* pArg0 = (arg0.m_nType == 0x1000001u) ? nullptr : &arg0;
    void* pEnt = DamageInfo_GetWeaponEnt(pArg0);
    SQ_PushEntity(v, pEnt);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc5e80 symbol=SQ_DamageInfo_GetInflictor status=cleaned name=SQ_DamageInfo_GetInflictor subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetInflictor(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    const SQObject2* pArg0 = (arg0.m_nType == 0x1000001u) ? nullptr : &arg0;
    void* pEnt = DamageInfo_GetInflictorEnt(pArg0);
    SQ_PushEntity(v, pEnt);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc5ef0 symbol=SQ_DamageInfo_GetAttacker status=cleaned name=SQ_DamageInfo_GetAttacker subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_DamageInfo_GetAttacker(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    const SQObject2* pArg0 = (arg0.m_nType == 0x1000001u) ? nullptr : &arg0;
    void* pEnt = DamageInfo_GetAttackerEnt(pArg0);
    SQ_PushEntity(v, pEnt);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc5ff0 symbol=SQ_Script_StringAndEntity status=cleaned name=SQ_Script_StringAndEntity subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_StringAndEntity(HSQUIRRELVM2* v)
{
    SQObject2 arg1 = v->m_pStackBase[2];
    void* pEnt = ScriptNative::Cast<CPlayerScriptEnt>(v, &arg1, g_ScriptEntityClass2);
    const char* pszStr = (const char*)(v->m_pStackBase[1].ptr + 0x40);
    Script_OnStringAndEntity(pszStr, pEnt);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc6100 symbol=SQ_Script_ValidatePlayer status=cleaned name=SQ_Script_ValidatePlayer subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_ValidatePlayer(HSQUIRRELVM2* v)
{
    SQObject2 arg0 = v->m_pStackBase[1];
    CPlayerScriptEnt* pEnt = ScriptNative::Cast<CPlayerScriptEnt>(v, &arg0, g_ScriptEntityClass2);
    if (!pEnt || !pEnt->IsPlayer())
    {
        DevWarning_8ddb70("First argument is not a player");
    }
    return SQ_FinishReturn(v, 0);
}

// ============================================================================
// Team, Playlist, History & Particle Effect Script Bindings
// ============================================================================

// @decomp va=0x140bc6240 symbol=SQ_Script_SetGlobalFlagCEE8 status=cleaned name=SQ_Script_SetGlobalFlagCEE8 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_SetGlobalFlagCEE8(HSQUIRRELVM2* v)
{
    g_bScriptGlobalFlagCEE8 = (v->m_pStackBase[1].i != 0);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc6340 symbol=SQ_Script_GetHistoryNameB status=cleaned name=SQ_Script_GetHistoryNameB subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetHistoryNameB(HSQUIRRELVM2* v)
{
    s32 nAgo = SQ_ArgToInt(v->m_pStackBase[1]);
    if (nAgo < 0)
    {
        DevWarning_8ddb70("Invalid howManyAgo: %i\n", nAgo);
    }
    u32 nIdx = (u32)(g_nHistoryHeadIdx - nAgo + 100) % 100u;
    ScriptNative::PushString(v, g_HistoryEntries[nIdx].m_szNameB, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc63f0 symbol=SQ_Script_GetHistoryNameA status=cleaned name=SQ_Script_GetHistoryNameA subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetHistoryNameA(HSQUIRRELVM2* v)
{
    s32 nAgo = SQ_ArgToInt(v->m_pStackBase[1]);
    if (nAgo < 0)
    {
        DevWarning_8ddb70("Invalid howManyAgo: %i\n", nAgo);
    }
    u32 nIdx = (u32)(g_nHistoryHeadIdx - nAgo + 100) % 100u;
    ScriptNative::PushString(v, g_HistoryEntries[nIdx].m_szNameA, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc64a0 symbol=SQ_Script_TwoStringsAction status=cleaned name=SQ_Script_TwoStringsAction subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_TwoStringsAction(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    Script_TwoStringsHelper((const char*)(pBase[1].ptr + 0x40), (const char*)(pBase[2].ptr + 0x40));
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc6740 symbol=SQ_Script_VoidAction5370 status=cleaned name=SQ_Script_VoidAction5370 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_VoidAction5370(HSQUIRRELVM2* v)
{
    Script_VoidAction5370();
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc67d0 symbol=SQ_Script_TwoIntsAction5270 status=cleaned name=SQ_Script_TwoIntsAction5270 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_TwoIntsAction5270(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[2]);
    s32 a = SQ_ArgToInt(pBase[1]);
    Script_TwoInts5270(a, b);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc6840 symbol=SQ_Script_TwoIntsAction5200 status=cleaned name=SQ_Script_TwoIntsAction5200 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_TwoIntsAction5200(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[2]);
    s32 a = SQ_ArgToInt(pBase[1]);
    Script_TwoInts5200(a, b);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc68b0 symbol=SQ_Script_RecordMapHistory status=cleaned name=SQ_Script_RecordMapHistory subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_RecordMapHistory(HSQUIRRELVM2* v)
{
    u8* pStrObj = v->m_pStackBase[1].ptr;
    g_pHistorySink->OnMapName((const char*)(pStrObj + 0x40));
    char* pDst = g_HistoryEntries[(s32)g_nHistoryHeadIdx].m_szNameB;
    Script_Strncpy(pDst, (const char*)(pStrObj + 0x40), 0x41);
    pDst[0x40] = '\0';
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc69f0 symbol=SQ_Script_GetTeamName status=cleaned name=SQ_Script_GetTeamName subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetTeamName(HSQUIRRELVM2* v)
{
    s32 nTeamIdx = SQ_ArgToInt(v->m_pStackBase[1]);
    const char* pszName;
    if (nTeamIdx < 0 || nTeamIdx >= g_nTeamCount2)
    {
        DevWarning_8ddb70("Invalid team index: %d", nTeamIdx);
        pszName = nullptr;
    }
    else
    {
        pszName = g_ppTeams2[nTeamIdx]->GetTeamName();
    }
    ScriptNative::PushString(v, pszName, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7030 symbol=SQ_Script_SetBitFlag810 status=cleaned name=SQ_Script_SetBitFlag810 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_SetBitFlag810(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 bVal = pBase[2].i;
    s32 nIdx = SQ_ArgToInt(pBase[1]);
    Script_SetFlagIntBool810(nIdx, bVal != 0);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc7090 symbol=SQ_Script_SetBitFlag760 status=cleaned name=SQ_Script_SetBitFlag760 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_SetBitFlag760(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 bVal = pBase[2].i;
    s32 nIdx = SQ_ArgToInt(pBase[1]);
    Script_SetFlagIntBool760(nIdx, bVal != 0);
    return SQ_FinishReturn(v, 0);
}

// @decomp va=0x140bc70f0 symbol=SQ_Script_CheckTwoIntsA40 status=cleaned name=SQ_Script_CheckTwoIntsA40 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_CheckTwoIntsA40(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[2]);
    s32 a = SQ_ArgToInt(pBase[1]);
    u8 bRes = Script_CheckTwoIntsA40(a, b);
    ScriptNative::PushBool(v, bRes);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7170 symbol=SQ_Script_CheckTwoInts920 status=cleaned name=SQ_Script_CheckTwoInts920 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_CheckTwoInts920(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[2]);
    s32 a = SQ_ArgToInt(pBase[1]);
    u8 bRes = Script_CheckTwoInts920(a, b);
    ScriptNative::PushBool(v, bRes);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc72b0 symbol=SQ_Script_GetGlobalFlag8021 status=cleaned name=SQ_Script_GetGlobalFlag8021 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetGlobalFlag8021(HSQUIRRELVM2* v)
{
    ScriptNative::PushBool(v, g_pGlobalState8021->m_bFlag8021);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc73a0 symbol=SQ_Script_GetString660 status=cleaned name=SQ_Script_GetString660 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetString660(HSQUIRRELVM2* v)
{
    const char* pszStr = Script_GetString660();
    ScriptNative::PushString(v, pszStr, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc74a0 symbol=SQ_Script_QueryEngineFlag4D0 status=cleaned name=SQ_Script_QueryEngineFlag4D0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_QueryEngineFlag4D0(HSQUIRRELVM2* v)
{
    u8 bVal = g_pEnginePlaylist->QueryFlag4D0();
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7500 symbol=SQ_Script_QueryEngineFlag4C8 status=cleaned name=SQ_Script_QueryEngineFlag4C8 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_QueryEngineFlag4C8(HSQUIRRELVM2* v)
{
    u8 bVal = g_pEnginePlaylist->QueryFlag4C8();
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7560 symbol=SQ_Script_QueryEngineFlag358 status=cleaned name=SQ_Script_QueryEngineFlag358 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_QueryEngineFlag358(HSQUIRRELVM2* v)
{
    u8 bVal = g_pEnginePlaylist->QueryFlag358();
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7d50 symbol=SQ_Script_GetPlaylistVarA status=cleaned name=SQ_Script_GetPlaylistVarA subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetPlaylistVarA(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    const char* pszDefault = (const char*)(pBase[3].ptr + 0x40);
    const char* pszVal = g_pEnginePlaylist->GetPlaylistVarA((const char*)(pBase[1].ptr + 0x40), (const char*)(pBase[2].ptr + 0x40));
    ScriptNative::PushString(v, pszVal ? pszVal : pszDefault, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7ed0 symbol=SQ_Script_GetPlaylistVarB status=cleaned name=SQ_Script_GetPlaylistVarB subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetPlaylistVarB(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    const char* pszDefault = (const char*)(pBase[3].ptr + 0x40);
    const char* pszVal = g_pEnginePlaylist->GetPlaylistVarB((const char*)(pBase[1].ptr + 0x40), (const char*)(pBase[2].ptr + 0x40));
    ScriptNative::PushString(v, pszVal ? pszVal : pszDefault, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc7f60 symbol=SQ_Script_GetPlaylistNameByIndex status=cleaned name=SQ_Script_GetPlaylistNameByIndex subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetPlaylistNameByIndex(HSQUIRRELVM2* v)
{
    s32 nIdx = SQ_ArgToInt(v->m_pStackBase[1]);
    const char* pszName = g_pEnginePlaylist->GetPlaylistNameByIndex(nIdx);
    ScriptNative::PushString(v, pszName, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc8080 symbol=SQ_Script_GetPlaylistVarC status=cleaned name=SQ_Script_GetPlaylistVarC subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetPlaylistVarC(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    const char* pszDefault = (const char*)(pBase[3].ptr + 0x40);
    const char* pszVal = g_pEnginePlaylist->GetPlaylistVarC((const char*)(pBase[1].ptr + 0x40), (const char*)(pBase[2].ptr + 0x40));
    ScriptNative::PushString(v, pszVal ? pszVal : pszDefault, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc8160 symbol=SQ_Script_QueryEngineFlag380 status=cleaned name=SQ_Script_QueryEngineFlag380 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_QueryEngineFlag380(HSQUIRRELVM2* v)
{
    u8 bVal = g_pEnginePlaylist->QueryFlag380();
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc81c0 symbol=SQ_Script_QueryEngineFlag378 status=cleaned name=SQ_Script_QueryEngineFlag378 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_QueryEngineFlag378(HSQUIRRELVM2* v)
{
    u8 bVal = g_pEnginePlaylist->QueryFlag378();
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc8370 symbol=SQ_Script_GetStrByStrTwoInts status=cleaned name=SQ_Script_GetStrByStrTwoInts subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetStrByStrTwoInts(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[3]);
    s32 a = SQ_ArgToInt(pBase[2]);
    const char* pszRes = Script_GetStrByStrTwoInts((const char*)(pBase[1].ptr + 0x40), a, b);
    ScriptNative::PushString(v, pszRes, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc8400 symbol=SQ_Script_GetStrByTwoInts status=cleaned name=SQ_Script_GetStrByTwoInts subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetStrByTwoInts(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 b = SQ_ArgToInt(pBase[2]);
    s32 a = SQ_ArgToInt(pBase[1]);
    const char* pszRes = Script_GetStrByTwoInts(a, b);
    ScriptNative::PushString(v, pszRes, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc86a0 symbol=SQ_Script_GetStrByStrIntStr status=cleaned name=SQ_Script_GetStrByStrIntStr subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetStrByStrIntStr(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    const char* pszC = (const char*)(pBase[3].ptr + 0x40);
    s32 nB = SQ_ArgToInt(pBase[2]);
    const char* pszRes = Script_GetStrByStrIntStr((const char*)(pBase[1].ptr + 0x40), nB, pszC);
    ScriptNative::PushString(v, pszRes, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc8720 symbol=SQ_Script_GetPlaylistGamemode status=cleaned name=SQ_Script_GetPlaylistGamemode subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetPlaylistGamemode(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 nIdx = SQ_ArgToInt(pBase[2]);
    u8* pNameObj = pBase[1].ptr;
    const char* pszMode = g_pEnginePlaylist->GetPlaylistGamemode((const char*)(pNameObj + 0x40), (u8)nIdx);
    if (!pszMode)
    {
        DevWarning_8ddb70("Can't find playlist '%s' gamemodes[%d]", (const char*)(pNameObj + 0x40), nIdx);
        pszMode = g_szDefaultEmptyStr;
    }
    ScriptNative::PushString(v, pszMode, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc87e0 symbol=SQ_Script_GetCurrentPlaylistGamemode status=cleaned name=SQ_Script_GetCurrentPlaylistGamemode subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_GetCurrentPlaylistGamemode(HSQUIRRELVM2* v)
{
    s32 nIdx = SQ_ArgToInt(v->m_pStackBase[1]);
    const char* pszMode = g_pEnginePlaylist->GetCurrentPlaylistGamemode((u8)nIdx);
    if (!pszMode)
    {
        const char* pszCur = g_pEnginePlaylist->GetCurrentPlaylistName();
        DevWarning_8ddb70("Can't find playlist '%s' gamemodes[%d]", pszCur, nIdx);
        pszMode = g_szDefaultEmptyStr;
    }
    ScriptNative::PushString(v, pszMode, -1);
    return SQ_FinishReturn(v, 1);
}

// @decomp va=0x140bc9450 symbol=SQ_Script_SpawnParticleEffect status=cleaned name=SQ_Script_SpawnParticleEffect subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Script_SpawnParticleEffect(HSQUIRRELVM2* v)
{
    SQObject2* pBase = v->m_pStackBase;
    s32 nIdx = SQ_ArgToInt(pBase[1]);
    void* pEnt = Script_SpawnParticleEffect(nIdx, (const Vector*)&pBase[2].vec.x, (const Vector*)&pBase[3].vec.x);
    SQ_PushEntity(v, pEnt);
    return SQ_FinishReturn(v, 1);
}

// --- Extended Squirrel Entity, Playlist & AST Script Bindings ---

struct INetPlayerNotify2
{
    virtual void _p000() = 0; virtual void _p001() = 0; virtual void _p002() = 0; virtual void _p003() = 0;
    virtual void _p004() = 0; virtual void _p005() = 0; virtual void _p006() = 0; virtual void _p007() = 0;
    virtual void _p008() = 0; virtual void _p009() = 0; virtual void _p010() = 0; virtual void _p011() = 0;
    virtual void _p012() = 0; virtual void _p013() = 0; virtual void _p014() = 0; virtual void _p015() = 0;
    virtual void _p016() = 0; virtual void _p017() = 0; virtual void _p018() = 0; virtual void _p019() = 0;
    virtual void _p020() = 0; virtual void _p021() = 0; virtual void _p022() = 0; virtual void _p023() = 0;
    virtual void _p024() = 0; virtual void _p025() = 0; virtual void _p026() = 0; virtual void _p027() = 0;
    virtual void _p028() = 0; virtual void _p029() = 0; virtual void _p030() = 0; virtual void _p031() = 0;
    virtual void _p032() = 0; virtual void _p033() = 0; virtual void _p034() = 0; virtual void _p035() = 0;
    virtual void _p036() = 0; virtual void _p037() = 0; virtual void _p038() = 0; virtual void _p039() = 0;
    virtual void _p040() = 0; virtual void _p041() = 0; virtual void _p042() = 0; virtual void _p043() = 0;
    virtual void _p044() = 0; virtual void _p045() = 0; virtual void _p046() = 0; virtual void _p047() = 0;
    virtual void _p048() = 0; virtual void _p049() = 0; virtual void _p050() = 0; virtual void _p051() = 0;
    virtual void _p052() = 0; virtual void _p053() = 0; virtual void _p054() = 0; virtual void _p055() = 0;
    virtual void _p056() = 0; virtual void _p057() = 0; virtual void _p058() = 0; virtual void _p059() = 0;
    virtual void _p060() = 0; virtual void _p061() = 0; virtual void _p062() = 0; virtual void _p063() = 0;
    virtual void _p064() = 0; virtual void _p065() = 0; virtual void _p066() = 0; virtual void _p067() = 0;
    virtual void _p068() = 0; virtual void _p069() = 0; virtual void _p070() = 0; virtual void _p071() = 0;
    virtual void _p072() = 0; virtual void _p073() = 0; virtual void _p074() = 0; virtual void _p075() = 0;
    virtual void _p076() = 0; virtual void _p077() = 0; virtual void _p078() = 0; virtual void _p079() = 0;
    virtual void _p080() = 0; virtual void _p081() = 0; virtual void _p082() = 0; virtual void _p083() = 0;
    virtual void _p084() = 0; virtual void _p085() = 0; virtual void _p086() = 0; virtual void _p087() = 0;
    virtual void _p088() = 0; virtual void _p089() = 0; virtual void _p090() = 0; virtual void _p091() = 0;
    virtual void _p092() = 0; virtual void _p093() = 0; virtual void _p094() = 0; virtual void _p095() = 0;
    virtual void _p096() = 0; virtual void _p097() = 0; virtual void _p098() = 0; virtual void _p099() = 0;
    virtual void _p100() = 0; virtual void _p101() = 0; virtual void _p102() = 0; virtual void _p103() = 0;
    virtual void _p104() = 0; virtual void _p105() = 0; virtual void _p106() = 0; virtual void _p107() = 0;
    virtual void _p108() = 0; virtual void _p109() = 0; virtual void _p110() = 0; virtual void _p111() = 0;
    virtual void _p112() = 0; virtual void _p113() = 0; virtual void _p114() = 0; virtual void _p115() = 0;
    virtual void _p116() = 0; virtual void _p117() = 0; virtual void _p118() = 0; virtual void _p119() = 0;
    virtual void _p120() = 0; virtual void _p121() = 0; virtual void _p122() = 0; virtual void _p123() = 0;
    virtual void _p124() = 0; virtual void _p125() = 0; virtual void _p126() = 0; virtual void _p127() = 0;
    virtual void _p128() = 0; virtual void _p129() = 0; virtual void _p130() = 0; virtual void _p131() = 0;
    virtual void _p132() = 0; virtual void _p133() = 0; virtual void _p134() = 0; virtual void _p135() = 0;
    virtual void _p136() = 0; virtual void _p137() = 0; virtual void _p138() = 0; virtual void _p139() = 0;
    virtual void _p140() = 0; virtual void _p141() = 0; virtual void _p142() = 0; virtual void _p143() = 0;
    virtual void _p144() = 0; virtual void _p145() = 0;
    virtual void NotifyPlayerSlot(u16 nSlot) = 0; // +0x490 (slot 146)
};

struct IPlaylistFloat2
{
    virtual void _p00() = 0; virtual void _p01() = 0; virtual void _p02() = 0; virtual void _p03() = 0;
    virtual void _p04() = 0; virtual void _p05() = 0; virtual void _p06() = 0; virtual void _p07() = 0;
    virtual void _p08() = 0; virtual void _p09() = 0; virtual void _p10() = 0; virtual void _p11() = 0;
    virtual void _p12() = 0; virtual void _p13() = 0; virtual void _p14() = 0; virtual void _p15() = 0;
    virtual void _p16() = 0; virtual void _p17() = 0; virtual void _p18() = 0; virtual void _p19() = 0;
    virtual void _p20() = 0; virtual void _p21() = 0; virtual void _p22() = 0; virtual void _p23() = 0;
    virtual void _p24() = 0; virtual void _p25() = 0; virtual void _p26() = 0; virtual void _p27() = 0;
    virtual void _p28() = 0; virtual void _p29() = 0; virtual void _p30() = 0; virtual void _p31() = 0;
    virtual void _p32() = 0; virtual void _p33() = 0; virtual void _p34() = 0; virtual void _p35() = 0;
    virtual void _p36() = 0; virtual void _p37() = 0; virtual void _p38() = 0; virtual void _p39() = 0;
    virtual void _p40() = 0; virtual void _p41() = 0; virtual void _p42() = 0; virtual void _p43() = 0;
    virtual void _p44() = 0; virtual void _p45() = 0; virtual void _p46() = 0; virtual void _p47() = 0;
    virtual void _p48() = 0; virtual void _p49() = 0; virtual void _p50() = 0; virtual void _p51() = 0;
    virtual void _p52() = 0; virtual void _p53() = 0; virtual void _p54() = 0; virtual void _p55() = 0;
    virtual void _p56() = 0; virtual void _p57() = 0; virtual void _p58() = 0; virtual void _p59() = 0;
    virtual void _p60() = 0; virtual void _p61() = 0; virtual void _p62() = 0; virtual void _p63() = 0;
    virtual void _p64() = 0; virtual void _p65() = 0; virtual void _p66() = 0; virtual void _p67() = 0;
    virtual void _p68() = 0; virtual void _p69() = 0; virtual void _p70() = 0; virtual void _p71() = 0;
    virtual void _p72() = 0; virtual void _p73() = 0; virtual void _p74() = 0; virtual void _p75() = 0;
    virtual void _p76() = 0; virtual void _p77() = 0; virtual void _p78() = 0;
    virtual const char* GetVarNamed(const char* pszPl, const char* pszKey) = 0; // +0x278 (slot 79)
    virtual void _p80() = 0; virtual void _p81() = 0; virtual void _p82() = 0; virtual void _p83() = 0;
    virtual void _p84() = 0; virtual void _p85() = 0; virtual void _p86() = 0; virtual void _p87() = 0;
    virtual void _p88() = 0; virtual void _p89() = 0; virtual void _p90() = 0;
    virtual const char* GetCurName() = 0;                                       // +0x2d8 (slot 91)
    virtual const char* GetCurVar(const char* pszKey) = 0;                      // +0x2e0 (slot 92)
};

struct ConVarInt2
{
    u8 _pad[0x6c];
    s32 m_nIntVal;
};

struct SQObjectVec2
{
    u32 m_nAllocTag;      // +0x00
    u32 m_nPad04;
    SQObject2* m_pData;   // +0x08
    u32 m_nSize;          // +0x10
    u32 m_nCapacity;      // +0x14
};

struct SQAstString2
{
    union
    {
        char buf[16];
        char* ptr;
    };
    u64 m_nLen;           // +0x10
    u64 m_nCap;           // +0x18
};

struct SQAstNode2
{
    u32 m_nKind;          // +0x00
    u32 m_nPad04;
    SQAstString2 m_str;   // +0x08
    u32 m_nField28;       // +0x28
    u32 m_nPad2c;
    SQObject2 m_obj30;    // +0x30
    u32 m_nField40;       // +0x40
    u32 m_nPad44;
    SQObject2 m_obj48;    // +0x48
};

extern "C"
{
extern u8 g_SQEntTypeTag2[];
extern INetPlayerNotify2* g_pNetNotifyMgr2;
extern IPlaylistFloat2* g_pPlaylistFloat2;
extern ConVarInt2* g_pConVarPlaylistFloatWarn2;
extern const char g_szNonNullWarn2[];
extern const char g_szExpectedClass2A[];
extern const char g_szBadClassWarn2A[];
extern const char g_szBadClassWarn2B[];
extern const char g_szBadClassWarn2C[];
extern const char g_szNotPlayerWarn2[];
extern const char g_szBadMaskEntWarn2[];
extern const char g_szPrintFmt2[];
extern const char g_szPlaylistFloatWarn2[];
extern const char g_szFloatTypeName2[];
extern const char g_szTargetClassName2[];
extern const char g_szBadTargetIdxWarn2[];
extern const char g_szBadTargetEntWarn2[];

void* SQ_GetUserData2(void* v, SQObject2* pObj, void* pTag);
void Ent_AttachByIdx2(void* pEntA, s32 nIdx, void* pEntB);
void Ent_SetVecByIdx2A(void* pEnt, s32 nIdx, const Vector* pVec);
void Ent_SetVecByIdx2B(void* pEnt, s32 nIdx, const Vector* pVec);
void Ent_SetTwoInts2(void* pEnt, s32 nA, s32 nB);
void* Ent_SpawnThreeIntsTwoVecs2(void* pEnt, s32 nA, s32 nB, s32 nC, const Vector* pV1, const Vector* pV2);
void Ent_LinkTwoEntsInts2(void* pEntA, s32 nA, void* pEntB, s32 nB, s32 nC);
void Script_OptObjFloatVec2(SQObject2* pObj, f32 flVal, const Vector* pVec);
void Script_OptObjFloat2A(SQObject2* pObj, f32 flVal);
void Script_OptObjFloat2B(SQObject2* pObj, f32 flVal);
void Ent_ActionWithEnt2A(void* pThis, void* pArg);
void Ent_ActionWithEnt2B(void* pThis, void* pArg);
void Ent_ClearSlot2(void* pThis, s32 nVal);
s32 V_strcmp2(const char* a, const char* b);
void Ent_TriggerClass2A(void* pEnt, s32 nArg);
void Ent_TriggerClass2B(void* pSub);
void Ent_TriggerClass2C(void* pEnt);
void Ent_SetMask2(void* pEnt, u64 nMask);
const char* Ent_GetDebugName2(void* pEnt);
s32 SQ_FormatString2(HSQUIRRELVM2* v, s32 nIdx, s32 nFlag, s32* pLenOut, const char** ppStrOut);
f32 StrToFloat2(const char* pszStr, char** ppEnd);
SQObject2* SQ_ReallocObjects2(SQObject2* pOld, u32 nOldBytes, u32 nNewBytes, u32 nTag);
void SQAstString_Assign2(SQAstString2* pDst, const char* pszSrc, u64 nLen);
void Ent_ApplyTargetPos2(void* pEnt, const Vector* pPos);
}

static __forceinline f32 SQ_ArgToFloat2(const SQObject2& obj)
{
    return (obj.m_nType == 0x5000004u) ? obj.f : (f32)obj.i;
}

// @decomp va=0x140bc9b90 symbol=SQ_This_SetFloat24AC status=cleaned name=sub_140bc9b90 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_This_SetFloat24AC(HSQUIRRELVM2* v)
{
    u8* pThis;
    if (!ScriptNative::GetReceiver(v, (void**)&pThis))
        return -1;
    f32 flVal = SQ_ArgToFloat2(v->m_pStackBase[1]);
    *(f32*)(pThis + 0x24ac) = flVal;
    return SQ_FinishReturn(v, 0);
}

// --- Wave 5 Batch H3: SQArray::Format, SQTable::Mark & Entity Binding ---

struct ISQMarkableScr4
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Mark(void** ppChain) = 0; // +0x10
};

struct SQTableNode40Scr4
{
    SQObject2 m_val;   // +0x00
    SQObject2 m_key;   // +0x10
    u64 m_pNext;       // +0x20
}; // sizeof = 0x28

extern "C"
{
extern const char g_szArrOpenScr4[];
extern const char g_szArrEllipsisScr4[];
extern const char g_szArrSepScr4[];
extern const char g_szArrMoreFmtScr4[];
extern const char g_szArrCloseScr4[];

s64 V_snprintfScr4(char* pDst, s64 nMax, const char* pszFmt, ...);
s32 SQ_FormatObjScr4(void* pSS, SQObject2* pObj, char* pDst, s32 nRem, s32 nMaxDepth, s32 nCurDepth);
void SQ_MarkObjectScr4(SQObject2* pObj, void** ppChain);
u8 Ent_LookupSubByteScr4(const char* pszStr);
}

// --- DataTable Row Search & Entity Link List Script Bindings ---

struct DataTableCol16Scr3
{
    u64 m_nPad00;
    s32 m_nType;     // +0x08
    s32 m_nOffset;   // +0x0c
};

struct DataTableHdrScr3
{
    u32 m_nNumCols;             // +0x00
    s32 m_nNumRows;             // +0x04
    DataTableCol16Scr3* m_pCols; // +0x08
    u8* m_pData;                // +0x10
    u64 m_nPad18;               // +0x18
    s32 m_nRowStride;           // +0x20
};

struct EntHandleSlotScr3
{
    u8* m_pEnt;
    u32 m_nSerial;
    u32 m_nPad0c;
    u64 m_nPad10[4];
}; // sizeof = 0x30

struct SQObjPairScr3
{
    void* m_pVal;
    u32 m_nPad08;
    u32 m_nType;
};

extern "C"
{
extern const char g_szDTColRangeErrScr3[];
extern const char g_szDTColTypeErrScr3[];
extern const char* g_arrDTColTypeNamesScr3[];
extern const char* g_pszDTExpectedBoolScr3;
extern const char* g_pszDTExpectedIntScr3;
extern const char* g_pszDTExpectedFloatScr3;
extern u8 g_bEntListLockedScr3;
extern const char g_szEntListLockedErrScr3[];
extern void* g_pScriptVMScr3;
extern u8* g_pEntPageMgrScr3;
extern EntHandleSlotScr3 g_arrEntListScr3[];

DataTableHdrScr3* SQ_GetDataTableHdrScr3(HSQUIRRELVM2* v);
void SQ_ErrorScr3(const char* pszFmt, ...);
void SQ_PushIntScr3(HSQUIRRELVM2* v, s32 nVal);
void SQ_CreateArrayScr3(void* pVM, SQObjPairScr3* pOut, u8 bFlag);
void* Ent_GetScriptObjScr3(u8* pEnt);
void SQ_ArrayAppendScr3(void* pVM, void* pArr, SQObjPairScr3* pElem);
}

static __forceinline s32 SQ_ArgToIntScr3(const SQObject2& obj)
{
    return (obj.m_nType == 0x5000002u) ? obj.i : (s32)obj.f;
}

static __forceinline u8* EntHandle_ResolveScr3(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntHandleSlotScr3* pSlot = &g_arrEntListScr3[h & 0xffffu];
        if (pSlot->m_nSerial == (h >> 16))
            return pSlot->m_pEnt;
    }
    return 0;
}

static __forceinline s32 SQ_DataTable_FindRowByInt_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (((nType + 1) & ~2) == 0)
            {
                s32 nVal = SQ_ArgToIntScr3(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (*(s32*)pCell == nVal)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedIntScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}

static __forceinline s32 SQ_DataTable_FindRowByIntLE_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (((nType + 1) & ~2) == 0)
            {
                s32 nVal = SQ_ArgToIntScr3(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (*(s32*)pCell <= nVal)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedIntScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}

static __forceinline s32 SQ_DataTable_FindRowByIntGE_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (((nType + 1) & ~2) == 0)
            {
                s32 nVal = SQ_ArgToIntScr3(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (*(s32*)pCell >= nVal)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedIntScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}

static __forceinline s32 SQ_DataTable_FindRowByFloat_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (nType == 2 || nType == -1)
            {
                f32 flVal = SQ_ArgToFloat2(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (*(f32*)pCell == flVal)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedFloatScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}

static __forceinline s32 SQ_DataTable_FindRowByFloatLE_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (nType == 2 || nType == -1)
            {
                f32 flVal = SQ_ArgToFloat2(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (flVal >= *(f32*)pCell)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedFloatScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}

static __forceinline s32 SQ_DataTable_FindRowByFloatGE_Inner(HSQUIRRELVM2* v)
{
    DataTableHdrScr3* pTable = SQ_GetDataTableHdrScr3(v);
    if (pTable)
    {
        SQObject2* pArgs = v->m_pStackBase;
        s32 nCol = SQ_ArgToIntScr3(pArgs[2]);
        if ((u32)nCol < pTable->m_nNumCols)
        {
            DataTableCol16Scr3* pCols = pTable->m_pCols;
            s32 nType = pCols[(u32)nCol].m_nType;
            if (nType == 2 || nType == -1)
            {
                f32 flVal = SQ_ArgToFloat2(pArgs[3]);
                u8* pCell = pTable->m_pData + pCols[nCol].m_nOffset;
                s32 nRows = pTable->m_nNumRows;
                s32 nFound = 0;
                for (; nFound < nRows; ++nFound)
                {
                    if (*(f32*)pCell >= flVal)
                        goto found;
                    pCell += pTable->m_nRowStride;
                }
                nFound = -1;
            found:
                SQ_PushIntScr3(v, nFound);
                return 1;
            }
            SQ_ErrorScr3(g_szDTColTypeErrScr3, nCol, g_arrDTColTypeNamesScr3[nType], g_pszDTExpectedFloatScr3);
            return -1;
        }
        SQ_ErrorScr3(g_szDTColRangeErrScr3, nCol, pTable->m_nNumCols);
    }
    return -1;
}



// ============================================================================
// Batch J: Squirrel VM, Table Formatting, Debugger XML & Script Helpers
// ============================================================================

#include <string.h>
#pragma intrinsic(memcpy)

struct SQTableNodeScr5
{
    SQObject2 val;    // +0x00 (16B)
    SQObject2 key;    // +0x10 (16B)
    void* next;       // +0x20 (8B)
}; // size 0x28

struct SQTableScr5
{
    u8 _pad00[0x38];
    void* m_pSharedState;     // +0x38
    u8 _pad40[0x08];
    SQTableNodeScr5* m_pNodes;// +0x48
    s32 m_nNumNodes;          // +0x50
    s32 m_nUsedNodes;         // +0x54
};

extern const char g_szTblOpenScr5[];
extern const char g_szTblEllipsisScr5[];
extern const char g_szTblCommaScr5[];
extern const char g_szTblKeyStrFmtScr5[];
extern const char g_szTblKeyOpenScr5[];
extern const char g_szTblKeyCloseScr5[];
extern const char g_szTblMoreFmtScr5[];
extern const char g_szTblCloseScr5[];
extern "C" s64 V_snprintfScr5(char* pDst, s64 nMax, const char* pszFmt, ...);
extern "C" s32 SQ_FormatObjScr5(void* pShared, SQObject2* pObj, char* pBuf, s32 nMax, s32 nMaxDepth, s32 nDepth);

struct StdStringScr5
{
    union
    {
        char buf[16];
        char* ptr;
    } u;
    u64 size;
    u64 cap;
}; // size 0x20

struct SQDbgBreakpointScr5
{
    s32 m_nLine;         // +0x00
    u32 _pad04;
    StdStringScr5 m_src; // +0x08
    StdStringScr5 m_expr;// +0x28
};

struct SQDbgServerScr5
{
    u8 _pad00[0xa0c];
    s32 m_nXmlState;       // +0xa0c
    u8 _padA10[0x28];
    void* m_pBpHead;       // +0xa38
    u8 _padA40[0x18];
    void* m_pWatchHead;    // +0xa58
    u8 _padA60[0x4b4];
    char m_sendBuf[0x400]; // +0xf14
    u32 m_nSendLen;        // +0x1314
};

extern char g_szDbgLineBufScr5[];
extern const char g_szDbgXmlHdrScr5[39];
extern const char g_szDbgCrlfScr5[3];
extern const char g_szDbgErrTagScr5[];
extern const char g_szDbgErrDescScr5[];
extern const char g_szDbgDescAttrScr5[];
extern const char g_szDbgAddBpTagScr5[];
extern const char g_szDbgFmtIntScr5[];
extern const char g_szDbgLineAttrScr5[];
extern const char g_szDbgSrcAttrScr5[];
extern const char g_szDbgExprAttrScr5[];

extern "C" void* SQDbg_FindWatchScr5(void* pSet, void** ppOutIter, void* pKey);
extern "C" void SQDbg_EraseWatchScr5(void* pSet, void** ppOutIter, void* pNode);
extern "C" void* SQDbg_FindBpScr5(void* pSet, void** ppOutIter, void* pKey);
extern "C" void SQDbg_EraseBpScr5(void* pSet, void** ppOutIter, void* pNode);
extern "C" void SQDbg_InsertBpScr5(void* pSet, void* pOutPair, void* pDummy, void* pKey, u8 bFlag);
extern "C" bool SQDbg_SendRawScr5(SQDbgServerScr5* pThis, const char* pData, u32 nLen);
extern "C" void SQDbg_BeginElemScr5(SQDbgServerScr5* pThis, const char* pszTag);
extern "C" void SQDbg_AttrScr5(SQDbgServerScr5* pThis, const char* pszKey, const char* pszVal);
extern "C" void SQDbg_EndElemScr5(SQDbgServerScr5* pThis, const char* pszTag);
extern "C" void SQDbg_SprintfScr5(char* pDst, const char* pszFmt, s32 nVal);
extern "C" void SQDbg_PostAddBpScr5(SQDbgServerScr5* pThis);

static __forceinline void SQDbg_WriteBufScr5(SQDbgServerScr5* pThis, const char* pData, u32 nLen)
{
    u32 nCur = pThis->m_nSendLen;
    if (nCur + nLen > 0x400u)
    {
        if (nCur != 0)
        {
            if (!SQDbg_SendRawScr5(pThis, pThis->m_sendBuf, nCur))
            {
                return;
            }
            pThis->m_nSendLen = 0;
            nCur = 0;
        }
        if (nCur + nLen > 0x400u)
        {
            SQDbg_SendRawScr5(pThis, pData, nLen);
            return;
        }
    }
    memcpy(pThis->m_sendBuf + nCur, pData, nLen);
    pThis->m_nSendLen += nLen;
}

static __forceinline void SQDbg_FlushBufScr5(SQDbgServerScr5* pThis)
{
    if (pThis->m_nSendLen != 0)
    {
        if (SQDbg_SendRawScr5(pThis, pThis->m_sendBuf, pThis->m_nSendLen))
        {
            pThis->m_nSendLen = 0;
        }
    }
}

struct SQSlot7Scr5
{
    SQObject2 s[7];
}; // size 0x70

struct SQVector7Scr5
{
    u32 m_nTag;
    u32 _pad04;
    SQSlot7Scr5* m_pData;
    u32 m_nSize;
    u32 m_nCap;
};

extern "C" SQSlot7Scr5* SQ_ReallocScr5(void* pOld, u32 nOldBytes, u32 nNewBytes, u32 nTag);

static __forceinline void SQ_CopyObjAddRefScr5(SQObject2* pDst, const SQObject2* pSrc)
{
    *pDst = *pSrc;
    if (pDst->m_nType & 0x8000000u)
    {
        (*(s32*)((u8*)pDst->ptr + 8))++;
    }
}

struct ISQRefObjScr5
{
    virtual void _v0() = 0;
    virtual void _v1() = 0;
    virtual void Release() = 0; // +0x10
};

struct StringTblEntryScr5
{
    u64 a;
    u64 b;
    const char* pszStr;
}; // size 0x18

extern u8 g_DmgTagScr5[];
extern u8 g_TraceTagScr5[];
extern u8 g_EntTagScr5[];
extern const char g_szErrNullDmgScr5[];
extern const char g_szErrNullObjScr5[];
extern const char g_szErrBadTypeScr5[];
extern const char g_szErrBadEntScr5[];
extern StringTblEntryScr5* g_pSurfNamesScr5;
extern "C" void* SQ_CheckUserDataScr5(void* pVM, void* pObj, void* pTag);
extern "C" void SQ_ReportErrScr5(const char* pszMsg);
extern "C" u16 SQ_GetInvalidSurfIdScr5();
extern "C" void SQ_PushStringScr5(u8* pVM, const char* pszStr, s32 nLen);
extern "C" void SQ_RaiseVmErrScr5(void* pCtx, u8* pVM);
extern "C" void SQ_HandleArrayArgScr5(u8* pVM, u8* pObj, u8* pBuf);

extern "C" void SQ_PushIntScr5(u8* pVM, s32 nVal);

struct ScriptVarScr5
{
    u64 val;
    u32 pad;
    u16 flags;
    s16 type;
};

struct ScriptVMHostScr5
{
    u8 _pad00[8];
    u8* m_pVM;
};

extern void* g_pScriptCb5Scr5;
extern ScriptVMHostScr5* g_pScriptHostScr5;
extern const char g_szKeyEnt1Scr5[];
extern const char g_szKeyEnt2Scr5[];
extern const char g_szKeyEnt3Scr5[];
extern const char g_szKeyEnt4Scr5[];
extern const char g_szKeyBool5Scr5[];
extern "C" void Script_CreateTableScr5(ScriptVMHostScr5* pHost, ScriptVarScr5* pOut, u32 nHint);
extern "C" void* Script_GetEntHandleScr5(void* pEnt);
extern "C" void Script_SetTableKeyScr5(ScriptVMHostScr5* pHost, void* pTbl, const char* pszKey, ScriptVarScr5* pVal);
extern "C" void Script_CallFuncScr5(ScriptVMHostScr5* pHost, void* pFn, ScriptVarScr5* pArgs, s32 nArgs, void* pRet, void* pCtx);
extern "C" void Script_ReleaseTableScr5(void* pPool, void* pTbl);
extern "C" void Script_FreeVarScr5(void* pPtr, u32 nSize);


// ============================================================================
// ScriptDamageInfo Helpers & Entity Script VM Bindings (Batch K)
// ============================================================================

struct SDmgHolderScr6
{
    u8* pMut;
    const u8* pRo;
};

struct SSQStrRetScr6
{
    const char* psz;
};

struct SWepSlotScr6
{
    u64 a;
    u64 b;
    const u8* pInfo;
}; // sizeof = 0x18

extern "C" {
extern u8 g_ScriptDmgTagScr6[16];
extern u8 g_ScriptEntTagScr6[16];
extern Vector g_vecZeroScr6;
extern SWepSlotScr6* g_pWepTableScr6;

SDmgHolderScr6* SQ_GetScriptDmgScr6(void* pUnused, const void* pObj, void* pTag);
void* SQ_GetScriptEntScr6(HSQUIRRELVM2* v, const SQObject2* pObj, void* pTag);
void ScriptErrorScr6(const char* pszMsg);
u16 WepTable_GetInvalidIdScr6();
void Ent_Call5ArgsScr6(void* pEnt, s32 a, s32 b, s32 c, s32 d, s32 e);
void Ent_CallVecsScr6(void* pEnt, s32 a, s32 b, s32 c, const Vector* pV1, const Vector* pV2);
}


// ============================================================================
// ScriptDamageInfo Setters & Entity NetVar Script Bindings (Batch L)
// ============================================================================

#include <intrin.h>

struct SDmgHolderScr7
{
    u8* pMut;
    const u8* pRo;
};

struct SGlobalsNetScr7
{
    u8 _pad00[0x78];
    u8* pEdictFlags; // +0x78
};

extern "C" {
extern u8 g_ScriptDmgTagScr7[16];
extern SGlobalsNetScr7* g_pGlobalsNetScr7;

SDmgHolderScr7* SQ_GetScriptDmgScr7(void* pVM, const void* pObj, void* pTag);
void ScriptErrorScr7(const char* pszMsg);
void DmgInfo_SetVecHelperScr7(u8* pDmg, const Vector* pVec);
bool SQ_GetThisEntScr7(HSQUIRRELVM2* v, u8** ppOutEnt);
}

static __forceinline void Ent_MarkNetDirtyScr7(u8* pEnt)
{
    u16 nEdict = *(u16*)(pEnt + 0x58);
    if ((s16)nEdict != -1)
    {
        _InterlockedOr16((volatile short*)(g_pGlobalsNetScr7->pEdictFlags + (s64)(s16)nEdict * 2 + 0x40), 0x200);
    }
}


extern "C" void ParticleApply_140BB3660(SQObject2* object, const f32* value);

// @decomp va=0x140bc4730 symbol=SQ_ParticleCall_140BC4730 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ParticleCall_140BC4730(HSQUIRRELVM2* vm)
{
    SQObject2* stack = vm->m_pStackBase;
    SQObject2 object = stack[1];
    SQObject2* argument = &object;
    if (object.m_nType == 0x1000001u)
        argument = nullptr;

    ParticleApply_140BB3660(argument, &stack[2].vec.x);
    return SQ_FinishReturn(vm, 0);
}
