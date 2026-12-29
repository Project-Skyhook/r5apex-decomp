namespace ParticleOutputs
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
struct Output { void* methods; Variant value; void* actions; };
struct Entity { char pad[0x6658]; Output first; Output second; };
struct Input { Entity* activator; Entity* caller; };
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ParticleOutputs;

// @decomp va=0x140f51790 symbol=ForwardFirst_140F51790 status=cleaned name=sub_140f51790 subsys=particles
extern "C" void ForwardFirst_140F51790(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->first, value, input.activator, input.caller, 0.0f);
}

// @decomp va=0x140f517f0 symbol=ForwardSecond_140F517F0 status=cleaned name=sub_140f517f0 subsys=particles
extern "C" void ForwardSecond_140F517F0(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->second, value, input.activator, input.caller, 0.0f);
}
