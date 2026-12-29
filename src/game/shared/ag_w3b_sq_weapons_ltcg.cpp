// @decomp-ltcg
// Source Engine game/shared: Squirrel native weapon bindings using sq_getentity and sq_cleanup.
#include "tier0/platform.h"

namespace
{
struct SQObject_sq
{
    u32 type;     // +0x00
    u32 pad04;    // +0x04
    union
    {
        s32 iVal; // +0x08
        f32 fVal; // +0x08
        void* pVal;
    };
};

struct SQVM_Sub_sq
{
    u8 pad00[0x4428];
    void* obj4428;
    u8 pad4430[0x08];
    s32 count4438;
};

struct SQVM_sq
{
    u8 pad00[0x58];
    SQObject_sq* stack; // +0x58
    SQVM_Sub_sq* sub;   // +0x60
};

static volatile u64 g_sq_sink;

extern "C" bool sq_getentity_1410586e0(SQVM_sq* vm, void** outEnt);
extern "C" void sq_cleanup_141055b50(void* obj, SQVM_sq* vm);
extern "C" void sq_pushent_1405a90b0(SQVM_sq* vm, void* val);
extern "C" void* Wep_140a41170(void* ent, const char* a1, u8* a2, u8* a3, u8 flag);

static DECOMP_NOINLINE bool Wep_ModOp_140c73a70(SQVM_sq* vm, void* unused_rdx, s32 idx, u8* modData, u8 op)
{
    (void)unused_rdx;
    g_sq_sink = reinterpret_cast<u64>(vm) + static_cast<u64>(idx) + reinterpret_cast<u64>(modData) + op;
    return g_sq_sink != 0;
}

static __forceinline s32 SQ_ExtractInt_sq(const SQObject_sq* obj)
{
    s32 res = -1;
    u32 t = obj->type;
    if ((t & 0x04000000u) != 0)
    {
        if (t == 0x05000004u)
            res = static_cast<s32>(obj->fVal);
        else
            res = obj->iVal;
    }
    return res;
}

static __forceinline s32 SQ_ModOpImpl_sq(SQVM_sq* vm, u8 op)
{
    u8* ent;
    if (!sq_getentity_1410586e0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    s32 ret = -1;
    s32 idx = SQ_ExtractInt_sq(&vm->stack[1]);
    bool ok = Wep_ModOp_140c73a70(vm, nullptr, idx, ent + 0x17e0, op);
    s32 res = ok ? 1 : 0;
    SQVM_Sub_sq* sub = vm->sub;
    if (sub->count4438 != 0)
        sq_cleanup_141055b50(sub->obj4428, vm);
    else
        ret = res;
    return ret;
}
} // namespace

extern "C" __declspec(dllexport) bool KeepWepModOp_140c73a70(SQVM_sq* vm, void* unused_rdx, s32 idx, u8* modData, u8 op)
{
    return Wep_ModOp_140c73a70(vm, unused_rdx, idx, modData, op);
}

// @decomp va=0x140a628e0 symbol=SQ_Wep_140a628e0 status=cleaned name=sub_140a628e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Wep_140a628e0(SQVM_sq* vm)
{
    void* ent;
    if (sq_getentity_1410586e0(vm, &ent))
    {
        u8* s = reinterpret_cast<u8*>(vm->stack);
        const char* a1 = *reinterpret_cast<const char**>(s + 0x18) + 0x40;
        u8 flag = (*reinterpret_cast<s32*>(s + 0x48) != 0) ? 1 : 0;
        void* res = Wep_140a41170(ent, a1, s + 0x24, s + 0x34, flag);
        sq_pushent_1405a90b0(vm, res);
        if (vm->sub->count4438 == 0)
            return 1;
        sq_cleanup_141055b50(vm->sub->obj4428, vm);
    }
    return -1;
}

// @decomp va=0x141021270 symbol=SQ_WepModOp_1 status=cleaned name=sub_141021270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_1(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 1); }

// @decomp va=0x141021370 symbol=SQ_WepModOp_2 status=cleaned name=sub_141021370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_2(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 2); }

// @decomp va=0x141021420 symbol=SQ_WepModOp_3 status=cleaned name=sub_141021420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_3(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 3); }

// @decomp va=0x1410214d0 symbol=SQ_WepModOp_6 status=cleaned name=sub_1410214d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_6(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 6); }

// @decomp va=0x141021580 symbol=SQ_WepModOp_4 status=cleaned name=sub_141021580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_4(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 4); }

// @decomp va=0x141021630 symbol=SQ_WepModOp_5 status=cleaned name=sub_141021630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_5(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 5); }
