// @decomp-flags /fp:precise
// Weapons and combat server player origin query helper.
#include "tier0/platform.h"

namespace WpnUOrigW3J {

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern Vec3 g_VecZero_1427215060_w3juo;
void __cdecl Warn_1408DDB70_w3juo(const char* fmt, ...);
void __fastcall UpdateOrigin_140D00790_w3juo(u8* self);
}

static FORCEINLINE void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3juo(self);
    }
}

} // namespace WpnUOrigW3J

using namespace WpnUOrigW3J;

// @decomp va=0x141012ee0 size=121 status=cleaned symbol=Wpn_GetPlayerOrigin_w3j
extern "C" DECOMP_NOINLINE Vec3* Wpn_GetPlayerOrigin_w3j(void*, Vec3* out, u8* player) {
    Vec3 res;
    if (player && (*reinterpret_cast<bool (__fastcall**)(void*)>(*reinterpret_cast<u8**>(player) + 0x2e8))(player)) {
        EnsureOrigin(player);
        res = *reinterpret_cast<Vec3*>(player + 0x450);
    } else {
        Warn_1408DDB70_w3juo("No player given");
        res = g_VecZero_1427215060_w3juo;
    }
    *out = res;
    return out;
}
