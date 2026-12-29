// Engine core math and state leaf helpers.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;

struct Vec3 {
    float x, y, z;
    __declspec(noinline) Vec3 Add(const Vec3& b) const;
    __declspec(noinline) Vec3 Neg() const;
};

extern "C" {
    extern u8 g_bFlag_14b37bfc0;   // 0x14b37bfc0
    extern u8 g_bState_14b37bfc1;  // 0x14b37bfc1
    extern u32 g_val_1422b6bd0;    // 0x1422b6bd0
}

// @decomp va=0x1401c21e0 size=49 status=cleaned symbol=?Add@Vec3@@QEBA?AU1@AEBU1@@Z
__declspec(noinline) Vec3 Vec3::Add(const Vec3& b) const {
    Vec3 r;
    r.x = x + b.x;
    r.y = y + b.y;
    r.z = z + b.z;
    return r;
}

// @decomp va=0x140229330 size=49 status=cleaned symbol=?Neg@Vec3@@QEBA?AU1@XZ
__declspec(noinline) Vec3 Vec3::Neg() const {
    Vec3 r;
    r.x = -x;
    r.y = -y;
    r.z = -z;
    return r;
}

extern "C" {

// @decomp va=0x140204750 size=35 status=cleaned symbol=sub_140204750
void __fastcall sub_140204750(void* self, bool val) {
    (void)self;
    g_bState_14b37bfc1 = val;
    if (g_bFlag_14b37bfc0) {
        if (!val)
            g_val_1422b6bd0 = 0u;
    }
}

} // extern "C"
