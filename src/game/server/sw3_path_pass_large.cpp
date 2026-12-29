// Server path track input pass and forward pass.
namespace ServerOutputs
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
struct Output { void* methods; Variant value; };
struct Entity { char pad[0xb40]; Output onPass; };
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ServerOutputs;

// @decomp va=0x140d76810 symbol=PathTrackInputPass status=cleaned name=PathTrackInputPass subsys=server_and_world
extern "C" void PathTrackInputPass(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->onPass, value, input.activator, self, 0.0f);
}

// @decomp va=0x140d74a20 symbol=ForwardPass status=cleaned name=ForwardPass subsys=server_and_world
extern "C" void ForwardPass(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->onPass, value, input.activator, input.caller, 0.0f);
}
