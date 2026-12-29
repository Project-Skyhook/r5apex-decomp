// @decomp-flags /fp:precise
// Initializes a BaseAnimatingOverlay entity vtable, layer indices, and collision flags.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* entities;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Layer { byte data[0x30]; };
struct Entity
{
    void* methods;
    byte pad08[0x50];
    short index;
    byte pad5A[0xe0 - 0x5a];
    byte color[4];
    byte padE4[0x328 - 0xe4];
    Collision collision;
    byte pad354[0x11f0 - 0x354];
    int count;
    int reserved;
    Layer layers[9];
    byte pad13A8[0x15b0 - 0x13a8];
    int first;
    byte active, enabled;
    int last;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void* g_Methods_1414DB6E8[];
extern "C" Entity* BaseAnimatingOverlay_Constructor_140CCDB60(Entity*);
extern "C" void InitLayer_140B424B0(Layer*, int, Entity*);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void Flush_140B75090(Collision*);
extern "C" void Release_140B74D70(Collision*);

static FORCEINLINE void MarkChanged(Entity* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->entities + 0x40) + index, 0x200);
}

static FORCEINLINE void Set(Entity* self, byte& dest, byte value)
{
    if (dest != value)
    {
        MarkChanged(self);
        dest = value;
    }
}
}

// @decomp va=0x140b69700 symbol=InitOverlay_140B69700 status=cleaned name=InitOverlay subsys=particles
extern "C" DECOMP_NOINLINE Entity* InitOverlay_140B69700(Entity* self)
{
    BaseAnimatingOverlay_Constructor_140CCDB60(self);
    self->methods = g_Methods_1414DB6E8;
    static_cast<volatile Entity*>(self)->first = -1;
    static_cast<volatile Entity*>(self)->last = -1;
    Set(self, self->active, 0);
    Set(self, self->enabled, 0);
    for (int i = 0; i < self->count; ++i)
    {
        Layer* layers = self->layers;
        int slot = i != -1 ? i : 0;
        MarkChanged(reinterpret_cast<Entity*>(reinterpret_cast<byte*>(layers) - 0x11f8));
        InitLayer_140B424B0(&layers[slot], i, self);
    }
    self->count = 2;
    Set(self, self->color[0], 255);
    Set(self, self->color[1], 255);
    Set(self, self->color[2], 255);
    Set(self, self->color[3], 255);
    SetCollisionFlags_140B72A90(&self->collision, self->collision.flags | 0x4000);
    Flush_140B75090(&self->collision);
    Release_140B74D70(&self->collision);
    return self;
}
