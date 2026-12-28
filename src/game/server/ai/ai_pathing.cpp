// AI Pathing, Query & Navigation Script Bindings
// Source Engine server/ai module (r5apex.exe)

#include "tier0/platform.h"

struct SQStringObjAI
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObjectAI
{
    u32 m_nType;                 // +0x00
    union
    {
        u32 m_nPad;
        f32 m_flVecX;
    };                           // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQStringObjAI* pString;
    } m_Val;                     // +0x08
};
static_assert(sizeof(SQObjectAI) == 0x10, "SQObjectAI size mismatch");

struct SQSharedStateAI
{
    u8 _pad00[0x4428];
    void* m_pErrHandler;         // +0x4428
    u8 _pad4430[0x08];
    s32 m_bHasError;             // +0x4438
};

struct SQVMAI
{
    u8 _pad00[0x58];
    SQObjectAI* m_pStackBase;    // +0x58
    SQSharedStateAI* m_pShared;  // +0x60
};

extern "C" {
bool sq_getentity_ai(SQVMAI* v, void** ppOut);
void SQ_ReportErrorAI(void* pErrHandler, SQVMAI* v);
void sq_pushbool_ai(SQVMAI* v, u32 bVal);
void sq_pushentity_ai(SQVMAI* v, void* pEnt);
void AI_MethodVoid(void* pEnt);
void AI_MethodFloat(void* pEnt, f32 flVal);
void AI_MethodBool(void* pEnt, bool bVal);
void AI_MethodStr(void* pEnt, const char* pszStr);
bool AI_MethodRetBool(void* pEnt);
void* AI_MethodRetEnt(void* pEnt);
void AI_MethodInt(void* pEnt, s32 nVal);
void AI_MethodVec(void* pEnt, const f32* pVec);
s32 AI_MethodVM(void* pEnt, SQVMAI* v);
void AI_MethodIntBool(void* pEnt, s32 nVal, bool bVal);
bool AI_MethodIntRetBool(void* pEnt, s32 nVal);
void AI_MethodVecVec(void* pEnt, const f32* pA, const f32* pB);
void AI_MethodStrBool(void* pEnt, const char* pszStr, bool bVal);
void AI_MethodStrVecVecFloat(void* pEnt, const char* pszStr, const f32* pA, const f32* pB, f32 flVal);
void AI_MethodFloatFloat(void* pEnt, f32 flA, f32 flB);
}

// @decomp va=0x140f393a0 symbol=SQBind_AI_140f393a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f393a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f393a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f399b0 symbol=SQBind_AI_140f399b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f399b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f399b0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39a80 symbol=SQBind_AI_140f39a80 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39a80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39a80(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39ae0 symbol=SQBind_AI_140f39ae0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ae0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ae0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39c90 symbol=SQBind_AI_140f39c90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39c90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39c90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39d50 symbol=SQBind_AI_140f39d50 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39d50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39d50(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39db0 symbol=SQBind_AI_140f39db0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39db0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39db0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39e10 symbol=SQBind_AI_140f39e10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39e10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39e10(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39f30 symbol=SQBind_AI_140f39f30 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39f30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39f30(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a480 symbol=SQBind_AI_140f3a480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a480(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b540 symbol=SQBind_AI_140f3b540 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b540 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b540(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d7a0 symbol=SQBind_AI_140f3d7a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d7a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d7a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3dc40 symbol=SQBind_AI_140f3dc40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3dc40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3dc40(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushbool_ai(v, AI_MethodRetBool(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39400 symbol=SQBind_AI_140f39400 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39400 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39400(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ba00 symbol=SQBind_AI_140f3ba00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ba00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ba00(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ba60 symbol=SQBind_AI_140f3ba60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ba60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ba60(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3bea0 symbol=SQBind_AI_140f3bea0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bea0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bea0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3bf00 symbol=SQBind_AI_140f3bf00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bf00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bf00(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3bf60 symbol=SQBind_AI_140f3bf60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bf60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bf60(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3bfc0 symbol=SQBind_AI_140f3bfc0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bfc0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bfc0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c020 symbol=SQBind_AI_140f3c020 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c020 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c020(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c1e0 symbol=SQBind_AI_140f3c1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c1e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c240 symbol=SQBind_AI_140f3c240 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c240(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c2a0 symbol=SQBind_AI_140f3c2a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c2a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c2a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d240 symbol=SQBind_AI_140f3d240 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d240(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    sq_pushentity_ai(v, AI_MethodRetEnt(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a2c0 symbol=SQBind_AI_140f3a2c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a2c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a2c0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a330 symbol=SQBind_AI_140f3a330 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a330 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a330(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a3a0 symbol=SQBind_AI_140f3a3a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a3a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a3a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a410 symbol=SQBind_AI_140f3a410 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a410 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a410(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3aa00 symbol=SQBind_AI_140f3aa00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aa00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aa00(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3aed0 symbol=SQBind_AI_140f3aed0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aed0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aed0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d9d0 symbol=SQBind_AI_140f3d9d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d9d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d9d0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodInt(pEnt, nVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39070 symbol=SQBind_AI_140f39070 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39070 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39070(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVec(pEnt, &v->m_pStackBase[1].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3abe0 symbol=SQBind_AI_140f3abe0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3abe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3abe0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVec(pEnt, &v->m_pStackBase[1].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ac40 symbol=SQBind_AI_140f3ac40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ac40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ac40(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVec(pEnt, &v->m_pStackBase[1].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d120 symbol=SQBind_AI_140f3d120 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d120 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d120(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVec(pEnt, &v->m_pStackBase[1].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d180 symbol=SQBind_AI_140f3d180 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d180 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d180(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVec(pEnt, &v->m_pStackBase[1].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f367e0 symbol=SQBind_AI_140f367e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f367e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f367e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    s32 nRet = AI_MethodVM(pEnt, v);
    if (!v->m_pShared->m_bHasError)
        return nRet;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f36b20 symbol=SQBind_AI_140f36b20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36b20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36b20(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    s32 nRet = AI_MethodVM(pEnt, v);
    if (!v->m_pShared->m_bHasError)
        return nRet;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f36b70 symbol=SQBind_AI_140f36b70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36b70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36b70(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    s32 nRet = AI_MethodVM(pEnt, v);
    if (!v->m_pShared->m_bHasError)
        return nRet;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f36bc0 symbol=SQBind_AI_140f36bc0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36bc0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36bc0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    s32 nRet = AI_MethodVM(pEnt, v);
    if (!v->m_pShared->m_bHasError)
        return nRet;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a070 symbol=SQBind_AI_140f3a070 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a070 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a070(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nFlag = pBase[2].m_Val.nInt;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodIntBool(pEnt, nVal, nFlag != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a1e0 symbol=SQBind_AI_140f3a1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a1e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nFlag = pBase[2].m_Val.nInt;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodIntBool(pEnt, nVal, nFlag != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a250 symbol=SQBind_AI_140f3a250 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a250 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a250(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nFlag = pBase[2].m_Val.nInt;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodIntBool(pEnt, nVal, nFlag != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c500 symbol=SQBind_AI_140f3c500 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c500 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c500(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nFlag = pBase[2].m_Val.nInt;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    AI_MethodIntBool(pEnt, nVal, nFlag != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39ff0 symbol=SQBind_AI_140f39ff0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ff0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ff0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    sq_pushbool_ai(v, AI_MethodIntRetBool(pEnt, nVal));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a0e0 symbol=SQBind_AI_140f3a0e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a0e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a0e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    sq_pushbool_ai(v, AI_MethodIntRetBool(pEnt, nVal));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a160 symbol=SQBind_AI_140f3a160 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a160 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a160(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    sq_pushbool_ai(v, AI_MethodIntRetBool(pEnt, nVal));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c480 symbol=SQBind_AI_140f3c480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c480(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x5000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    sq_pushbool_ai(v, AI_MethodIntRetBool(pEnt, nVal));
    if (!v->m_pShared->m_bHasError)
        return 1;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38bb0 symbol=SQBind_AI_140f38bb0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38bb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38bb0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    AI_MethodVecVec(pEnt, &pBase[1].m_flVecX, &pBase[2].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d1e0 symbol=SQBind_AI_140f3d1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d1e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    AI_MethodVecVec(pEnt, &pBase[1].m_flVecX, &pBase[2].m_flVecX);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38f90 symbol=SQBind_AI_140f38f90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38f90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38f90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    AI_MethodStrBool(pEnt, pBase[1].m_Val.pString->m_szVal, pBase[2].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39000 symbol=SQBind_AI_140f39000 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39000(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    AI_MethodStrBool(pEnt, pBase[1].m_Val.pString->m_szVal, pBase[2].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f390d0 symbol=SQBind_AI_140f390d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f390d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f390d0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[4].m_nType == 0x5000004u) ? pBase[4].m_Val.flFloat : (f32)pBase[4].m_Val.nInt;
    AI_MethodStrVecVecFloat(pEnt, pBase[1].m_Val.pString->m_szVal, &pBase[2].m_flVecX, &pBase[3].m_flVecX, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f391e0 symbol=SQBind_AI_140f391e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f391e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f391e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[4].m_nType == 0x5000004u) ? pBase[4].m_Val.flFloat : (f32)pBase[4].m_Val.nInt;
    AI_MethodStrVecVecFloat(pEnt, pBase[1].m_Val.pString->m_szVal, &pBase[2].m_flVecX, &pBase[3].m_flVecX, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b6c0 symbol=SQBind_AI_140f3b6c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b6c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b6c0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flB = (pBase[2].m_nType == 0x5000004u) ? pBase[2].m_Val.flFloat : (f32)pBase[2].m_Val.nInt;
    f32 flA = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloatFloat(pEnt, flA, flB);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b750 symbol=SQBind_AI_140f3b750 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b750 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b750(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flB = (pBase[2].m_nType == 0x5000004u) ? pBase[2].m_Val.flFloat : (f32)pBase[2].m_Val.nInt;
    f32 flA = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloatFloat(pEnt, flA, flB);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}
