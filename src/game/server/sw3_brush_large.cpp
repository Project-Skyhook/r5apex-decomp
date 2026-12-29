// Server CTriggerBrush helpers: brush start touch and brush end touch.
namespace BrushSignals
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
using namespace BrushSignals;


struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct BrushSignals::Entity
{
    void** methods;
    char pad[0x310 - 8];
    unsigned parent;
    char gap[0xb10 - 0x314];
    Output start, end, use;
    int filter;
    int dontMessageParent;

    __forceinline Entity* Parent() const
    {
        if (parent == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[static_cast<unsigned short>(parent)];
        return entry.serial == (parent >> 16) ? entry.entity : nullptr;
    }
};
extern bool PassesFilter_140D6B530(Entity*, Entity*, int);
extern void StartTouch_140CF88F0(Entity*, Entity*);

// @decomp va=0x140d6b360 symbol=BrushStartTouch status=cleaned name=CTriggerBrush::vfunc_129 subsys=server_and_world
extern "C" void BrushStartTouch(Entity* self, Entity* other)
{
    if (PassesFilter_140D6B530(self, other, self->filter) && !(self->filter & 8))
    {
        Variant value;
        Fire_140D0D140(&self->start, value, other, self, 0.0f);
        if (!self->dontMessageParent)
            StartTouch_140CF88F0(self, other);
    }
}

// @decomp va=0x140d6b400 symbol=BrushEndTouch status=cleaned name=CTriggerBrush::vfunc_131 subsys=server_and_world
extern "C" void BrushEndTouch(Entity* self, Entity* other)
{
    if (PassesFilter_140D6B530(self, other, self->filter) && !(self->filter & 8))
    {
        Variant value;
        Fire_140D0D140(&self->end, value, other, self, 0.0f);
        if (!self->dontMessageParent && self->Parent())
        {
            using EndTouch = void (*)(Entity*, Entity*);
            Entity* parent = self->Parent();
            reinterpret_cast<EndTouch>(parent->methods[0x418 / 8])(parent, other);
        }
    }
}
