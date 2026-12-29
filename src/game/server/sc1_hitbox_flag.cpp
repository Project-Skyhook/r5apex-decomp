// @decomp-ltcg
#include "tier0/platform.h"

namespace SvHitboxFlagSq
{
struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};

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

struct EntModelIdx
{
    u8 pad[0xde];
    s16 modelIndex;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM*, SQVal* val, void* typeDesc)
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
    extern u8 g_SQType_1423A29D0;
    extern void* g_pModel_14D4EC360;
    void __fastcall PushBool_141061CD0(SQVM*, u32);
    void __fastcall sub_141055B50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_sv_hitbox_140c85e10(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool HasHitboxFlag(EntModelIdx* ent, s32 idx)
{
    s32 modelIdx = ent->modelIndex;
    void* sys1 = g_pModel_14D4EC360;
    void* model = reinterpret_cast<void* (*)(void*, s32)>((*reinterpret_cast<void***>(sys1))[0x08 / 8])(sys1, modelIdx);
    if (!model)
        return false;
    void* sys = g_pModel_14D4EC360;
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
} // namespace SvHitboxFlagSq

using namespace SvHitboxFlagSq;

// @decomp va=0x140c85e10 symbol=SQ_HasHitboxFlag_140C85E10 status=cleaned name=sub_140c85e10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_HasHitboxFlag_140C85E10(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    EntModelIdx* ent = static_cast<EntModelIdx*>(sub_141056980(vm, &arg1, &g_SQType_1423A29D0));
    PushBool_141061CD0(vm, HasHitboxFlag(ent, idx));
    return Finish(vm, 1);
}
