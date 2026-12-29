// Server clear pair contexts.

namespace PairSignals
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
using namespace PairSignals;


struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;

    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct PairSignals::Entity
{
    char pad[0x40];
    char context[0xb3c - 0x40];
    Handle first, second;
    char gap[0xb80 - 0xb44];
    Output onClear;
};
extern void ClearContext_140E37010(void*);

// @decomp va=0x140ded2d0 symbol=ClearPairContexts status=cleaned name=ClearPairContexts subsys=server_and_world
extern "C" void ClearPairContexts(Entity* self)
{
    if (self->first.Get())
    {
        Variant value;
        Fire_140D0D140(&self->onClear, value, self, self, 0.0f);
        if (Entity* first = self->first.Get())
            ClearContext_140E37010(first->context);
        if (Entity* second = self->second.Get())
            ClearContext_140E37010(second->context);
    }
}
