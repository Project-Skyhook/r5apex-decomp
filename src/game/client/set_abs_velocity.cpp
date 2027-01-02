// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"
#include "mathlib/vmatrix.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x2a0 / 8];
        bool (*AttachmentVelocity)(Entity*, int, Vector*, Vector*);
        bool (*BoneVelocity)(Entity*, int, Vector*, Vector*);
    }* methods;
    byte pad0[0x58 - 8];
    u32 flags;
    byte pad1[0x118 - 0x5c];
    u32 parent;
    byte pad2[0x140 - 0x11c];
    Vector absolute;
    byte pad3[0x41c - 0x14c];
    Vector local;
    byte pad4[0x7ec - 0x428];
    int parentType, attachment, bone;
};
extern "C" void Invalidate_1407D7E40(Entity*, int);
extern "C" void UpdateVelocity_140620060(Entity*);
extern "C" const matrix3x4_t* ParentTransform_14061F4F0(Entity*, matrix3x4_t*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const int index = handle == ~0u ? 65535 : int(handle & 65535u);
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[index];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}
}

// @decomp va=0x14061ef30 symbol=SetAbsVelocity_14061EF30 status=cleaned name=SetAbsVelocity subsys=client_entities
extern "C" void SetAbsVelocity_14061EF30(Entity* self, const Vector& velocity)
{
    if (velocity.x == self->absolute.x && velocity.y == self->absolute.y && velocity.z == self->absolute.z)
        return;
    Invalidate_1407D7E40(self, 4);
    self->flags &= ~0x1000u;
    self->absolute.x = velocity.x;
    self->absolute.y = velocity.y;
    self->absolute.z = velocity.z;
    Entity* parent = Resolve(self->parent);
    if (parent)
    {
        UpdateVelocity_140620060(parent);
        float x = velocity.x - parent->absolute.x;
        float y = velocity.y - parent->absolute.y;
        float z = velocity.z - parent->absolute.z;
        if (self->parentType == 1 || self->attachment > 0)
        {
            // Updating parent velocity preserves the validated move-parent link.
            Entity* source = Resolve(self->parent);
            alignas(16) Vector linear, angular;
            bool valid = !self->parentType
                ? source->methods->AttachmentVelocity(source, self->attachment, &linear, &angular)
                : source->methods->BoneVelocity(source, self->bone, &linear, &angular);
            if (valid)
            {
                x -= linear.x;
                y -= linear.y;
                z -= linear.z;
            }
        }
        matrix3x4_t temp;
        const auto& m = ParentTransform_14061F4F0(self, &temp)->m_flMatVal;
        self->local.x = x*m[0][0] + y*m[1][0] + z*m[2][0];
        self->local.y = x*m[0][1] + y*m[1][1] + z*m[2][1];
        self->local.z = x*m[0][2] + y*m[1][2] + z*m[2][2];
    }
    else
    {
        self->local.x = velocity.x;
        self->local.y = velocity.y;
        self->local.z = velocity.z;
    }
}
