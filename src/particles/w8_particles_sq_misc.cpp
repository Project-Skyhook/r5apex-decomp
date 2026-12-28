// Squirrel wrappers for entity/player/stringtable/particle system helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct SQRefObjM
{
    void** vtbl;
    u32 refCount;
};

struct SQObjM
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        s64 m_iVal;
        f32 m_fVal;
        SQRefObjM* m_pRef;
        struct
        {
            u8 _pad[0x40];
            char m_szData[1];
        }* m_pString;
    };
};

struct SQSharedStateM
{
    u8 _pad00[0x4428];
    void* m_pErrorContext;
    s32 m_nAllocBucket;
    u32 _pad4434;
    s32 m_nErrorFlag;
};

struct HSQUIRRELVM_M
{
    u8 _pad00[0x58];
    SQObjM* m_pStackBase;
    SQSharedStateM* m_pSharedState;
    u8 _pad68[0x10];
    s32 m_nTop;
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjM* m_pStack;
};

struct EntClassM
{
    u8 _pad00[0x78];
    const char* m_pszClassName;
};

struct EntityListSlotM
{
    u8 _pad00[0x34];
    s32 m_nMaxPlayers;
    u8 _pad38[0x40];
    u8* m_pSlotsBase; // +0x78
};

struct PlayerStateM
{
    u8 _pad00[0x6300];
    s32 m_nState;
};

struct ClientEntM
{
    u8 _pad00[0x24c4];
    u8 m_bFlag24c4;
    u8 m_bFlag24c5;
    u8 m_bFlag24c6;
    u8 _pad24c7;
    f32 m_flVal24c8;
};

extern "C" {
extern u8 g_EntityClass_1423a29d0[];
extern void*** g_pEngineClient_14d4ec388;
extern void*** g_pObj_14234a768;
extern void*** g_pStringTable_14d4ec378;
extern EntityListSlotM* g_pEntGlobals_14d4ec368;
extern const char g_szEmpty_141324120[];

void* SQ_GetEntityChecked_141056980(HSQUIRRELVM_M* v, const SQObjM* pObj, void* pClass);
u8 sq_getentity_1410586e0(HSQUIRRELVM_M* v, void** ppEnt);
void ScriptError_1408ddb70(const char* pszFmt, ...);
void SQ_ThrowVMError_141055b50(void* pErrCtx, HSQUIRRELVM_M* v);
void sq_pushbool_141061cd0(HSQUIRRELVM_M* v, u32 bVal);
void sq_pushstring_141061a50(HSQUIRRELVM_M* v, const char* pszStr, s32 nLen);
void sq_pushentity_140b38440(HSQUIRRELVM_M* v, void* pEnt);
s32 strcasecmp_140466d30(const char* a, const char* b);

void fn_140bb52e0(void* a, void* b);
s32 fn_140bb5bb0(s32 a, s32 b);
void fn_140bb61d0(void* ent, s32 a, s32 b, f32 c);
u8 fn_140bb5e10(const char* s, u8 b);
void fn_140b82dd0(void* e1, s32 a, void* e2, s32 b, s32 c);
void fn_140b82a30(void* e, s32 a, s32 b);
void fn_140b82bf0(void* e1, s32 a, void* e2);
void fn_140b82b40(void* e, s32 a, const void* v);
void fn_140b828a0(void* e, s32 a, const void* v);
void fn_140d743f0(void* e);
void fn_140d74490(void* e, s32 z);
void UTIL_Remove_140e37010(void* e);
void* fn_140b826f0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2);
void* fn_140b82560(void* e, s32 a, s32 b, s32 c);
void fn_140b821a0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2, s32 d, s32 f);
void fn_140b81de0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2);
void fn_140b81ac0(void* e, s32 a, s32 b, s32 c, s32 d, s32 f);
void fn_140b81790(void* e, s32 a, s32 b, s32 c);
void fn_140b711f0(void* e, s32 a, s32 b, const void* v, s32 c, s32 d, s32 f);
void fn_140b68420(void* e, s32 z);
u8 fn_140b657a0(const char* s);
}

static FORCEINLINE s32 FinishM(HSQUIRRELVM_M* v, s32 nRet)
{
    SQSharedStateM* pSS = v->m_pSharedState;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    SQ_ThrowVMError_141055b50(pSS->m_pErrorContext, v);
    return -1;
}

static FORCEINLINE s32 ReadIntM(const SQObjM* pArg)
{
    return (pArg->m_nType == 0x5000002) ? static_cast<s32>(pArg->m_iVal) : static_cast<s32>(pArg->m_fVal);
}

static FORCEINLINE f32 ReadFloatM(const SQObjM* pArg)
{
    return (pArg->m_nType == 0x5000004) ? pArg->m_fVal : static_cast<f32>(static_cast<s32>(pArg->m_iVal));
}

static FORCEINLINE void* GetEntM(HSQUIRRELVM_M* v, const SQObjM* pArg)
{
    SQObjM tmp = *pArg;
    return SQ_GetEntityChecked_141056980(v, &tmp, g_EntityClass_1423a29d0);
}

static FORCEINLINE void* GetEntArgM(HSQUIRRELVM_M* v, s32 idx)
{
    SQObjM tmp = v->m_pStackBase[idx];
    return SQ_GetEntityChecked_141056980(v, &tmp, g_EntityClass_1423a29d0);
}

static FORCEINLINE void PushIntM(HSQUIRRELVM_M* v, s32 val)
{
    SQObjM obj;
    obj.m_nType = 0x5000002;
    obj.m_nPad = 0;
    obj.m_iVal = 0;
    *reinterpret_cast<s32*>(&obj.m_iVal) = val;
    SQObjM* slot = &v->m_pStack[v->m_nTop++];
    if (slot->m_nType & 0x8000000)
    {
        SQRefObjM* old = slot->m_pRef;
        *slot = obj;
        if (--old->refCount == 0)
            reinterpret_cast<void(*)(SQRefObjM*)>(old->vtbl[1])(old);
    }
    else
    {
        *slot = obj;
    }
}

static FORCEINLINE void* CheckParticleSystemM(HSQUIRRELVM_M* v)
{
    SQObjM* args = v->m_pStackBase;
    void* ent = GetEntM(v, &args[1]);
    if (ent)
    {
        const char* cls = reinterpret_cast<EntClassM*>(ent)->m_pszClassName;
        if (!cls)
            cls = g_szEmpty_141324120;
        if (strcasecmp_140466d30(cls, "info_particle_system") == 0)
            return ent;
    }
    ScriptError_1408ddb70("Entity is not a particle system");
    return nullptr;
}


// @decomp va=0x140bc6060 symbol=SQ_Particle_PlayerV490 status=cleaned name=SQ_Particle::PlayerV490 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Particle_PlayerV490(HSQUIRRELVM_M* v)
{
    void* ent = GetEntM(v, &v->m_pStackBase[1]);
    if (ent && reinterpret_cast<u8(*)(void*)>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
    {
        void*** eng = g_pEngineClient_14d4ec388;
        u16 idx = *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(ent) + 0x58);
        reinterpret_cast<void(*)(void*, u32)>((*eng)[0x490 / 8])(eng, idx);
    }
    else
    {
        ScriptError_1408ddb70("First argument is not a player");
    }
    return FinishM(v, 0);
}






// @decomp va=0x140bc7a70 symbol=SQ_Particle_StrBoolRetBool status=cleaned name=SQ_Particle::StrBoolRetBool subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Particle_StrBoolRetBool(HSQUIRRELVM_M* v)
{
    SQObjM* args = v->m_pStackBase;
    const char* s = args[1].m_pString->m_szData;
    bool flag = (static_cast<s32>(args[2].m_iVal) != 0);
    sq_pushbool_141061cd0(v, fn_140bb5e10(s, flag));
    return FinishM(v, 1);
}




















