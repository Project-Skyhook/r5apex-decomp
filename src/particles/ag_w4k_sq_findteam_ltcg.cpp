// @decomp-ltcg
// Source Engine particles: FindTeammatesForPlayers Squirrel wrapper.
#include "tier0/platform.h"

namespace
{
struct SQVal_ft
{
    u32 type;
    u32 pad_04;
    u64 u;
};
static_assert(sizeof(SQVal_ft) == 0x10, "SQVal_ft size");

struct SQSharedState_ft
{
    u8    pad_00[0x4428];
    void* errCtx;
    u8    pad_4430[0x08];
    s32   errFlag;
};

struct SQVM_ft
{
    u8                pad_00[0x58];
    SQVal_ft*         stackBase;
    SQSharedState_ft* sharedState;
};
} // namespace

static volatile u64 g_sqFtSink_k7;

static DECOMP_NOINLINE void* sub_141056980(SQVM_ft* /*vm*/, SQVal_ft* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sqFtSink_k7) < 1)
            g_sqFtSink_k7 = g_sqFtSink_k7 + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

static DECOMP_NOINLINE void __fastcall sub_140bb6350(SQVM_ft* vm, void* /*unused*/, void* buf)
{
    g_sqFtSink_k7 = reinterpret_cast<u64>(vm) + reinterpret_cast<u64>(buf);
}

extern "C" {
extern void* g_SQTypeEnt_1423a29d0;
void __fastcall Warning_1408ddb70(const char* msg);
void __fastcall SQErr_141055b50(void* errCtx, SQVM_ft* vm);
}

// @decomp va=0x140bc37b0 symbol=SQ_FindTeammatesForPlayers status=cleaned name=sub_140bc37b0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_FindTeammatesForPlayers(SQVM_ft* vm)
{
    SQVal_ft* arg = &vm->stackBase[1];
    switch (arg->type)
    {
    case 0x8000040u:
    {
        u8 buf[0x100];
        sub_140bb6350(vm, nullptr, buf);
        break;
    }
    case 0xa008000u:
    case 0xa400000u:
    {
        SQVal_ft copy = *arg;
        if (!sub_141056980(nullptr, &copy, &g_SQTypeEnt_1423a29d0))
            Warning_1408ddb70("you passed in an instance of something that isn't an entity");
        break;
    }
    default:
        Warning_1408ddb70("Invalid parameter to FindTeammatesForPlayers - must be a valid player or array of players");
        break;
    }
    SQSharedState_ft* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return 0;
    SQErr_141055b50(ss->errCtx, vm);
    return -1;
}

extern "C" __declspec(dllexport) void* __keep_ag_w4k_sq_ft(SQVM_ft* vm, SQVal_ft* v, void* t, void* b)
{
    sub_140bb6350(vm, t, b);
    return sub_141056980(vm, v, t);
}
