// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from miles_audio_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine codecs/miles: SpinOff mode wrappers and argument-swapping forwarding wrapper.

namespace
{
struct SQSlot_SO
{
    u32 type;
    u32 pad04;
    union
    {
        s32 intVal;
        f32 fltVal;
        u64 rawVal;
    };
};

struct VM
{
    u8 pad00[0x58];
    SQSlot_SO* base; // +0x58
};

static DECOMP_NOINLINE int SpinOffImpl_14104C6B0(VM* vm, float delay, int mode, int flags, void* deadArg)
{
    volatile int acc = mode + flags;
    volatile float d = delay;
    (void)vm;
    (void)deadArg;
    return acc + (d > 0.0f ? 1 : 0);
}

static DECOMP_NOINLINE void ForwardImpl_140B26A80(
    void* a1, void* a2, void* a3, u32 a4,
    void* a5, void* deadArg6, void* a7, u32 a8)
{
    volatile u64 acc = reinterpret_cast<u64>(a1) + reinterpret_cast<u64>(a2) + reinterpret_cast<u64>(a3)
        + a4 + reinterpret_cast<u64>(a5) + reinterpret_cast<u64>(a7) + a8;
    (void)acc;
    (void)deadArg6;
}

extern "C" int SpinOff_Error_141048F20(VM* vm, const char* msg);
}

extern "C" __declspec(dllexport) int KeepSpinOff_14104C6B0(VM* vm, float delay, int mode, int flags, void* deadArg)
{
    return SpinOffImpl_14104C6B0(vm, delay, mode, flags, deadArg);
}

extern "C" __declspec(dllexport) void KeepForward_140B26A80(
    void* a1, void* a2, void* a3, u32 a4,
    void* a5, void* deadArg6, void* a7, u32 a8)
{
    ForwardImpl_140B26A80(a1, a2, a3, a4, a5, deadArg6, a7, a8);
}

// Forwards arguments into 0x140b26a80 with parameters 4 and 5 swapped.
// @decomp va=0x141053c70 symbol=SQForward_141053C70 status=cleaned name=sub_141053c70 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQForward_141053C70(
    void* a1, void* a2, void* a3, void* a4,
    u32 a5, void* a6, void* a7, u32 a8)
{
    ForwardImpl_140B26A80(a1, a2, a3, a5, a4, a6, a7, a8);
}

// Starts a spin-off task with default delay (mode 2, flags 0).
// @decomp va=0x14104cc80 symbol=Miles_SpinOffMode0_14104CC80 status=cleaned name=sub_14104cc80 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SpinOffMode0_14104CC80(VM* vm)
{
    return SpinOffImpl_14104C6B0(vm, 0.0f, 2, 0, nullptr);
}

// Starts a spin-off task with default delay (mode 2, flags 1).
// @decomp va=0x14104cca0 symbol=Miles_SpinOffMode1_14104CCA0 status=cleaned name=sub_14104cca0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SpinOffMode1_14104CCA0(VM* vm)
{
    return SpinOffImpl_14104C6B0(vm, 0.0f, 2, 1, nullptr);
}

// Starts a spin-off task with default delay (mode 2, flags 2).
// @decomp va=0x14104ccc0 symbol=Miles_SpinOffMode2_14104CCC0 status=cleaned name=sub_14104ccc0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SpinOffMode2_14104CCC0(VM* vm)
{
    return SpinOffImpl_14104C6B0(vm, 0.0f, 2, 2, nullptr);
}

// Starts a delayed spin-off task after verifying that argument 1 is numeric.
// @decomp va=0x14104cce0 symbol=Miles_SpinOffDelayed_14104CCE0 status=cleaned name=sub_14104cce0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SpinOffDelayed_14104CCE0(VM* vm)
{
    SQSlot_SO* arg = &vm->base[1];
    u32 t = arg->type;
    if (t & 0x04000000u)
    {
        float delay = (t == 0x5000002u) ? static_cast<float>(arg->intVal) : arg->fltVal;
        return SpinOffImpl_14104C6B0(vm, delay, 3, 0, nullptr);
    }
    return SpinOff_Error_141048F20(vm, "SpinOffDelayed: first argument must be a float");
}
} // namespace ag_u0

// --- Merged from miles_audio_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Squirrel vector math bindings (angles/vectors conversions).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

#pragma pack(push, 4)
struct SQVal4
{
    u32 type;
    union
    {
        Vec3 vec;
        struct
        {
            u32   pad_04;
            void* ref;
        };
    };
};
#pragma pack(pop)
static_assert(sizeof(SQVal4) == 0x10, "SQVal4 size");

struct SQVM
{
    u8      pad_00[0x58];
    SQVal4* stackBase; // +0x58
    u8      pad_60[0x18];
    u32     top;       // +0x78
    u8      pad_7c[0x0c];
    SQVal4* stack;     // +0x88
};

extern "C"
{
    void Miles_RaiseError_1410651E0(SQVM* vm, const char* msg);
}

static DECOMP_NOINLINE void VectorAngles_42c5d0(const Vec3* in, Vec3* out)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static DECOMP_NOINLINE void AngleVectors_14042C150(const Vec3* in, Vec3* out)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static DECOMP_NOINLINE void AngleVectors_14042C3A0(const Vec3* in, Vec3* fwd, Vec3* right, Vec3* up)
{
    if (fwd) { fwd->x = in->x; fwd->y = in->y; fwd->z = in->z; }
    if (right) { right->x = in->y; right->y = in->z; right->z = in->x; }
    if (up) { up->x = in->z; up->y = in->x; up->z = in->y; }
}

static FORCEINLINE bool ReadVecArg(const SQVM* vm, Vec3& out)
{
    const SQVal4* base = vm->stackBase;
    if (base[0].type == 0x40000u)
    {
        out.x = base[0].vec.x;
        out.y = base[0].vec.y;
        out.z = base[0].vec.z;
        return true;
    }
    if (base[1].type == 0x40000u)
    {
        out.x = base[1].vec.x;
        out.y = base[1].vec.y;
        out.z = base[1].vec.z;
        return true;
    }
    return false;
}

static FORCEINLINE s32 PushVec(SQVM* vm, const Vec3& v)
{
    SQVal4 val;
    val.type = 0x40000u;
    val.vec.x = v.x;
    val.vec.y = v.y;
    val.vec.z = v.z;
    u32 t = vm->top;
    vm->top = t + 1;
    SQVal4* dst = &vm->stack[t];
    if (dst->type & 0x8000000u)
    {
        u8* ref = static_cast<u8*>(dst->ref);
        *dst = val;
        if (--*reinterpret_cast<u32*>(ref + 8) == 0)
        {
            void** vtbl = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void (*)(void*)>(vtbl[1])(ref);
        }
    }
    else
    {
        *dst = val;
    }
    return 1;
}
} // namespace

extern "C" __declspec(dllexport) void _ag_w5i_keep_vec_math(const Vec3* in, Vec3* a, Vec3* b, Vec3* c)
{
    VectorAngles_42c5d0(in, a);
    AngleVectors_14042C150(in, b);
    AngleVectors_14042C3A0(in, a, b, c);
}

// @decomp va=0x141053640 size=248 symbol=SQ_VecToAngles_141053640 status=cleaned name=sub_141053640 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_VecToAngles_141053640(SQVM* vm)
{
    Vec3 in, out;
    if (!ReadVecArg(vm, in))
    {
        Miles_RaiseError_1410651E0(vm, "argument must be a vector");
        return -1;
    }
    VectorAngles_42c5d0(&in, &out);
    return PushVec(vm, out);
}

// @decomp va=0x141053740 size=248 symbol=SQ_AnglesToForward_141053740 status=cleaned name=sub_141053740 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_AnglesToForward_141053740(SQVM* vm)
{
    Vec3 in, out;
    if (!ReadVecArg(vm, in))
    {
        Miles_RaiseError_1410651E0(vm, "argument must be a vector");
        return -1;
    }
    AngleVectors_14042C150(&in, &out);
    return PushVec(vm, out);
}

// @decomp va=0x141053840 size=253 symbol=SQ_AnglesToRight_141053840 status=cleaned name=sub_141053840 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_AnglesToRight_141053840(SQVM* vm)
{
    Vec3 in, out;
    if (!ReadVecArg(vm, in))
    {
        Miles_RaiseError_1410651E0(vm, "argument must be a vector");
        return -1;
    }
    AngleVectors_14042C3A0(&in, nullptr, &out, nullptr);
    return PushVec(vm, out);
}

// @decomp va=0x141053940 size=253 symbol=SQ_AnglesToUp_141053940 status=cleaned name=sub_141053940 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_AnglesToUp_141053940(SQVM* vm)
{
    Vec3 in, out;
    if (!ReadVecArg(vm, in))
    {
        Miles_RaiseError_1410651E0(vm, "argument must be a vector");
        return -1;
    }
    AngleVectors_14042C3A0(&in, nullptr, nullptr, &out);
    return PushVec(vm, out);
}
} // namespace ag_u1
