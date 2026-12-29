// @decomp-ltcg
// Squirrel vector math bindings (angles/vectors conversions).
#include "tier0/platform.h"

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
