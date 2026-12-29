// @decomp-ltcg
// Source Engine particles: particle body step wrapper (LTCG callee preserves volatile regs).
#include "tier0/platform.h"

namespace AgW4nPartStepLtcg
{
static volatile u64 g_sink_w4nstep = 0;

static DECOMP_NOINLINE void StepCallee_140AA6540(u8* body)
{
    u64 v = reinterpret_cast<u64>(body);
    volatile u64 a = v ^ 1;
    volatile u64 b = v ^ 2;
    volatile u64 c = v ^ 3;
    volatile u64 d = v ^ 4;
    volatile u64 e = v ^ 5;
    volatile u64 f = v ^ 6;
    u64 r8v = a + b + 11;
    u64 r9v = c + d + 13;
    u64 r10v = e + f + 17;
    g_sink_w4nstep += (r8v ^ r9v) + r10v + (a * 3) + (b * 5) + (c * 7) + (d * 11) + (e * 13) + (f * 17);
}

extern "C" extern u8* g_PhysCtx_14172C018;
} // namespace AgW4nPartStepLtcg

using namespace AgW4nPartStepLtcg;

extern "C" __declspec(dllexport) void Keep_PartStep_w4n(u8* a)
{
    StepCallee_140AA6540(a);
}

// @decomp va=0x140f6e6d0 size=79 status=cleaned symbol=Particle_StepBody_140F6E6D0 name=sub_140f6e6d0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_StepBody_140F6E6D0(u8* body)
{
    u32 flags = *reinterpret_cast<u32*>(body + 0x40);
    if ((flags & 4) == 0)
        return;
    u8* world = *reinterpret_cast<u8**>(body);
    if (world == *reinterpret_cast<u8**>(g_PhysCtx_14172C018 + 0x10))
        return;
    if (*reinterpret_cast<s32*>(world + 0x40) >= 0x258)
        return;
    if ((flags & 0x20) != 0)
        return;
    ++*reinterpret_cast<s32*>(world + 0x48);
    StepCallee_140AA6540(body);
    u8* w2 = *reinterpret_cast<u8**>(body);
    --*reinterpret_cast<s32*>(w2 + 0x48);
    *reinterpret_cast<float*>(body + 0xec) = 1.0f;
}
