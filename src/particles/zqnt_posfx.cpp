#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x310 - 0x234];
    unsigned parent;
    byte pad3[0x400 - 0x314];
    float transform[3][4];
    byte pad4[0xb2c - 0x430];
    int mode;
    byte pad5[0xba8 - 0xb30];
    Vector position;
};
struct EntitySlot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct EntitySystem
{
    byte pad[0x78];
    struct
    {
        byte pad[0x3c040];
        Entity* entities[65536];
    }* table;
};
extern "C" EntitySystem* g_EntitySystem_14D4EC368;
extern "C" EntitySlot g_EntitySlots_14241F1A8[];
extern "C" Vector g_TransformedPosition_16A306440;
extern "C" int GetEntityIndex_140B6CCD0(Entity*);
extern "C" Vector* GetOrigin_140B38600(Entity*);
extern "C" void UpdateTransform_140D00790(Entity*);
}

// @decomp va=0x140b6ea80 symbol=GetEntityPosition_140B6EA80 status=cleaned name=GetEntityPosition subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetEntityPosition_140B6EA80(Entity* self)
{
    if (self->mode != 0 && self->mode != 3 && GetEntityIndex_140B6CCD0(self))
    {
        const short index = static_cast<short>(GetEntityIndex_140B6CCD0(self));
        if (index != -1)
        {
            Entity* entity = g_EntitySystem_14D4EC368->table->entities[index];
            if (entity)
                return GetOrigin_140B38600(entity);
        }
    }
    const unsigned parent = self->parent;
    if (parent == ~0u)
        return &self->position;
    const auto& slot = g_EntitySlots_14241F1A8[static_cast<unsigned short>(parent)];
    if (slot.serial != parent >> 16 || !slot.entity)
        return &self->position;
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateTransform_140D00790(self);
    const float m00 = self->transform[0][0];
    const auto& v = self->position;
    const auto& m = self->transform;
    const float part0 = v.y * m[0][1];
    g_TransformedPosition_16A306440.x = part0 + v.x * m00 + v.z * m[0][2] + m[0][3];
    const float y = v.y * m[1][1];
    g_TransformedPosition_16A306440.y = y + v.x * m[1][0] + v.z * m[1][2] + m[1][3];
    const float z = v.y * m[2][1];
    g_TransformedPosition_16A306440.z = z + v.x * m[2][0] + v.z * m[2][2] + m[2][3];
    return &g_TransformedPosition_16A306440;
}
