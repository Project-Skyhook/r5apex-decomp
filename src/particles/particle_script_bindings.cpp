// Particle & Script VM Bindings (ScriptDamageInfo, Team/Playlist & Entity Script Helpers)
// Source Engine particles / script binding module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct CScriptDamageInfo
{
    f32 m_flDamage;          // +0x00
    Vector m_vecDamagePos;   // +0x04
    Vector m_vecDamageForce; // +0x10
    u8 _pad1c[0x0c];
    u32 m_hInflictor;        // +0x28
    u32 m_hAttacker;         // +0x2c
    u32 m_hWeapon;           // +0x30
    u16 m_nWeaponId;         // +0x34
    u8 m_bFlag36;            // +0x36
    u8 _pad37;
    f32 m_flField38;         // +0x38
    f32 m_flField3C;         // +0x3c
    f32 m_flField40;         // +0x40
    u8 _pad44[0x18];
    u32 m_nCustomDamageType; // +0x5c
    u32 m_nDamageSourceId;   // +0x60
    s32 m_nSourceNameIdx;    // +0x64
    f32 m_flField68;         // +0x68
    f32 m_flField6C;         // +0x6c
    u32 _pad70;
    u32 m_nDamageFlags;      // +0x74
    u32 _pad78;
    u32 m_nHitGroup;         // +0x7c
};

struct CScriptDamageInfoHolder
{
    CScriptDamageInfo* m_pMutable;        // +0x00
    const CScriptDamageInfo* m_pReadOnly; // +0x08
};

struct SQObjectSmall
{
    u32 m_nType;  // +0x00
    u32 m_nPad;   // +0x04
    u64 m_nVal;   // +0x08
};

struct SQSharedStateDmg
{
    u8 _pad00[0x4428];
    void* m_pErrorContext; // +0x4428
    s32 m_nAllocBucket;    // +0x4430
    u32 _pad4434;
    s32 m_nErrorFlag;      // +0x4438
};

struct HSQUIRRELVM_Dmg
{
    u8 _pad00[0x58];
    SQObjectSmall* m_pStackBase;      // +0x58
    SQSharedStateDmg* m_pSharedState; // +0x60
};

struct CRBTreeNodeScript
{
    CRBTreeNodeScript* m_pLeft;   // +0x00
    CRBTreeNodeScript* m_pParent; // +0x08
    CRBTreeNodeScript* m_pRight;  // +0x10
};

struct CRBTreeScript
{
    CRBTreeNodeScript* m_pHead;   // +0x00
    u64 m_nSize;                  // +0x08
};

struct CSQStructNode
{
    u32 m_nType;                  // +0x00
    u32 _pad04;
    u32 _pad08;
    s32 m_nDelta;                 // +0x0c
};

struct CSQStructBuilder
{
    u8 _pad00[0x4208];
    u8* m_pPoolBase;              // +0x4208
};

struct CBaseEntScriptInst
{
    u8 _pad00[0x5f0];
    s64 m_hScriptInst;            // +0x5f0
};

class ITeamScriptObj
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
    virtual s32 GetTeamScore() = 0; // +0x8a8 (slot 277)
};

class IEnginePlaylistCheck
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
    virtual void _v88() = 0; virtual void _v89() = 0;
    virtual u8 HasPlaylist(const char* pszName) = 0; // +0x2d0 (slot 90)
};

extern "C" {
extern u8 g_ScriptDamageInfoClass[16];
extern const char* g_pszDamageSourceNames[];
extern const char g_szEmptyDmgStr[];
extern void* g_pScriptVMGlobal;
extern s32 g_nMissingScriptVMCount;
extern ITeamScriptObj** g_ppTeams;
extern s32 g_nTeamCount;
extern IEnginePlaylistCheck* g_pEnginePlaylistCheck;

void sq_pushinteger(HSQUIRRELVM_Dmg* v, s32 nVal);
void sq_pushstring(HSQUIRRELVM_Dmg* v, const char* pszStr, s32 nLen);
s32* SQ_GetEntityPropPtr(HSQUIRRELVM_Dmg* v);
void CRBTreeScript_EraseSubtree(CRBTreeScript* pTree, CRBTreeNodeScript* pRoot);
void OperatorDeleteScript(void* pMem, size_t nSize);
CSQStructNode* CSQStructBuilder_AllocNode(CSQStructBuilder* pBuilder, CSQStructNode* pPrev);
void CBaseEntity_GetScriptInstance(CBaseEntScriptInst* pEnt);
u8 ScriptHandle_IsValid(s64* pHandle);
}

static __forceinline s32 SQ_FinishDamageReturn(HSQUIRRELVM_Dmg* v, s32 nRet)
{
    SQSharedStateDmg* pSS = v->m_pSharedState;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    ScriptNative::PopPendingError(pSS->m_pErrorContext, v);
    return -1;
}

// @decomp va=0x140b29c70 symbol=SQ_RBTree_Destroy status=cleaned name=SQ_RBTree::Destroy subsys=particles
extern "C" void SQ_RBTree_Destroy(CRBTreeScript* pTree)
{
    CRBTreeScript_EraseSubtree(pTree, pTree->m_pHead->m_pParent);
    pTree->m_pHead->m_pParent = pTree->m_pHead;
    pTree->m_pHead->m_pLeft = pTree->m_pHead;
    pTree->m_pHead->m_pRight = pTree->m_pHead;
    pTree->m_nSize = 0;
    OperatorDeleteScript(pTree->m_pHead, 0x68);
}

// @decomp va=0x140b5ed60 symbol=CBaseEntity_EnsureScriptInstance status=cleaned name=CBaseEntity::EnsureScriptInstance subsys=particles
extern "C" bool CBaseEntity_EnsureScriptInstance(CBaseEntScriptInst* pThis)
{
    s64* pHandle = &pThis->m_hScriptInst;
    if (*pHandle != -1)
        return true;
    if (!g_pScriptVMGlobal)
    {
        if (g_nMissingScriptVMCount < 1)
            ++g_nMissingScriptVMCount;
        return false;
    }
    CBaseEntity_GetScriptInstance(pThis);
    return ScriptHandle_IsValid(pHandle) != 0;
}

// @decomp va=0x140bb2cf0 symbol=ScriptDamageInfo_GetFlag36 status=cleaned name=C_ScriptDamageInfo::GetFlag36 subsys=particles
extern "C" u8 ScriptDamageInfo_GetFlag36(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_bFlag36;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb2d30 symbol=ScriptDamageInfo_GetField38 status=cleaned name=C_ScriptDamageInfo::GetField38 subsys=particles
extern "C" f32 ScriptDamageInfo_GetField38(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_flField38;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140bb2d70 symbol=ScriptDamageInfo_GetField3C status=cleaned name=C_ScriptDamageInfo::GetField3C subsys=particles
extern "C" f32 ScriptDamageInfo_GetField3C(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_flField3C;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140bb2db0 symbol=ScriptDamageInfo_GetField40 status=cleaned name=C_ScriptDamageInfo::GetField40 subsys=particles
extern "C" f32 ScriptDamageInfo_GetField40(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_flField40;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140bb3030 symbol=ScriptDamageInfo_GetField68 status=cleaned name=C_ScriptDamageInfo::GetField68 subsys=particles
extern "C" f32 ScriptDamageInfo_GetField68(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_flField68;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140bb3070 symbol=ScriptDamageInfo_GetField6C status=cleaned name=C_ScriptDamageInfo::GetField6C subsys=particles
extern "C" f32 ScriptDamageInfo_GetField6C(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_flField6C;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0.0f;
}

// @decomp va=0x140bb31a0 symbol=ScriptDamageInfo_GetDamageFlags status=cleaned name=C_ScriptDamageInfo::GetDamageFlags subsys=particles
extern "C" u32 ScriptDamageInfo_GetDamageFlags(void* pObj)
{
    if (pObj)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(pObj, pObj, g_ScriptDamageInfoClass);
        if (pHolder)
            return pHolder->m_pReadOnly->m_nDamageFlags;
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    return 0;
}

// @decomp va=0x140bb5690 symbol=Script_GetTeamScoreByIndex status=cleaned name=Script_GetTeamScoreByIndex subsys=particles
extern "C" s32 Script_GetTeamScoreByIndex(s32 nTeamIdx)
{
    if (nTeamIdx < 0 || nTeamIdx >= g_nTeamCount)
    {
        DevWarning_8ddb70("Invalid team index: %d", nTeamIdx);
        return 0;
    }
    return g_ppTeams[nTeamIdx]->GetTeamScore();
}

// @decomp va=0x140bc2a30 symbol=SQ_GetEntityPropertyInt status=cleaned name=SQ_GetEntityPropertyInt subsys=particles
extern "C" s32 SQ_GetEntityPropertyInt(HSQUIRRELVM_Dmg* v)
{
    s32* pProp = SQ_GetEntityPropPtr(v);
    s32 nRet;
    if (!pProp)
    {
        nRet = -1;
    }
    else
    {
        sq_pushinteger(v, pProp[1]);
        nRet = 1;
    }
    return SQ_FinishDamageReturn(v, nRet);
}

// @decomp va=0x140bc4c60 symbol=SQ_ScriptDamageInfo_Validate status=cleaned name=SQ_DamageInfo_Validate subsys=particles
extern "C" s32 SQ_ScriptDamageInfo_Validate(HSQUIRRELVM_Dmg* v)
{
    SQObjectSmall arg0 = v->m_pStackBase[1];
    if (arg0.m_nType == 0x1000001u || !ScriptNative::Cast<CScriptDamageInfoHolder>(v, &arg0, g_ScriptDamageInfoClass))
    {
        DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    }
    return SQ_FinishDamageReturn(v, 0);
}

// @decomp va=0x140bc5770 symbol=SQ_ScriptDamageInfo_GetDamageSourceName status=cleaned name=SQ_DamageInfo_GetDamageSourceName subsys=particles
extern "C" s32 SQ_ScriptDamageInfo_GetDamageSourceName(HSQUIRRELVM_Dmg* v)
{
    SQObjectSmall arg0 = v->m_pStackBase[1];
    const char* pszName;
    if (arg0.m_nType != 0x1000001u)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(v, &arg0, g_ScriptDamageInfoClass);
        if (pHolder)
        {
            pszName = g_pszDamageSourceNames[pHolder->m_pReadOnly->m_nSourceNameIdx];
            goto push_str;
        }
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    pszName = g_szEmptyDmgStr;
push_str:
    sq_pushstring(v, pszName, -1);
    return SQ_FinishDamageReturn(v, 1);
}

// @decomp va=0x140bc5d80 symbol=SQ_ScriptDamageInfo_GetFlag36 status=cleaned name=SQ_DamageInfo_GetFlag36 subsys=particles
extern "C" s32 SQ_ScriptDamageInfo_GetFlag36(HSQUIRRELVM_Dmg* v)
{
    SQObjectSmall arg0 = v->m_pStackBase[1];
    u8 bVal;
    if (arg0.m_nType != 0x1000001u)
    {
        CScriptDamageInfoHolder* pHolder = ScriptNative::Cast<CScriptDamageInfoHolder>(v, &arg0, g_ScriptDamageInfoClass);
        if (pHolder)
        {
            bVal = pHolder->m_pReadOnly->m_bFlag36;
            goto push_val;
        }
    }
    DevWarning_8ddb70("first parameter is not a ScriptDamageInfo object");
    bVal = 0;
push_val:
    ScriptNative::PushBool(v, bVal);
    return SQ_FinishDamageReturn(v, 1);
}
