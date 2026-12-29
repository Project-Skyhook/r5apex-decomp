// Server spawn simple physics brush and spawn simple physics prop.
#include <intrin.h>
namespace SimplePhysics
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Entity
{
    struct Methods { void* pad[223]; void (*Changed)(Entity*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x68 - 0x5a];
    const char* model;
    char gap2[0x234 - 0x70];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x4a4 - 0x354];
    unsigned char takeDamage;
    unsigned count;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern char g_Empty_141324120[];
extern void SetModel_140B61AB0(Entity*, const char*);
extern void Spawn_140DEFA00(Entity*);
extern void SetSolid_140B72690(Collision*, int);
extern void SetMoveType_140CFA4A0(Entity*, int, int);

__forceinline void Init(Entity* self)
{
    SetMoveType_140CFA4A0(self, 7, 0);
    SetSolid_140B72690(&self->collision, 6);
    if (self->takeDamage != 1)
    {
        self->Changed();
        self->takeDamage = 1;
    }
    unsigned flags = self->flags | 0x800;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    if (self->count)
    {
        self->Changed();
        self->count = 0;
    }
}
}
using namespace SimplePhysics;

// @decomp va=0x140d8d450 symbol=SpawnSimplePhysicsBrush status=cleaned name=CSimplePhysicsBrush::vfunc_23 subsys=server_and_world
extern "C" void SpawnSimplePhysicsBrush(Entity* self)
{
    SetModel_140B61AB0(self, self->model ? self->model : g_Empty_141324120);
    Init(self);
}

// @decomp va=0x140d8d550 symbol=SpawnSimplePhysicsProp status=cleaned name=CSimplePhysicsProp::vfunc_23 subsys=server_and_world
extern "C" void SpawnSimplePhysicsProp(Entity* self)
{
    Spawn_140DEFA00(self);
    Init(self);
}
