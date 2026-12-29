// Server enable box motion.
namespace MotionSignals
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
using namespace MotionSignals;


struct Physics { void** methods; };
struct MotionSignals::Entity
{
    char pad[0x3b8];
    Physics* physics;
    char gap[0xc20 - 0x3c0];
    void* constraint;
    char reserved[0xc90 - 0xc28];
    Output onMotionEnabled;
};

// @decomp va=0x140d8bac0 symbol=EnableBoxMotion status=cleaned name=EnableBoxMotion subsys=server_and_world
extern "C" void EnableBoxMotion(Entity* self)
{
    Physics* physics = self->physics;
    if (physics)
    {
        using EnableMotion = void (*)(Physics*, bool);
        using Wake = void (*)(Physics*);
        reinterpret_cast<EnableMotion>(physics->methods[0x60 / 8])(physics, true);
        reinterpret_cast<Wake>(physics->methods[0xb8 / 8])(physics);
    }
    self->constraint = nullptr;
    Variant value;
    Fire_140D0D140(&self->onMotionEnabled, value, self, self, 0.0f);
}
