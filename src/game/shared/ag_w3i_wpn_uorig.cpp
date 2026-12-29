// @decomp-flags /fp:precise
// Weapons and combat origin-refresh helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnUOrigW3I {

extern "C" {
void __fastcall UpdateOrigin_140D00790_w3iuo(u8* self);
void __fastcall SyncState_140BCE560_w3iuo(u8* self);
}

static __forceinline void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3iuo(self);
    }
}

} // namespace WpnUOrigW3I

using namespace WpnUOrigW3I;

// @decomp va=0x140faa670 size=91 status=cleaned symbol=Shared_SyncSavedOrigin_w3i
extern "C" DECOMP_NOINLINE void Shared_SyncSavedOrigin_w3i(u8* self) {
    if (self[0x23e6] != 0) {
        return;
    }
    EnsureOrigin(self);
    *reinterpret_cast<u32*>(self + 0x23f4) = *reinterpret_cast<u32*>(self + 0x450);
    *reinterpret_cast<u32*>(self + 0x23f8) = *reinterpret_cast<u32*>(self + 0x454);
    *reinterpret_cast<u32*>(self + 0x23fc) = *reinterpret_cast<u32*>(self + 0x458);
    SyncState_140BCE560_w3iuo(self);
}

// @decomp va=0x140faa6d0 size=144 status=cleaned symbol=Entity_MovedBeyondThreshold_w3i
extern "C" DECOMP_NOINLINE u8 Entity_MovedBeyondThreshold_w3i(u8* self) {
    if (*reinterpret_cast<float*>(self + 0x1204) > 0.0f) {
        EnsureOrigin(self);
        float r = *reinterpret_cast<float*>(self + 0x1204);
        float dx = *reinterpret_cast<float*>(self + 0x450) - *reinterpret_cast<float*>(self + 0x238c);
        float dy = *reinterpret_cast<float*>(self + 0x454) - *reinterpret_cast<float*>(self + 0x2390);
        float dz = *reinterpret_cast<float*>(self + 0x458) - *reinterpret_cast<float*>(self + 0x2394);
        if ((dy * dy + dx * dx + dz * dz) > (r * r)) {
            return 1;
        }
    }
    return 0;
}
