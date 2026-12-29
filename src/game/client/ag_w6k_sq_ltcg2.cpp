// @decomp-ltcg
// Client entity LTCG Squirrel binding wrappers.
#include "tier0/platform.h"

namespace AgW6kBatch4bLtcg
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
    bool __fastcall SQ_GetReceiver_1410586e0(SQVM*, void**);
    void __fastcall sub_14087a9b0(void*, void*, s32, s32);
    void __fastcall Error_1408ddb70(const char*, ...);
    void __fastcall GetSurvivalLoot_1408cb560(SQVM*, u8*, Vec3);
    void __fastcall sub_141055b50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_batch4b_ltcg(SQVM* vm, SQVal* v, void* t)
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
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kBatch4bLtcg

using namespace AgW6kBatch4bLtcg;

extern "C" {

// @decomp va=0x1408fce50 symbol=sub_1408fce50 status=cleaned name=sub_1408fce50 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408fce50(SQVM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586e0(vm, &receiver))
        return -1;
    SQVal* base = vm->stackBase;
    s32 b = SQGetInt(&base[3]);
    s32 a = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    sub_14087a9b0(receiver, obj, a, b);
    return Finish(vm, 0);
}

// @decomp va=0x1408efc70 symbol=sub_1408efc70 status=cleaned name=sub_1408efc70 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408efc70(SQVM* vm)
{
    s32 result;
    if (vm->top - vm->topBase != 5)
    {
        Error_1408ddb70("Wrong number of arguments for GetSurvivalLootNearbyPlayer. Needs entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer \n");
        result = -1;
    }
    else
    {
        u8* player;
        {
            SQVal arg = vm->stackBase[1];
            player = arg.type == 0x01000001u ? nullptr :
                static_cast<u8*>(sub_141056980(vm, &arg, &g_SQType_141f30cf0));
        }
        const Vec3* pos = reinterpret_cast<Vec3* (*)(u8*)>((*reinterpret_cast<void***>(player))[0x40 / 8])(player);
        GetSurvivalLoot_1408cb560(vm, player, *pos);
        result = 1;
    }
    return Finish(vm, result);
}

} // extern "C"
