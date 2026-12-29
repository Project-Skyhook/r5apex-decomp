// @decomp-ltcg
// Physics solver dispatch helper (dead stack arg5 eliminated under LTCG).
#include "tier0/platform.h"

namespace PhysSolverW3J {

static volatile u64 g_sink_w3jsl = 0;

static DECOMP_NOINLINE void Solver1_140AAD0F0_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 1;
}
static DECOMP_NOINLINE void Solver2_140AAD720_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 2;
}
static DECOMP_NOINLINE void Solver3_140AADFC0_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 3;
}
static DECOMP_NOINLINE void Solver4_140AAE570_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 4;
}

extern "C" {
extern u8* g_ModePtr_w3jsl;
void __fastcall Solver0_140AAAF20_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 d, u32 e);
}

} // namespace PhysSolverW3J

using namespace PhysSolverW3J;

extern "C" __declspec(dllexport) void Keep_PhysSolver_w3j(u8* s, u32 a, u32 b, u32 c, u32 d, u32 e) {
    Solver1_140AAD0F0_w3jsl(s, a, b, c, d, e);
    Solver2_140AAD720_w3jsl(s, a, b, c, d, e);
    Solver3_140AADFC0_w3jsl(s, a, b, c, d, e);
    Solver4_140AAE570_w3jsl(s, a, b, c, d, e);
}

// @decomp va=0x140aaaea0 size=115 status=cleaned symbol=Phys_DispatchSolver_w3j
extern "C" DECOMP_NOINLINE void Phys_DispatchSolver_w3j(u8* self, u32 a, u32 b, u32 c, u32 d, u32 e) {
    if (*reinterpret_cast<s32*>(g_ModePtr_w3jsl + 0x6c) != 2 &&
        self[0x74] == 0 &&
        *reinterpret_cast<s32*>(self + 0x70) == 0) {
        Solver0_140AAAF20_w3jsl(self, a, b, c, d, e);
        return;
    }
    if (*reinterpret_cast<s32*>(self + 0x70) == 3) {
        if (self[0x11c]) {
            Solver1_140AAD0F0_w3jsl(self, a, b, c, d, e);
        } else {
            Solver2_140AAD720_w3jsl(self, a, b, c, d, e);
        }
    } else {
        if (self[0x11c]) {
            Solver3_140AADFC0_w3jsl(self, a, b, c, d, e);
        } else {
            Solver4_140AAE570_w3jsl(self, a, b, c, d, e);
        }
    }
}
