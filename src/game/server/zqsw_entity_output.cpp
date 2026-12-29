#include "tier0/platform.h"

namespace ServerSignals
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

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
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
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ServerSignals;


struct ServerSignals::Entity
{
    char pad[0xb90];
    bool disabled;
    char reserved[7];
    Output startTouch;
    Output startTouchAll;
    Output endTouch;
    Output endTouchAll;
    Output touching;
    Output notTouching;
    char data[0x18];
    int touchCount;
};

// @decomp va=0x140d02b80 symbol=FireEntityOutput_140D02B80 status=cleaned name=FireEntityOutput subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireEntityOutput_140D02B80(Entity* self, Input* input)
{
    Variant value;
    auto output = reinterpret_cast<Output*>(reinterpret_cast<char*>(self) + 0x4c8);
    Fire_140D0D140(output, value, input->activator, self, 0.0f);
}
