#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte pad234[0x45c - 0x234];
    Vector angles;
    byte pad468[0x1470 - 0x468];
    float transform[3][4];
    byte pad14a0[0x5a50 - 0x14a0];
    u32 reference;
    Vector cachedOrigin;
    Vector cachedAngles;
};
extern "C" void UpdateAbsPosition_140D00790(Entity*);
extern "C" void UpdateCachedMatrix_140C1BFC0(Entity*);
extern "C" void TransformAngles_14042B350(Vector*, const Vector*, const float (*)[4]);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(IndexOps::ThroughCarry(handle))];
    auto entity = slot.serial == handle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
    return entity;
}
}

// @decomp va=0x140e901b0 symbol=AI_LocalAngles_140E901B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_LocalAngles_140E901B0(Entity* self, Vector* __restrict output)
{
    auto* savedObject = PointerOps::ThroughSimd(self);
    if (u8(self->flags >> 11) & 1)
        UpdateAbsPosition_140D00790(self);
    if (auto entity = Resolve(self->reference))
    {
        UpdateCachedMatrix_140C1BFC0(entity);
        Vector temp;
        TransformAngles_14042B350(&temp, &PointerOps::ThroughSimd(self)->angles, entity->transform);
        self->cachedAngles.x = temp.x;
        self->cachedAngles.y = temp.y;
        self->cachedAngles.z = temp.z;
    }
    else
    {
        self->cachedAngles.x = self->angles.x;
        self->cachedAngles.y = self->angles.y;
        PointerOps::ThroughSimd(savedObject)->cachedAngles.z = savedObject->angles.z;
    }
    *output = PointerOps::ThroughSimd(savedObject)->cachedAngles;
    return output;
}
