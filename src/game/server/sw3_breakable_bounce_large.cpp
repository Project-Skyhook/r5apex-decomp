// Server breakable bounce.
#include <intrin.h>
namespace BreakSound
{
struct Vector { float x, y, z; };
struct Entity
{
    char gap[0x58];
    short index;
    char gap2[0x230-0x5a];
    unsigned flags, state;
    char gap3[0x3b8-0x238];
    void* object;
    char gap4[0x3dc-0x3c0];
    Vector velocity;
    char gap5[0x560-0x3e8];
    Vector angles;
    char gap6[0x11f4-0x56c];
    int material;
};
struct Random
{
    struct Methods { void* pad[3]; int (*Int)(Random*, int, int); };
    Methods* methods;
};
struct Edicts { char gap[0x3c040]; void* entries[65536]; };
struct Globals { char gap[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern Random g_Random_14241D000;
extern Vector g_Zero_167215070;
extern void Calc_140D00F10(Entity*);
extern __declspec(noalias) void SetVelocity_140D01D90(Entity*, const Vector&);
extern __declspec(noalias) void SetAngles_140D02300(Entity*, const Vector&);
extern __declspec(noalias) void SetAngularVelocity_140D026B0(Entity*, const Vector&);
extern void Prepare_140B38820(Entity*);
extern void EmitSound_14103EAB0(void*, const char*);
}
using namespace BreakSound;

// @decomp va=0x140d634c0 symbol=BreakableBounce status=cleaned name=BreakableBounce subsys=server_and_world
extern "C" void BreakableBounce(Entity* self)
{
    if (self->object)
        return;
    if (self->state & 1)
    {
        unsigned char dirty = self->flags >> 12;
        _ReadWriteBarrier();
        if (dirty & 1)
            Calc_140D00F10(self);
        Vector velocity = {self->velocity.x * 0.9f, self->velocity.y * 0.9f, self->velocity.z * 0.9f};
        SetVelocity_140D01D90(self, velocity);
        velocity = self->angles;
        velocity.x = velocity.z = 0;
        SetAngles_140D02300(self, velocity);
        SetAngularVelocity_140D026B0(self, g_Zero_167215070);
        return;
    }
    if (self->material == 10 || g_Random_14241D000.methods->Int(&g_Random_14241D000, 0, 2))
        return;
    Prepare_140B38820(self);
    const char* name;
    short index = self->index;
    switch (self->material)
    {
    case 1: name = "Breakable.MatWood"; break;
    case 3: name = "Breakable.MatFlesh"; break;
    case 6: name = "Breakable.Computer"; break;
    case 0: case 7: name = "Breakable.MatGlass"; break;
    case 2: case 9: name = "Breakable.MatMetal"; break;
    case 4: case 8: name = "Breakable.MatConcrete"; break;
    default: name = nullptr; break;
    }
    EmitSound_14103EAB0(index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entries[index], name);
}
