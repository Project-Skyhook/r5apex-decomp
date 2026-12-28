// AI Combat & NPC Command Script Bindings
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

// @decomp va=0x140f388d0 symbol=SQBind_AI_140f388d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f388d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f388d0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38a40 symbol=SQBind_AI_140f38a40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38a40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38a40(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38ee0 symbol=SQBind_AI_140f38ee0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38ee0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38ee0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a4e0 symbol=SQBind_AI_140f3a4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a4e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a530 symbol=SQBind_AI_140f3a530 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a530 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a530(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a580 symbol=SQBind_AI_140f3a580 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a580 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a580(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a5d0 symbol=SQBind_AI_140f3a5d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a5d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a5d0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3aa70 symbol=SQBind_AI_140f3aa70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aa70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aa70(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3aac0 symbol=SQBind_AI_140f3aac0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aac0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aac0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ab90 symbol=SQBind_AI_140f3ab90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ab90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ab90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3aca0 symbol=SQBind_AI_140f3aca0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aca0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aca0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b000 symbol=SQBind_AI_140f3b000 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b000(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b0b0 symbol=SQBind_AI_140f3b0b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b0b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b0b0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b160 symbol=SQBind_AI_140f3b160 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b160 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b160(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b210 symbol=SQBind_AI_140f3b210 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b210 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b210(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b490 symbol=SQBind_AI_140f3b490 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b490 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b490(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b7e0 symbol=SQBind_AI_140f3b7e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b7e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c300 symbol=SQBind_AI_140f3c300 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c300 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c300(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c7e0 symbol=SQBind_AI_140f3c7e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c7e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c970 symbol=SQBind_AI_140f3c970 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c970 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c970(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c9c0 symbol=SQBind_AI_140f3c9c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c9c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c9c0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ca10 symbol=SQBind_AI_140f3ca10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ca10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ca10(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cce0 symbol=SQBind_AI_140f3cce0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cce0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cce0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d540 symbol=SQBind_AI_140f3d540 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d540 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d540(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodVoid(pEnt);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38920 symbol=SQBind_AI_140f38920 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38920 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38920(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38a90 symbol=SQBind_AI_140f38a90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38a90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38a90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39a10 symbol=SQBind_AI_140f39a10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39a10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39a10(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39b40 symbol=SQBind_AI_140f39b40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39b40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39b40(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39bb0 symbol=SQBind_AI_140f39bb0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39bb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39bb0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39c20 symbol=SQBind_AI_140f39c20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39c20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39c20(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b5a0 symbol=SQBind_AI_140f3b5a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b5a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b5a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b8e0 symbol=SQBind_AI_140f3b8e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b8e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b8e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3bac0 symbol=SQBind_AI_140f3bac0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bac0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bac0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cb20 symbol=SQBind_AI_140f3cb20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cb20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cb20(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cb90 symbol=SQBind_AI_140f3cb90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cb90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cb90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cc00 symbol=SQBind_AI_140f3cc00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cc00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cc00(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cc70 symbol=SQBind_AI_140f3cc70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cc70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cc70(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d2a0 symbol=SQBind_AI_140f3d2a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d2a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d2a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d310 symbol=SQBind_AI_140f3d310 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d310 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d310(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d380 symbol=SQBind_AI_140f3d380 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d380 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d380(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    SQObjectAI* pBase = v->m_pStackBase;
    f32 flVal = (pBase[1].m_nType == 0x5000004u) ? pBase[1].m_Val.flFloat : (f32)pBase[1].m_Val.nInt;
    AI_MethodFloat(pEnt, flVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38e80 symbol=SQBind_AI_140f38e80 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38e80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38e80(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39cf0 symbol=SQBind_AI_140f39cf0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39cf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39cf0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39e70 symbol=SQBind_AI_140f39e70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39e70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39e70(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39ed0 symbol=SQBind_AI_140f39ed0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ed0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ed0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39f90 symbol=SQBind_AI_140f39f90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39f90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39f90(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a620 symbol=SQBind_AI_140f3a620 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a620 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a620(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a680 symbol=SQBind_AI_140f3a680 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a680 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a680(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a6e0 symbol=SQBind_AI_140f3a6e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a6e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a6e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a740 symbol=SQBind_AI_140f3a740 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a740 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a740(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a7a0 symbol=SQBind_AI_140f3a7a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a7a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a7a0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3af40 symbol=SQBind_AI_140f3af40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3af40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3af40(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3afa0 symbol=SQBind_AI_140f3afa0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3afa0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3afa0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b4e0 symbol=SQBind_AI_140f3b4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b4e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ca60 symbol=SQBind_AI_140f3ca60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ca60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ca60(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d740 symbol=SQBind_AI_140f3d740 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d740 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d740(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodBool(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f38f30 symbol=SQBind_AI_140f38f30 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38f30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38f30(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f39270 symbol=SQBind_AI_140f39270 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39270 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39270(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3a800 symbol=SQBind_AI_140f3a800 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a800 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a800(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3ae70 symbol=SQBind_AI_140f3ae70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ae70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ae70(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b050 symbol=SQBind_AI_140f3b050 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b050 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b050(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b100 symbol=SQBind_AI_140f3b100 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b100 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b100(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b1b0 symbol=SQBind_AI_140f3b1b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b1b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b1b0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3b260 symbol=SQBind_AI_140f3b260 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b260 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b260(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3c350 symbol=SQBind_AI_140f3c350 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c350 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c350(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d0c0 symbol=SQBind_AI_140f3d0c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d0c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d0c0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d480 symbol=SQBind_AI_140f3d480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d480(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3d4e0 symbol=SQBind_AI_140f3d4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d4e0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3daf0 symbol=SQBind_AI_140f3daf0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3daf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3daf0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3dbe0 symbol=SQBind_AI_140f3dbe0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3dbe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3dbe0(SQVMAI* v)
{
    void* pEnt;
    if (!sq_getentity_ai(v, &pEnt))
        return -1;
    AI_MethodStr(pEnt, v->m_pStackBase[1].m_Val.pString->m_szVal);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI(v->m_pShared->m_pErrHandler, v);
    return -1;
}
