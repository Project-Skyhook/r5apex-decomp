// @decomp-flags /d2SSAOptimizer-
#include "mathlib/vmatrix.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity;

static FORCEINLINE Entity* Resolve(u32 handle, u32 serial, u32 index)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[index];
    return slot.serial == serial ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

struct Animating
{
    struct Methods
    {
        void* reserved[0x920 / 8];
        bool (*GetAttachment)(Animating*, int, matrix3x4_t*);
    }* methods;
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x188 / 8];
        Animating* (*AsAnimating)(Entity*);
    }* methods;
    byte pad08[0x230 - 8];
    u32 flags;
    byte pad234[0x2f8 - 0x234];
    int mode;
    int attachment;
    int bone;
    byte pad304[12];
    u32 parent;
    byte pad314[0x400 - 0x314];
    matrix3x4_t transform;
};
extern "C" bool GetBoneTransform_140CC8340(Animating*, int, matrix3x4_t*);
extern "C" void CalcAbsPosition_140D00790(Entity*);
}

// @decomp va=0x140d01240 size=246 symbol=GetParentTransform_140D01240 status=cleaned subsys=server_and_world
extern "C" matrix3x4_t* GetParentTransform_140D01240(Entity* self, matrix3x4_t* out)
{
    u32 handle = self->parent;
    u32 serial = handle >> 16;
    Entity* parent = Resolve(handle, serial, u16(handle));
    u32 index = u16(handle);
    if (self->mode == 1 || self->attachment > 0)
    {
        Entity* entity = Resolve(handle, serial, index);
        Animating* anim = entity->methods->AsAnimating(entity);
        if (self->mode == 0 ? anim->methods->GetAttachment(anim, self->attachment, out)
                            : GetBoneTransform_140CC8340(anim, self->bone, out))
            return out;
    }
    if (u8(parent->flags >> 11) & 1)
        CalcAbsPosition_140D00790(parent);
    *out = parent->transform;
    return out;
}
