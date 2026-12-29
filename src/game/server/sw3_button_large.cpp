// Server fire button change.
namespace OperatorSignals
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
using namespace OperatorSignals;


struct OperatorSignals::Entity { char pad[0x11dc]; int buttons; };

// @decomp va=0x140d626f0 symbol=FireButtonChange status=cleaned name=FireButtonChange subsys=server_and_world
extern "C" void FireButtonChange(Entity* self, Entity* activator, int changed, int mask,
    Output* released, Output* pressed)
{
    if (changed & mask)
    {
        if (self->buttons & mask)
        {
            Variant value;
            Fire_140D0D140(pressed, value, activator, self, 0.0f);
        }
        else
        {
            Variant value;
            Fire_140D0D140(released, value, activator, self, 0.0f);
        }
    }
}
