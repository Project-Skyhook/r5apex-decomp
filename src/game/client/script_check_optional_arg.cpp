// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SQObject
{
    u32 _type;
    u32 pad04;
    u64 v0;
};

struct SQVM_Shared
{
    u8 pad00[0x4428];
    void* m_pStack;     // +0x4428
    u8 pad4430[0x08];
    s32 m_nError;       // +0x4438
};

struct SQVM
{
    u8 pad00[0x58];
    u8* m_pArgs;            // +0x58
    SQVM_Shared* m_pShared; // +0x60
    u8 pad68[0x10];
    s32 m_nTop;             // +0x78
    u8 pad7c[0x0c];
    SQObject* m_pStack;     // +0x88
};

extern "C" void Script_SetError_141055B50(void* stack, SQVM* v);
extern "C" void Script_PushBool_141061CD0(SQVM* v, bool val);
extern "C" bool Fn_14082D5C0(SQObject* obj);

static __forceinline s32 CheckVMReturn(SQVM* v, s32 ret)
{
    SQVM_Shared* sh = v->m_pShared;
    if (sh->m_nError == 0)
        return ret;
    Script_SetError_141055B50(sh->m_pStack, v);
    return -1;
}

}

// @decomp va=0x1408454c0 symbol=SQ_CheckOptArg_1408454C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_CheckOptArg_1408454C0(SQVM* v)
{
    SQObject obj = *reinterpret_cast<SQObject*>(v->m_pArgs + 0x10);
    SQObject* pInput = (obj._type == 0x1000001u) ? nullptr : &obj;
    u64 pBits;
    _addcarry_u64(0, reinterpret_cast<u64>(pInput), 0, &pBits);
    SQObject* p = reinterpret_cast<SQObject*>(pBits);
    Script_PushBool_141061CD0(v, Fn_14082D5C0(p));
    return CheckVMReturn(v, 1);
}
