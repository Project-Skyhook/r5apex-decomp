// @decomp-flags /fp:strict
// Vortex sphere target position helper.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnVortexW3I {

struct Vec3 {
    float x, y, z;
};

struct EntSlot48 {
    u8* ent;
    u32 serial;
    u8 pad0c[0x24];
};

extern "C" {
extern EntSlot48 g_EntList48_14241F1A8_w3ivx[];
void __fastcall UpdateOrigin_140D00790_w3ivx(u8* self);
}

static __forceinline void EnsureOrigin(u8* self) {
    if ((static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 0xb)) & 1) {
        UpdateOrigin_140D00790_w3ivx(self);
    }
}

static __forceinline u8* LookupEnt48(u32 h) {
    if (h != 0xffffffffu) {
        u64 idx = static_cast<u16>(h);
        EntSlot48* list = g_EntList48_14241F1A8_w3ivx;
        if (list[idx].serial == (h >> 16)) {
            return list[idx].ent;
        }
    }
    return nullptr;
}

} // namespace WpnVortexW3I

using namespace WpnVortexW3I;

// @decomp va=0x140fc1840 size=198 status=cleaned symbol=Vortex_GetTargetPos_w3i
extern "C" DECOMP_NOINLINE Vec3* Vortex_GetTargetPos_w3i(u8* self, Vec3* out) {
    u8* a = LookupEnt48(*reinterpret_cast<u32*>(self + 0x3a0));
    u8* b = LookupEnt48(*reinterpret_cast<u32*>(self + 0x310));
    if (a && b) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void (__fastcall*)(void*, Vec3*)>(vt[0x4b8 / 8])(a, out);
        return out;
    }
    EnsureOrigin(self);
    float y = *reinterpret_cast<float*>(self + 0x460);
    out->y = y;
    out->x = 0.0f;
    out->z = 0.0f;
    return out;
}
