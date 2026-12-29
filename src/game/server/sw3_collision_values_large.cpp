// Server set collision value.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace CollisionFloat
{
struct Entity;
struct Collision
{
    void* table;
    Entity* owner;
    byte pad[0x20];
    bool dirty;
};
struct Entity
{
    void** table;
    byte pad[0x50];
    short index;
    byte gap[0x230 - 0x5a];
    u32 flags;
    byte gap2[0x328 - 0x234];
    Collision collision;
    byte gap3[0xd10 - 0x360];
    float values[3];
};

extern void Refresh_140B75390(Collision*);

static FORCEINLINE void Update(Collision* collision)
{
    Entity* owner = collision->owner;
    int index = u16(owner->index);
    if ((short(index) != -1 && index != 0) || (byte(owner->flags >> 9) & 1))
    {
        collision->dirty = true;
        Refresh_140B75390(collision);
    }
}
template<int Slot, int Offset>
static FORCEINLINE void Set(float* field, float value)
{
    Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(field) - Offset);
    if (*field != value)
    {
        using Change = void (*)(Entity*, float*);
        reinterpret_cast<Change>(owner->table[Slot / 8])(owner, field);
        *field = value;
    }
}
}
using namespace CollisionFloat;

// @decomp va=0x140def050 symbol=SetCollisionValue_140DEF050 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF050(Entity* self, float value)
{
    Set<0x908, 0xd10>(&self->values[0], value);
    Update(&self->collision);
}

// @decomp va=0x140def0d0 symbol=SetCollisionValue_140DEF0D0 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF0D0(Entity* self, float value)
{
    Set<0x920, 0xd14>(&self->values[1], value);
    Update(&self->collision);
}

// @decomp va=0x140def150 symbol=SetCollisionValue_140DEF150 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF150(Entity* self, float value)
{
    Set<0x938, 0xd18>(&self->values[2], value);
    Update(&self->collision);
}
