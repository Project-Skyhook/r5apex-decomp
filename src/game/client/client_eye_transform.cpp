#include "player_view_checks.h"
#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Orientation
{
    float data[4];
};
struct RotationMatrix
{
    float rows[3][4];
};
struct Renderable
{
    struct Methods
    {
        void* reserved[2];
        const Vector* (*GetOrigin)(Renderable*);
    }* methods;
};
struct Camera
{
    byte reserved[0xbc8];
    Vector origin;
};
struct Entity
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0x100];
    unsigned parentHandle;
    byte reserved11C[0x3ec - 0x11c];
    unsigned flags;
    byte reserved3F0[0xb88 - 0x3f0];
    Camera* camera;
    byte reservedB90[0xe18 - 0xb90];
    float offsetUntil;
    Vector offset;
    byte reservedE28[12];
    Orientation angleOffset;
    byte reservedE44[0x30];
    float eyeHeight;
    byte reservedE78[0x10ec - 0xe78];
    Vector customOrigin;
};
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
struct Globals
{
    byte reserved[0x10];
    float time;
};

extern "C" Slot g_EntitySlots_141F33F58[];
extern "C" Globals* g_Globals_14171F448;
extern "C" volatile const Vector g_InitialAngles_167215070;
extern "C" const Vector g_DefaultEyeOrigin_141F06DE0;
extern "C" void AngleQuaternion_14042EB10(const Vector*, Orientation*);
extern "C" void MultiplyRotations_14042E2F0(const Orientation*, const Orientation*, Orientation*);
extern "C" void ExpandRotation_14042E410(const Orientation*, RotationMatrix*);
extern "C" void RotationToAngles_14042AAA0(const RotationMatrix*, Vector*);
}

// @decomp va=0x1405f5b30 symbol=GetClientEyeTransform_1405F5B30 status=cleaned name=GetClientEyeTransform subsys=client_entities
extern "C" DECOMP_NOINLINE void GetClientEyeTransform_1405F5B30(Entity* entity, Vector* origin, Vector* angles)
{
    if (HasCamera_1405F5580(entity))
    {
        auto* camera = entity->camera;
        origin->x = camera->origin.x;
        origin->y = camera->origin.y;
        origin->z = camera->origin.z;
        angles->x = g_InitialAngles_167215070.x;
        angles->y = g_InitialAngles_167215070.y;
        angles->z = g_InitialAngles_167215070.z;
        return;
    }

    if (g_DefaultEyeOrigin_141F06DE0.x != entity->customOrigin.x ||
        g_DefaultEyeOrigin_141F06DE0.y != entity->customOrigin.y ||
        g_DefaultEyeOrigin_141F06DE0.z != entity->customOrigin.z)
    {
        origin->x = entity->customOrigin.x;
        origin->y = entity->customOrigin.y;
        origin->z = entity->customOrigin.z;
    }
    else if (entity->flags & 1)
    {
        const unsigned handle = entity->parentHandle;
    unsigned lookup;
    _addcarry_u32(0, handle, 0, &lookup);
        if (handle != ~0u)
        {
            const Slot* slot = &g_EntitySlots_141F33F58[u16(lookup)];
            const unsigned serial = handle >> 16;
            const unsigned slotSerial = slot->serial;
            if (slotSerial == serial)
            {
                auto* parent = slot->entity;
                if (parent)
                {
                    if (slotSerial != static_cast<unsigned>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(serial))))
                        parent = nullptr;
                    auto* renderable = &parent->renderable;
                    const auto* parentOrigin = renderable->methods->GetOrigin(renderable);
                    origin->x = parentOrigin->x;
                    origin->y = parentOrigin->y;
                    origin->z = parentOrigin->z;
                }
            }
        }
    }

    float height = entity->eyeHeight + origin->z;
    _ReadBarrier();
    Globals* globals = g_Globals_14171F448;
    origin->z = height;
    if (entity->offsetUntil > globals->time)
    {
        origin->x = entity->offset.x + origin->x;
        origin->y = entity->offset.y + origin->y;
        origin->z = height + entity->offset.z;
        Orientation quaternion;
        RotationMatrix rotation;
        AngleQuaternion_14042EB10(angles, &quaternion);
        MultiplyRotations_14042E2F0(&entity->angleOffset, &quaternion, &quaternion);
        ExpandRotation_14042E410(PointerOps::ThroughSimd(&quaternion), &rotation);
        RotationToAngles_14042AAA0(&rotation, angles);
    }
}
