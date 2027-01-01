#include "mathlib/vmatrix.h"
#include <intrin.h>

namespace
{
struct Entity
{
    u8 pad00[8];
    u32 handle;
    u8 pad0C[0xd8 - 0xc];
    u32 flags;
    u8 padDC[0x230 - 0xdc];
    u32 transformFlags;
    u8 pad234[0x2f8 - 0x234];
    int mode, count;
    u8 pad300[0x314 - 0x300];
    u32 child, sibling;
    u8 pad31C[0x400 - 0x31c];
    matrix3x4_t transform;
    u8 pad430[0xad4 - 0x430];
    int depth;
};
struct Slot { Entity* entity; u32 serial; u8 pad0C[36]; };
struct ChildTransforms
{
    Entity* parent;
    u32 handles[8];
    int count;
    u32 reserved;
    matrix3x4_t transforms[8];
};
extern "C" Slot g_Entities_14241F1A8[];
extern "C" void UpdateAbsTransform_140D00790(Entity*);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    const auto& slot = g_Entities_14241F1A8[static_cast<u16>(handle)];
    Entity* result = slot.serial == (handle >> 16) ? slot.entity : nullptr;
    _ReadWriteBarrier();
    return result;
}
}

// @decomp va=0x140bcf270 symbol=CaptureServerChildTransforms_140BCF270 status=cleaned name=CaptureServerChildTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE ChildTransforms* CaptureServerChildTransforms_140BCF270(ChildTransforms* self, Entity* parent)
{
    for (int i = 0; i < 8; ++i)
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
                if (index >= 8)
                {
                    ++self->count;
                    continue;
                }
                else
                {
                    self->handles[index] = child->handle;
                    if (static_cast<u8>(child->transformFlags >> 11) & 1)
                        UpdateAbsTransform_140D00790(child);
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
