// Handle an entity impact and schedule a delayed touch response.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
namespace BreakTouch
{
struct Vec {float x, y, z;};
struct Entity;
struct Damage {u64 values[16];};
struct Table
{
    byte pad[0x1f8];
    void (*TakeDamage)(Entity*, Damage*);
    byte gap[0x4e8 - 0x200];
    Vec* (*Velocity)(Entity*, Vec*);
    byte tail[0x6f8 - 0x4f0];
    void (*Notify)(Entity*, int*);
};
struct Entity
{
    Table* v;
    int handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x58 - 0x40];
    short index;
    byte gap2[0x230 - 0x5a];
    u32 dirty;
    int flags;
    byte gap3[0x3c4 - 0x238];
    u32 ground;
    byte gap4[0x450 - 0x3c8];
    Vec origin;
    byte gap5[0x48c - 0x45c];
    int health;
    byte gap6[0x4a4 - 0x490];
    byte mode;
    byte gap7[0x5b4 - 0x4a5];
    u32 spawnFlags;
    byte gap8[0x1280 - 0x5b8];
    float delay;
    int activator;
};
struct Network {byte pad[0x40]; short flags[1];};
struct Globals {byte pad[0x10]; float now; byte gap[0x78 - 0x14]; Network* network;};
struct Slot { Entity* entity; u32 serial; byte gap[0x30 - 12];};
extern "C" Slot slots_14241F1A8[];
extern "C" Globals* globals_14D4EC368;
extern "C" void Think_140DF2C90(Entity*);
extern "C" void Schedule_140B5CEC0(Entity*, float, int);
extern "C" Damage* Init_140C37940(Damage*, Entity*, Entity*, float, int);
extern "C" void Update_140D00790(Entity*);
extern "C" void Force_140C38330(Damage*, Vec*, Vec*, float);
extern "C" void Apply_140CE7940(Entity*, Damage*);
}
using namespace BreakTouch;

// @decomp va=0x140df2100 symbol=BreakTouch_140DF2100 status=cleaned name=CBreakable::Touch subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakTouch_140DF2100(Entity* self, Entity* other)
{
    if (u8(self->spawnFlags >> 4) & 1)
    {
        struct { Vec direction, temp; } local;
        Vec& v = *other->v->Velocity(other, &local.temp);
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x*v.x + v.y*v.y + v.z*v.z)));
        double val = double(len) * 0.01;
        float amount = float(val);
        if (amount >= self->health)
        {
            if (self->mode != 2)
            {
                if (self->index != -1)
                    _InterlockedOr16(&globals_14D4EC368->network->flags[self->index], 0x200);
                self->mode = 2;
            }
            int flags = self->flags | 0x800;
            if (self->flags != flags)
            {
                self->v->Notify(self, &self->flags);
                self->flags = flags;
            }
            Damage initial;
            self->v->TakeDamage(self, Init_140C37940(&initial, other, other, amount, 1));
            Damage hit;
            Init_140C37940(&hit, other, other, amount * 0.25f, 0);
            if (u8(self->dirty >> 11) & 1) Update_140D00790(self);
            if (u8(self->dirty >> 11) & 1) Update_140D00790(self);
            if (u8(other->dirty >> 11) & 1) Update_140D00790(other);
            Vec& start = self->origin;
            Vec& end = other->origin;
            local.direction.x = end.x - start.x;
            local.direction.y = end.y - start.y;
            local.direction.z = end.z - start.z;
            Force_140C38330(&hit, &local.direction, &start, 1.f);
            Apply_140CE7940(other, &hit);
        }
    }
    if (u8(self->spawnFlags >> 5) & 1)
    {
        Entity* ground = nullptr;
        u32 h = other->ground;
        if (h != ~0u)
        {
            Slot& slot = slots_14241F1A8[u16(h)];
            if (slot.serial == (h >> 16))
                ground = slot.entity;
        }
        if (ground == self)
        {
            self->activator = other->handle;
            if (self->think != Think_140DF2C90)
            {
                self->think = Think_140DF2C90;
                Schedule_140B5CEC0(self, self->delay + globals_14D4EC368->now, 0);
            }
        }
    }
}

