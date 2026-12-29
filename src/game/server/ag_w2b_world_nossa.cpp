// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server script string pair helpers compiled with /d2SSAOptimizer-.

#include "tier0/platform.h"

namespace AgW2BWorldNoSsa
{
struct SQString
{
    u8 pad00[0x40];
    char m_szVal[1];        // +0x40
};

struct SQObject
{
    u32 m_type;             // +0x00
    u32 m_pad04;            // +0x04
    SQString* m_pStr;       // +0x08
};

struct SQStackBase
{
    u8 pad00[0x10];
    SQObject m_args[3];     // +0x10
};

struct SQSharedState
{
    u8 pad00[0x4428];
    void* m_pErrCtx;        // +0x4428
    u64 m_pad4430;          // +0x4430
    s32 m_nError;           // +0x4438
};

struct SQVM
{
    u8 pad00[0x58];
    SQStackBase* m_pStack;  // +0x58
    SQSharedState* m_pSS;   // +0x60
};

struct CBaseEntity
{
    u8 pad00[0x08];
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x588];
    u32 m_nTeam594;         // +0x594
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct PingTraceFilter
{
    void** vftable;         // +0x00
    u8 pad08[0x08];
    void* m_p10;            // +0x10
    void* m_p18;            // +0x18
    u32 m_n20;              // +0x20
    u32 m_pad24;            // +0x24
    u32 m_n28;              // +0x28
};

struct StrOut
{
    const char* m_psz;
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];

    StrOut* StrOpA_140C478A0(StrOut* out, const char* a, const char* b);
    StrOut* StrOpB_140C47740(StrOut* out, const char* a, const char* b);
    void SqPushString_141061B50(SQVM* vm, const char* str, s32 len);
    void SqThrowError_141055B50(void* ctx, SQVM* vm);
    bool TraceFilterUseCheck_140C412D0(CBaseEntity* ent, void* p10, void* p18, u32 mask, u32 n20);
    bool TeamCompare_140BB6A40(u32 team, u32 other);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        u32 idx = static_cast<u16>(h);
        CEntInfo48* tbl = g_EntList_14241F1A8;
        if (tbl[idx].m_SerialNumber == static_cast<s32>(h >> 16))
            return tbl[idx].m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140c83230 symbol=ScriptStrPairA_140C83230 status=cleaned name=sub_140c83230 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ScriptStrPairA_140C83230(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrOpA_140C478A0(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x140c832a0 symbol=ScriptStrPairB_140C832A0 status=cleaned name=sub_140c832a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ScriptStrPairB_140C832A0(SQVM* vm)
{
    StrOut out;
    SQObject* args = vm->m_pStack->m_args;
    SqPushString_141061B50(vm, StrOpB_140C47740(&out, args[0].m_pStr->m_szVal, args[1].m_pStr->m_szVal)->m_psz, -1);
    if (vm->m_pSS->m_nError == 0)
        return 1;
    SqThrowError_141055B50(vm->m_pSS->m_pErrCtx, vm);
    return -1;
}

// @decomp va=0x140c49110 size=129 symbol=CPingTraceFilter_vfunc_1_140C49110 status=cleaned name=CPingTraceFilter::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPingTraceFilter_vfunc_1_140C49110(PingTraceFilter* self, CBaseEntity* ent, u32 mask)
{
    if (!TraceFilterUseCheck_140C412D0(ent, self->m_p10, self->m_p18, mask, self->m_n20))
        return false;
    CBaseEntity* resolved = ResolveHandle(ent->m_hEnt);
    return !TeamCompare_140BB6A40(resolved->m_nTeam594, self->m_n28);
}

} // namespace AgW2BWorldNoSsa
