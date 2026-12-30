#include "tier0/pointer_bits.h"

namespace
{
struct Listener
{
    void (**vtable)(Listener*);
};
struct Registry
{
    char pad[0x40];
    short count;
    char gap[0x3c040 - 0x42];
    Listener* listener;
};
struct Entity
{
    void* vtable;
    char pad[0x40];
    Listener* listener;
    char pad50[8];
    short index;
    char pad5a[0x230 - 0x5a];
    int flags;
    char pad234[0x328 - 0x234];
    char state[0xb10 - 0x328];
    float origin[3];
    float angles[3];
    char padb28[0x18];
    float velocity[3];
    float rotation[4];
    char padb5c[0x24];
    int handles[64];
};
}

static_assert(sizeof(Entity) == 0xc80, "Server entity layout");

extern "C" void InitBase_140CE3770(Entity*, int);
extern "C" void InitState_140B72690(void*, int);
extern "C" void SetMode_140CFA4A0(Entity*, int, int);
extern "C" void* g_EntityTable_14154FEE0[];
extern "C" Registry** g_Registry_14D4EC368;

// @decomp va=0x140e560d0 size=534 symbol=InitEntity_140E560D0 status=cleaned name=InitEntity subsys=server_and_world
extern "C" Entity* InitEntity_140E560D0(Entity* selfInput)
{
    Entity* self = PointerOps::ThroughCarry(selfInput);
    InitBase_140CE3770(self, 0);
    self->vtable = g_EntityTable_14154FEE0;
    self->origin[0] = self->origin[1] = self->origin[2] = 0;
    self->angles[0] = self->angles[1] = self->angles[2] = 0;
    self->velocity[0] = self->velocity[1] = self->velocity[2] = 0;
    self->rotation[0] = self->rotation[1] = 0;
    self->rotation[2] = self->rotation[3] = 0;
    for (int i = 0; i < 10; ++i)
        self->handles[i] = -1;

    Registry** globals = g_Registry_14D4EC368;

    for (int i = 10; i < 64; ++i)
        self->handles[i] = -1;

    self->flags |= 0x410;
    self->index = 0;

    Listener* listener = self->listener;

    Registry* registry = PointerOps::ThroughSimd(globals[15]);
    PointerOps::ThroughCarry(registry)->listener = listener;
    registry->count = listener != nullptr;
    listener->vtable[21](listener);
    InitState_140B72690(self->state, 1);
    SetMode_140CFA4A0(self, 0, 0);
    return PointerOps::ThroughSimd(self);
}
