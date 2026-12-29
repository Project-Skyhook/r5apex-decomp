// @decomp-ltcg
// Physics body step and position-sync helpers (LTCG callees preserve volatile regs).
#include "tier0/platform.h"

namespace PhysOdeW3J {

struct Vec3 {
    float x, y, z;
};

static volatile u64 g_sink_w3jpo = 0;

static DECOMP_NOINLINE void PhysCall_140AA6540_w3jpo(u8* body) {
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
    g_sink_w3jpo += (r8v ^ r9v) + r10v + (a * 3) + (b * 5) + (c * 7) + (d * 11) + (e * 13) + (f * 17);
}

static DECOMP_NOINLINE Vec3* CalcPos_140A885C0_w3jpo(Vec3* out, u8* body, const Vec3* arg) {
    u64 b = reinterpret_cast<u64>(body);
    volatile u64 r8v = b ^ 3;
    u64 r9v = (b ^ 7) + r8v;
    g_sink_w3jpo += (r9v ^ (b >> 2)) + r8v + (b * 3);
    out->x = arg->x + static_cast<float>(b & 1);
    out->y = arg->y;
    out->z = arg->z;
    return out;
}

extern "C" {
extern u8* g_PhysCtx_w3jpo;
void __fastcall SyncBody_140AA6020_w3jpo(u8* body, float x, float y, float z, u8 flag0, u8 flag1);
}

} // namespace PhysOdeW3J

using namespace PhysOdeW3J;

extern "C" __declspec(dllexport) void Keep_PhysOde_w3j(u8* a, Vec3* o, const Vec3* c) {
    PhysCall_140AA6540_w3jpo(a);
    CalcPos_140A885C0_w3jpo(o, a, c);
}

// @decomp va=0x140aa6650 size=79 status=cleaned symbol=Phys_StepBody_w3j
extern "C" DECOMP_NOINLINE void Phys_StepBody_w3j(u8* body) {
    u32 flags = *reinterpret_cast<u32*>(body + 0x40);
    if ((flags & 4) == 0) {
        return;
    }
    u8* world = *reinterpret_cast<u8**>(body);
    if (world == *reinterpret_cast<u8**>(g_PhysCtx_w3jpo + 0x10)) {
        return;
    }
    if (*reinterpret_cast<s32*>(world + 0x40) >= 0x258) {
        return;
    }
    if ((flags & 0x20) != 0) {
        return;
    }
    ++*reinterpret_cast<s32*>(world + 0x48);
    PhysCall_140AA6540_w3jpo(body);
    u8* w2 = *reinterpret_cast<u8**>(body);
    --*reinterpret_cast<s32*>(w2 + 0x48);
    *reinterpret_cast<float*>(body + 0xec) = 1.0f;
}

// @decomp va=0x140a88850 size=92 status=cleaned symbol=Phys_SetPosNoWake_w3j
extern "C" DECOMP_NOINLINE void Phys_SetPosNoWake_w3j(u8* self, const Vec3* pos) {
    u8* body = *reinterpret_cast<u8**>(self + 0x08);
    Vec3 tmp;
    CalcPos_140A885C0_w3jpo(&tmp, body, pos);
    *reinterpret_cast<float*>(body + 0xb0) = tmp.x;
    *reinterpret_cast<float*>(body + 0xb4) = tmp.y;
    *reinterpret_cast<float*>(body + 0xb8) = tmp.z;
    SyncBody_140AA6020_w3jpo(body, tmp.x, tmp.y, tmp.z, 0, 1);
}
