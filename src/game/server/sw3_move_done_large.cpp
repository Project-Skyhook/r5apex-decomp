// Server CFuncMoveLinear helper: move linear done.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace LinearMotion
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() = default;

    void Assign(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, const Variant&, Entity*, Entity*, float);
struct Vector
{
    float x, y, z;
    bool operator==(const Vector& other) const { return x == other.x && y == other.y && z == other.z; }
};
struct Entity
{
    char pad[0x30];
    void (*onDone)(Entity*);
    void (*think)(Entity*);
    char gap[0x18];
    short index;
    char gap2[0x43c - 0x5a];
    float moveDoneTime;
    char gap3[0x554 - 0x440];
    Vector origin;
    char gap4[0xb20 - 0x560];
    Vector start, end;
    char gap5[0xb64 - 0xb38];
    Vector destination, angles;
    int mode;
    char gap6[0xbc8 - 0xb80];
    Output onOpen, onClose;
};
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals { char pad[0x10]; float time; char gap[0x78 - 0x14]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern Vector g_Zero_167215060, g_NoAngles_167215070;
extern void StopSound_140D53230(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void SetAngles_140D02300(Entity*, const Vector&);
extern void SetAngularVelocity_140D026B0(Entity*, const Vector&);
extern void SetOrigin_140D02110(Entity*, const Vector&);
extern void SetVelocity_140D01D90(Entity*, const Vector&);
extern void UpdateMove_140B5D130(Entity*);
}
using namespace LinearMotion;

// @decomp va=0x140d53290 symbol=MoveLinearDone status=cleaned name=CFuncMoveLinear::vfunc_43 subsys=server_and_world
extern "C" void MoveLinearDone(Entity* self)
{
    self->think = StopSound_140D53230;
    SetThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.1f, nullptr);
    switch (self->mode)
    {
    case 1:
        SetOrigin_140D02110(self, self->destination);
        SetVelocity_140D01D90(self, g_Zero_167215060);
        self->moveDoneTime = -1.0f;
        UpdateMove_140B5D130(self);
        break;
    case 2:
        SetAngles_140D02300(self, self->angles);
        SetAngularVelocity_140D026B0(self, g_NoAngles_167215070);
        self->moveDoneTime = -1.0f;
        UpdateMove_140B5D130(self);
        break;
    }
    if (self->mode != 0)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        self->mode = 0;
    }
    if (self->onDone)
        self->onDone(self);
    Variant values[2], arguments[2];
    if (self->end == self->origin)
    {
        Variant& value = values[0];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[0].Assign(value);
        Fire_140D0D140(&self->onOpen, arguments[0], self, self, 0);
    }
    else if (self->start == self->origin)
    {
        Variant& value = values[1];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[1].Assign(value);
        Fire_140D0D140(&self->onClose, arguments[1], self, self, 0);
    }
}
