// @decomp-flags /fp:precise /d2SSAOptimizer-
// Client script string pair queries and two-string check compiled with /d2SSAOptimizer-.
#include "tier0/platform.h"

namespace AgW6mSqStrNoSsa
{

struct SQString
{
    u8 pad00[0x40];
    char m_szVal[1];
};

struct SQObject
{
    u32 m_type;
    u32 m_pad04;
    SQString* m_pStr;
};

struct SQStackBase
{
    u8 pad00[0x10];
    SQObject m_args[3];
};

struct SQSharedState
{
    u8 pad00[0x4428];
    void* m_pErrCtx;
    u64 m_pad4430;
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x58];
    SQStackBase* m_pStack;
    SQSharedState* m_pSS;
};

struct StrOut
{
    const char* m_psz;
};

extern "C"
{
    StrOut* StrQueryA_1408B3690(StrOut* out, const char* a, const char* b);
    StrOut* StrQueryB_1408B3530(StrOut* out, const char* a, const char* b);
    bool CheckTwoStrings_1408B4130(const char* a, const char* b);
    void SqPushString_141061B50(SQVM* vm, const char* str, s32 len);
    void SqPushBool_141061CD0(SQVM* vm, u32 val);
    void SqThrowError_141055B50(void* ctx, SQVM* vm);
}

} // namespace AgW6mSqStrNoSsa

using namespace AgW6mSqStrNoSsa;

extern "C"
{

// @decomp va=0x1408f5de0 symbol=SQ_StrQueryA_1408F5DE0 status=cleaned name=sub_1408f5de0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_StrQueryA_1408F5DE0(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrQueryA_1408B3690(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x1408f5e50 symbol=SQ_StrQueryB_1408F5E50 status=cleaned name=sub_1408f5e50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_StrQueryB_1408F5E50(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrQueryB_1408B3530(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x1408f6290 symbol=SQ_CheckTwoStrings_1408F6290 status=cleaned name=sub_1408f6290 subsys=client_entities
DECOMP_NOINLINE s32 SQ_CheckTwoStrings_1408F6290(SQVM* vm)
{
    SQObject* args = vm->m_pStack->m_args;
    SqPushBool_141061CD0(vm, CheckTwoStrings_1408B4130(args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal));
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

} // extern "C"
