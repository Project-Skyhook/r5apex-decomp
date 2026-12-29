// @decomp-flags /d2SSAOptimizer-
// Small combat/physics helper with non-SSA loop scheduling.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct Node_a8d2c0_w3d {
    u8 pad00[0x20];
    s32 m_x00;
    u8 pad24[0x0c];
    u32 m_flags;
};

// @decomp va=0x140a8d2c0 size=98 status=cleaned symbol=Phys_sub_a8d2c0_w3d
extern "C" DECOMP_NOINLINE void Phys_sub_a8d2c0_w3d(
    Node_a8d2c0_w3d* self, void* a, void* b, s32 count)
{
    u32 baseFlags = self->m_flags & ~2u;
    self->m_flags = baseFlags;
    void* pA = a ? a : b;
    void* pB = a ? b : nullptr;
    u32 elemFlags = a ? baseFlags : (baseFlags | 2u);
    if (count > 0) {
        u8* cur = reinterpret_cast<u8*>(self) + 0x20;
        for (s32 i = 0; i < count; ++i) {
            *reinterpret_cast<u32*>(cur + 0x10) = elemFlags;
            *reinterpret_cast<s32*>(cur) = 0;
            *reinterpret_cast<void**>(cur + 0x20) = pA;
            *reinterpret_cast<void**>(cur + 0x38) = pB;
            cur += 0x150;
        }
    }
}
