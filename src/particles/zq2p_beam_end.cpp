// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Beam
{
    byte pad[0x58];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x310 - 0x234];
    unsigned parent;
    byte pad4[0x400 - 0x314];
    float transform[3][4];
    byte pad5[0xba8 - 0x430];
    Vector position;
};
struct EntitySlot
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct EntitySystem
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* table;
};
extern "C" EntitySystem* g_EntitySystem_14D4EC368;
extern "C" EntitySlot g_EntitySlots_14241F1A8[];
extern "C" void UpdateTransform_140D00790(Beam*);
extern "C" void InvertTransform_14042B730(const float (*)[4], float (*)[4]);

static FORCEINLINE void MarkChanged(Beam* self)
{
    const short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_EntitySystem_14D4EC368->table->dirty[index], 0x200);
}
}

// @decomp va=0x140b6e7c0 symbol=SetBeamEndPosition_140B6E7C0 status=cleaned name=SetBeamEndPosition subsys=particles
extern "C" DECOMP_NOINLINE void SetBeamEndPosition_140B6E7C0(Beam* self, const Vector* point)
{
    const unsigned parent = self->parent;
    const unsigned copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(parent));
    if (copy != ~0u)
    {
        const auto& slot = g_EntitySlots_14241F1A8[static_cast<u16>(parent)];
        if (slot.serial == (parent >> 16) && slot.entity)
        {
            if (static_cast<byte>(self->flags >> 11) & 1)
                UpdateTransform_140D00790(self);
            float m[3][4];
            InvertTransform_14042B730(self->transform, m);
            const float term22 = point->z * m[2][2];
            const float term11 = point->y * m[1][1];
            const float term01 = point->y * m[0][1];
            const float term21 = point->y * m[2][1];
            const float x = term01 + point->x * m[0][0] + point->z * m[0][2] + m[0][3];
            const float y = term11 + point->x * m[1][0] + point->z * m[1][2] + m[1][3];
            const float z = point->x * m[2][0] + term21 + term22 + m[2][3];
            if (x != self->position.x || y != self->position.y || z != self->position.z)
            {
                MarkChanged(self);
                self->position.x = x;
                self->position.y = y;
                self->position.z = z;
            }
            return;
        }
    }
    if (point->x != self->position.x || point->y != self->position.y || point->z != self->position.z)
    {
        MarkChanged(self);
        self->position.x = point->x;
        self->position.y = point->y;
        self->position.z = point->z;
    }
}
