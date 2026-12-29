// @decomp-ltcg
// Source Engine codecs/miles: SpinOff mode wrappers and argument-swapping forwarding wrapper.
#include "tier0/platform.h"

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
