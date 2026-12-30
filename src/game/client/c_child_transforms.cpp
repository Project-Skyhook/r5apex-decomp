#include "mathlib/vmatrix.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Entity
{
    u8 pad00[8];
    u32 handle;
    u8 pad0C[0x394 - 0xc];
    u32 flags;
    u8 pad398[0x7ec - 0x398];
    int mode, count;
    u8 pad7F4[0x80c - 0x7f4];
    u32 child, sibling;
    u8 pad814[0x870 - 0x814];
    matrix3x4_t transform;
    u8 pad8A0[0x9c0 - 0x8a0];
    int depth;
};
struct Slot { Entity* entity; u32 serial; u8 pad0C[20]; };
struct ChildTransforms
{
    Entity* parent;
    int count;
    u32 handles[16];
    u32 reserved;
    matrix3x4_t transforms[16];
};
extern "C" Slot g_Entities_141F33F58[];
extern "C" void UpdateAbsPosition_14061F810(Entity*);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    const auto& slot = g_Entities_141F33F58[static_cast<u16>(handle)];
    Entity* result = slot.serial == (handle >> 16) ? slot.entity : nullptr;
    _ReadWriteBarrier();
    return result;
}
}

// @decomp va=0x14084efb0 symbol=CaptureChildTransforms_14084EFB0 status=cleaned name=CaptureChildTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE ChildTransforms* CaptureChildTransforms_14084EFB0(ChildTransforms* self, Entity* parent)
{
    for (int i = 0; i < 16; ++i)
        self->handles[i] = 0xffffffffu;
    ++parent->depth;
    self->parent = parent;
    if (parent->depth <= 1)
    {
        self->count = 0;
        for (Entity* child = Resolve(parent->child); child; child = Resolve(child->sibling))
        {
            if ((static_cast<u8>(child->flags >> 7) & 1) && (child->mode == 1 || child->count > 0))
            {
                const int index = self->count;
                if (index >= 16)
                {
                    ++self->count;
                    continue;
                }
                else
                {
                    self->handles[index] = child->handle;
                    UpdateAbsPosition_14061F810(child);
                    auto& dst = self->transforms[self->count];
                    const auto& src = child->transform;
                    _mm_storeu_ps(dst.m_flMatVal[0], _mm_loadu_ps(src.m_flMatVal[0]));
                    _mm_storeu_ps(dst.m_flMatVal[1], _mm_loadu_ps(src.m_flMatVal[1]));
                    _mm_storeu_ps(dst.m_flMatVal[2], _mm_loadu_ps(src.m_flMatVal[2]));
                }
                ++self->count;
            }
        }
    }
    return self;
}
