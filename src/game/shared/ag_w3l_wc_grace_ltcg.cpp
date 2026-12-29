// @decomp-ltcg
// game/shared: client weapon switch eligibility check.
#include "tier0/platform.h"

namespace WcGraceW3L {

struct CBaseEntity {
    u8 pad00[0x1344];
    s32 m_state1344;    // 0x1344
    u8 pad1348[0x319];
    u8 m_flag1661;      // 0x1661
    u8 pad1662[0x4a6];
    u8 m_flag1B08;      // 0x1B08
    u8 pad1b09[0x251];
    u8 m_flag1D5A;      // 0x1D5A
    u8 pad1d5b[0xa85];
    s32 m_mode27E0;     // 0x27E0
};

extern "C" {
extern volatile u32 g_sink_w3lg;
extern volatile bool g_bsink_w3lg;
}

static DECOMP_NOINLINE bool ClientWep_IsInGrace_140A25F50_w3lg(CBaseEntity* self) {
    g_sink_w3lg = self->m_state1344;
    return g_bsink_w3lg;
}

static DECOMP_NOINLINE bool ClientWep_IsBusy_140A50760_w3lg(CBaseEntity* self) {
    return self->m_state1344 == 5 || self->m_state1344 == 6 || ClientWep_IsInGrace_140A25F50_w3lg(self) || self->m_flag1661 != 0;
}

} // namespace WcGraceW3L

using namespace WcGraceW3L;

extern "C" __declspec(dllexport) void _keep_w3lg(CBaseEntity* e) {
    ClientWep_IsInGrace_140A25F50_w3lg(e);
    ClientWep_IsBusy_140A50760_w3lg(e);
}

// @decomp va=0x140a3de40 size=104 status=cleaned symbol=ClientWep_CanSwitchTo_w3l
extern "C" DECOMP_NOINLINE bool ClientWep_CanSwitchTo_w3l(CBaseEntity* self, CBaseEntity* other) {
    if (!other) {
        return false;
    }
    s32 mode = self->m_mode27E0;
    if (static_cast<u32>(mode - 1) > 4) {
        return true;
    }
    if (mode == 3) {
        return true;
    }
    if (static_cast<u32>(mode - 4) <= 1) {
        return true;
    }
    if (self->m_flag1B08 && self->m_state1344 == 0x11) {
        return true;
    }
    if (ClientWep_IsBusy_140A50760_w3lg(self) && self->m_flag1D5A) {
        if (static_cast<u32>(other->m_mode27E0 - 4) <= 1) {
            return true;
        }
    }
    return false;
}
