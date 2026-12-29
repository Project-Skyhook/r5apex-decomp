// @decomp-ltcg
// Client entity LTCG trace and hitbox Squirrel bindings.
#include "tier0/platform.h"

namespace AgW6kTraceHitboxLtcg
{

struct Vec3 { float x, y, z; };

struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

struct Ent58 { u8 pad[0x10]; void** vtbl10; };
struct EntVtbl { u8 pad[0x550]; u8* (*AsPlayer)(void*); };
struct EntObj { EntVtbl* vtbl; };

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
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

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    extern void* g_pSysA_14d40b3b0;
    extern void* g_pSysB_14d415040;
    extern void* g_pModel_14d413e20;
    void __fastcall Warning_1408ddb70(const char*, ...);
    void __fastcall PushBool_141061cd0(SQVM*, u32);
    void __fastcall sub_141055b50(void*, SQVM*);
    s32* __fastcall GetOut_1408b7a60(SQVM*);
    s32 __fastcall TraceRay_1408ad8d0(s32, const Vec3*, const Vec3*, void*, s32, s32, s32, s32);
    s32 __fastcall TraceHull_1408ad720(s32, const Vec3*, const Vec3*, const Vec3*, const Vec3*, s32, void*, s32, s32, s32);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_trace_hitbox_ltcg(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 SQGetOptInt(const SQVal* v, s32 def)
{
    if (v->type & 0x04000000u)
        return (v->type == 0x05000004u) ? static_cast<s32>(v->f) : v->i;
    return def;
}

static FORCEINLINE const Vec3* SQGetOptVec(const SQVal* v)
{
    return (v->type == 0x40000u) ? reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(v) + 4) : nullptr;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool HasHitboxFlag(Ent58* ent, s32 idx)
{
    void* model = reinterpret_cast<void* (*)(void*)>(ent->vtbl10[0x58 / 8])(&ent->vtbl10);
    if (!model)
        return false;
    void* sys = g_pModel_14d413e20;
    u8* hdr = reinterpret_cast<u8* (*)(void*, void*)>((*reinterpret_cast<void***>(sys))[0xf8 / 8])(sys, model);
    if (!hdr)
        return false;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xb0);
    for (s32 i = 0; i < count; ++i)
    {
        u8* set = hdr + *reinterpret_cast<s32*>(hdr + 0xb4) + static_cast<s64>(i) * 0xc;
        if (*reinterpret_cast<s32*>(set + 4) > idx)
        {
            u8* box = set + 8 + *reinterpret_cast<s32*>(set + 8) + static_cast<s64>(idx) * 0x2c;
            if (box[0x1c] & 2)
                return true;
        }
    }
    return false;
}

static FORCEINLINE u8* AsPlayerHelper(EntObj* ent)
{
    if (!ent)
        return nullptr;
    return ent->vtbl->AsPlayer(ent);
}

static FORCEINLINE bool ParseIgnore(SQVM* vm, SQVal* slot, void** out)
{
    if (slot->type == 0x01000001u)
        return true;
    SQVal tmp = *slot;
    void* ent = sub_141056980(vm, &tmp, &g_SQType_141f30cf0);
    if (!ent)
        return false;
    *out = ent;
    return true;
}

} // namespace AgW6kTraceHitboxLtcg

using namespace AgW6kTraceHitboxLtcg;

extern "C" {

// @decomp va=0x1407b0760 symbol=sub_1407b0760 status=cleaned name=sub_1407b0760 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407b0760(SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    EntObj* ent = static_cast<EntObj*>(sub_141056980(vm, &arg1, &g_SQType_141f30cf0));
    u8* player = AsPlayerHelper(ent);
    void* sysA = g_pSysA_14d40b3b0;
    reinterpret_cast<void (*)(void*, const char*)>((*reinterpret_cast<void***>(sysA))[0x338 / 8])(sysA, "UI_Menu_Accept");
    void* sysB = g_pSysB_14d415040;
    reinterpret_cast<void (*)(void*, void*)>((*reinterpret_cast<void***>(sysB))[0x5e8 / 8])(sysB, *reinterpret_cast<void**>(player + 0x2220));
    return Finish(vm, 0);
}

// @decomp va=0x1408f92a0 symbol=sub_1408f92a0 status=cleaned name=sub_1408f92a0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f92a0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    Ent58* ent = static_cast<Ent58*>(sub_141056980(vm, &arg1, &g_SQType_141f30cf0));
    PushBool_141061cd0(vm, HasHitboxFlag(ent, idx));
    return Finish(vm, 1);
}

// @decomp va=0x1408b7b30 symbol=sub_1408b7b30 status=cleaned name=sub_1408b7b30 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408b7b30(SQVM* vm, s32 traceType, s32 extraFlag)
{
    SQVal* base = vm->stackBase;
    s32 nargs = vm->top - vm->topBase;
    const Vec3* start = SQGetOptVec(&base[1]);
    const Vec3* end = SQGetOptVec(&base[2]);
    void* ignore = nullptr;
    if (nargs >= 4 && !ParseIgnore(vm, &base[3], &ignore))
    {
        Warning_1408ddb70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
    s32 mask = 0x2400b;
    if (nargs >= 5)
        mask = SQGetOptInt(&vm->stackBase[4], mask);
    s32 colGroup = 0;
    if (nargs >= 6)
        colGroup = SQGetOptInt(&vm->stackBase[5], colGroup);
    s32* out = GetOut_1408b7a60(vm);
    *out = TraceRay_1408ad8d0(traceType, start, end, ignore, mask, colGroup, extraFlag, 0);
    return 1;
}

// @decomp va=0x1408b7c90 symbol=sub_1408b7c90 status=cleaned name=sub_1408b7c90 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408b7c90(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 nargs = vm->top - vm->topBase;
    const Vec3* start = SQGetOptVec(&base[1]);
    const Vec3* end = SQGetOptVec(&base[2]);
    const Vec3* mins = SQGetOptVec(&base[3]);
    const Vec3* maxs = SQGetOptVec(&base[4]);
    void* ignore = nullptr;
    if (nargs >= 4 && !ParseIgnore(vm, &base[5], &ignore))
    {
        Warning_1408ddb70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
    s32 mask = 0x2400b;
    if (nargs >= 7)
        mask = SQGetOptInt(&vm->stackBase[4], mask);
    s32 colGroup = 0;
    if (nargs >= 8)
        colGroup = SQGetOptInt(&vm->stackBase[5], colGroup);
    s32* out = GetOut_1408b7a60(vm);
    *out = TraceHull_1408ad720(0x17, start, end, mins, maxs, mask, ignore, colGroup, 0, 3);
    return 1;
}

} // extern "C"
