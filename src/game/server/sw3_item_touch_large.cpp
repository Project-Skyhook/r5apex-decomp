// Server item touch.
namespace PickupSignals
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
using namespace PickupSignals;


struct PickupSignals::Entity
{
    void** methods;
    char pad[0x30];
    void* think;
    char context[0x490 - 0x40];
    void* callback;
    char reserved[0x11f8 - 0x498];
    Output onPickup;
    Output onTouch;
    char extra[0x15b0 - 0x1248];
    bool blocked;
};
extern bool CanPickup_140D66730(Entity*, Entity*);
extern void FireEvent_140D0D600(Output*, Entity*, Entity*, float);
extern void ClearContext_140E37010(void*);

// @decomp va=0x140d66b00 symbol=ItemTouch status=cleaned name=ItemTouch subsys=server_and_world
extern "C" void ItemTouch(Entity* self, Entity* other)
{
    using IsPlayer = bool (*)(Entity*);
    using Pickup = bool (*)(Entity*, Entity*);
    if (reinterpret_cast<IsPlayer>(other->methods[0x2e8 / 8])(other) && CanPickup_140D66730(self, other))
    {
        Variant value;
        Fire_140D0D140(&self->onTouch, value, other, self, 0.0f);
        if (!other->blocked && reinterpret_cast<Pickup>(self->methods[0x988 / 8])(self, other))
        {
            FireEvent_140D0D600(&self->onPickup, other, self, 0.0f);
            self->callback = nullptr;
            self->think = nullptr;
            ClearContext_140E37010(self->context);
        }
    }
}
