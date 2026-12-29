// Server fire on entity spawned.
namespace TemplateSignals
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
using namespace TemplateSignals;


struct TemplateSignals::Entity { char pad[0xbd0]; Output onSpawned; };

// @decomp va=0x140dee5a0 symbol=FireOnEntitySpawned status=cleaned name=FireOnEntitySpawned subsys=server_and_world
extern "C" void FireOnEntitySpawned(Entity* self)
{
    Variant value;
    Fire_140D0D140(&self->onSpawned, value, self, self, 0.0f);
}
