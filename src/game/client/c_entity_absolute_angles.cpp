// @decomp-flags /fp:precise
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

#include "mathlib/vector.h"
#include "game/shared/attachment_transform.h"

using namespace AttachmentTransform;

extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
namespace
{
struct Entity
{
    u8 reserved[0x58];
    u32 flags;
    u8 reserved5C[0x118 - 0x5c];
    u32 parent;
    u8 reserved11C[0x134 - 0x11c];
    Vector angles;
    u8 reserved140[0xc];
    Vector origin;
    u8 reserved158[0xc];
    Vector local;
    u8 reserved170[0x870 - 0x170];
    Matrix transform;
};
}
extern "C" void UpdateTransform_14061F810(Entity*);
extern "C" void Invalidate_1407D7E40(Entity*, int);
extern "C" Matrix* GetParentTransform_14061F4F0(Entity*, Matrix*);

static FORCEINLINE bool SameAngles(const Vector& a, const Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// @decomp va=0x14061eca0 symbol=SetAbsoluteAngles_14061ECA0 status=cleaned name=SetAbsoluteAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAbsoluteAngles_14061ECA0(Entity* self, const Vector& angles)
{
    UpdateTransform_14061F810(self);
    if (SameAngles(angles, self->angles))
        return;

    Invalidate_1407D7E40(self, 2);
    self->flags &= ~0x800u;
    self->angles.x = angles.x;
    self->angles.y = angles.y;
    self->angles.z = angles.z;
    AngleMatrix_14042CFC0(&angles, &self->transform);
    self->transform.m[0][3] = self->origin.x;
    self->transform.m[1][3] = self->origin.y;
    self->transform.m[2][3] = self->origin.z;

    u8* parent = ResolveClientHandle(self->parent);
    if (parent)
    {
        using GetAngles = const Vector& (*)(u8*);
        const Vector& p = (*reinterpret_cast<GetAngles**>(parent))[9](parent);
        if (SameAngles(p, self->angles))
        {
            self->local.x = 0;
            self->local.y = 0;
            self->local.z = 0;
            return;
        }
        Matrix relative, matrix;
        Inverse_14042B730(*GetParentTransform_14061F4F0(self, &matrix), relative);
        relative.Concat(relative, self->transform);
        MatrixAngles_14042AAA0(&relative, &self->local);
    }
    else
    {
        self->local.x = angles.x;
        self->local.y = angles.y;
        self->local.z = angles.z;
    }
}
