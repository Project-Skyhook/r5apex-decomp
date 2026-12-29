// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// game/shared: weapon owner active charge check.
#include "tier0/platform.h"
#include <intrin.h>

namespace WcHandlesFpW3L {

struct SvEntInfo {
    u8* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(SvEntInfo) == 0x30, "SvEntInfo size");

extern "C" extern SvEntInfo g_svEntList_14241f1a8_w3lfp[];

static FORCEINLINE u8* ResolveSvHandleCheck(u32 handle) {
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu) {
        SvEntInfo& e = g_svEntList_14241f1a8_w3lfp[static_cast<u16>(handle)];
        if (e.m_serialNumber == (handle >> 16)) {
            return e.m_pEntity;
        }
    }
    return nullptr;
}

} // namespace WcHandlesFpW3L

using namespace WcHandlesFpW3L;

// @decomp va=0x14101cf60 size=90 status=cleaned symbol=Weapon_OwnerHasActiveCharge_w3l
extern "C" DECOMP_NOINLINE bool Weapon_OwnerHasActiveCharge_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && *reinterpret_cast<float*>(owner + 0x15e8) != 0.0f) {
        return *reinterpret_cast<float*>(owner + 0x15e4) > -1.0f;
    }
    return false;
}
