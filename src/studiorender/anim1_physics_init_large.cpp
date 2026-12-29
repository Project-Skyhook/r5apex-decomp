// Animated entity normal VPhysics initialization routine
#include "tier0/platform.h"

namespace
{
struct Collision
{
    byte pad[0x28];
    int flags;
    byte solid;
};
struct PhysicsObject
{
    struct Methods
    {
        void* slots[23];
        void (*Wake)(PhysicsObject*);
        void (*Sleep)(PhysicsObject*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const void* (*GetOrigin)(Entity*);
        const void* (*GetAngles)(Entity*);
        void* pad[54];
        void (*DestroyPhysics)(Entity*);
        void* pad2[17];
        int (*GetSolidFlags)(Entity*);
    }* methods;
    byte pad[0xa8 - 8];
    s16 model;
    byte pad2[0x452 - 0xaa];
    byte moveType, moveCollide;
    byte pad3[4];
    Collision collision;
    byte pad4[0x778 - 0x458 - sizeof(Collision)];
    PhysicsObject* physics;
};
extern "C" void SolidChanged_1407F12F0(Collision*);
extern "C" PhysicsObject* CreatePhysics_140852EC0(Entity*, int, const void*, const void*, const void*);

static FORCEINLINE void SetSolid(Collision& c, byte type, int flags)
{
    if (c.solid != type)
    {
        SolidChanged_1407F12F0(&c);
        c.solid = type;
    }
    if (flags != c.flags)
    {
        int changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}
}

// @decomp va=0x1407d7750 symbol=VPhysicsInitNormal_1407D7750 status=cleaned name=VPhysicsInitNormal subsys=animation
extern "C" DECOMP_NOINLINE PhysicsObject* VPhysicsInitNormal_1407D7750(Entity* self, int, int flags, bool asleep, const void* solid)
{
    self->methods->DestroyPhysics(self);
    byte oldSolid = self->collision.solid;
    int oldFlags = self->methods->GetSolidFlags(self);
    SetSolid(self->collision, 6, flags);
    int model = self->model;
    PhysicsObject* obj = CreatePhysics_140852EC0(self, model, self->methods->GetOrigin(self), self->methods->GetAngles(self), solid);
    if (obj)
    {
        self->physics = obj;
        self->moveType = 7;
        self->moveCollide = 0;
        if (asleep)
            obj->methods->Sleep(obj);
        else
            obj->methods->Wake(obj);
    }
    else
        SetSolid(self->collision, oldSolid, oldFlags);
    return obj;
}
