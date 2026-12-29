// Source Engine: Updates the local offset transform on a combat geometry primitive.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Transform
{
    float rotation[12];
    float position[4];
    float previous[4];
    float offsetRotation[12];
    float offset[4];
    float* sourceRotation;
    float* sourcePosition;
};

struct Geometry
{
    byte pad[0x78];
    float* rotation;
    float* position;
    float* previous;
    byte pad2[0xC0 - 0x90];
    Transform* transform;
};

struct Allocator;
struct AllocatorTable
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
};
struct Allocator { AllocatorTable* table; };

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void UpdateTransform_140A81410(Geometry*);
}

// @decomp va=0x140a81330 symbol=CombatGeometry_SetOffset_140A81330 status=cleaned name=CombatGeometry_SetOffset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatGeometry_SetOffset_140A81330(Geometry* self, const float* offset)
{
    auto allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto transform = static_cast<Transform*>(allocator->table->allocate(allocator, sizeof(Transform)));
    memset(transform, 0, sizeof(Transform));
    if (offset)
    {
        transform->offset[0] = offset[0];
        transform->offset[1] = offset[1];
        transform->offset[2] = offset[2];
    }

    transform->offsetRotation[0] = transform->offsetRotation[5] = transform->offsetRotation[10] = 1.0f;
    self->transform = transform;
    transform->sourcePosition = self->position;
    transform->sourceRotation = self->rotation;
    self->position = transform->position;
    self->previous = transform->previous;
    self->rotation = transform->rotation;
    UpdateTransform_140A81410(self);
}
