// Weapons and combat leaf helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnLeavesW3I {

struct GlobalStateA {
    u8 pad00[0x6c];
    s32 flag;
};

extern "C" {
extern GlobalStateA* g_pStateA_1423405F8_w3iwlv;
extern void* g_pSysA_14D415040_w3iwlv;
extern u8 g_bFlagA_1423312E8_w3iwlv;
extern u8 g_bFlagB_1423312F8_w3iwlv;
}

} // namespace WpnLeavesW3I

using namespace WpnLeavesW3I;

// @decomp va=0x140a59a00 size=75 status=cleaned symbol=Weapon_CheckSystemActive_w3i
extern "C" DECOMP_NOINLINE u8 Weapon_CheckSystemActive_w3i() {
    if (!g_pStateA_1423405F8_w3iwlv->flag) {
        return 0;
    }
    void** vt = *reinterpret_cast<void***>(g_pSysA_14D415040_w3iwlv);
    if (reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x7e8 / 8])(g_pSysA_14D415040_w3iwlv)) {
        return 1;
    }
    if (!g_bFlagA_1423312E8_w3iwlv) {
        return 0;
    }
    return g_bFlagB_1423312F8_w3iwlv != 0;
}
