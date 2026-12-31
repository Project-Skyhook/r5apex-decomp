#pragma once

#include "mathlib/vmatrix.h"

namespace CollisionTransform
{
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte pad234[0x400 - 0x234];
    matrix3x4_t transform;
    byte pad430[0x20];
    Vector origin;
};

struct CollisionProperty
{
    byte pad[8];
    Entity* entity;
    byte pad10[0x18];
    u32 flags;
    u8 kind;
};

static_assert(offsetof(Entity, origin) == 0x450, "Entity origin offset");
static_assert(offsetof(CollisionProperty, kind) == 0x2c, "Collision type offset");
} // namespace CollisionTransform

extern "C" bool CheckEntKindGL1(const CollisionTransform::CollisionProperty*);
extern "C" void UpdateAbsPosition_140D00790(CollisionTransform::Entity*);
extern "C" const matrix3x4_t* GetEntityXform_140B72D70(const CollisionTransform::CollisionProperty*, matrix3x4_t*);
