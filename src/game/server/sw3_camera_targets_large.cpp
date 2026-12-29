// Server check camera targets.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace CameraTargets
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
struct Vector { float x, y, z; };
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern void Reset_140DD42F0(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void Calculate_140D00790(Entity*);
extern void* Move_14119E100(void*, const void*, size_t);
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Entity
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Entity*); };
    Methods* methods;
    char pad[0x230 - 8];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
    char gap2[0xb1c - 0x45c];
    float maxDistanceSquared;
    Handle* targets;
    __int64 capacity, growth;
    int count;
    Output onLeave;
    const Vector& Origin()
    {
        if (static_cast<unsigned char>(flags >> 11) & 1)
            Calculate_140D00790(this);
        return origin;
    }
    void Remove(int index)
    {
        __int64 n = count - index - 1;
        if (n > 0)
            Move_14119E100(targets + index, targets + (index + 1), n * sizeof(Handle));
        --count;
    }
};
}
using namespace CameraTargets;

// @decomp va=0x140deabf0 symbol=CheckCameraTargets status=cleaned name=CheckCameraTargets subsys=server_and_world
extern "C" void CheckCameraTargets(Entity* self)
{
    for (int i = self->count - 1; i >= 0; --i)
    {
        Entity* target = self->targets[i].Get();
        if (target && target->methods->IsPlayer(target))
        {
            const Vector& a = self->Origin();
            const Vector& b = target->Origin();
            float x = b.x - a.x;
            float y = b.y - a.y;
            float z = b.z - a.z;
            if (x*x + y*y + z*z > self->maxDistanceSquared)
            {
                Reset_140DD42F0(target);
                self->Remove(i);
                Variant value;
                Fire_140D0D140(&self->onLeave, value, self, target, 0.0f);
            }
        }
    }
    if (self->count)
        SetThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.1f, nullptr);
}
