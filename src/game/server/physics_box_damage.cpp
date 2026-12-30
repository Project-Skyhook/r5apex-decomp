// @decomp-flags /fp:precise
#include <intrin.h>
#include <math.h>
namespace PhysBoxDamage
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
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);

struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;

    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[value & 0xffff];
        return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value >> 16))) ? entry.entity : nullptr;
    }
};
struct Damage
{
    float magnitude, x, y, z;
    char pad[24];
    Handle inflictor;
    Handle attacker;
};
struct Entity
{
    void** methods;
    char pad[0x230 - 8];
    unsigned flags;
    char gap[0x3b8 - 0x234];
    void* physics;
    char reserved[0x48c - 0x3c0];
    int health;
    char extra[0xc20 - 0x490];
    int minimumHealth;
    float minimumForce;
    char tail[0xc40 - 0xc28];
    Output onDamaged;
};
extern "C" int BaseTakeDamage_140D4C4C0(Entity*, const Damage&);
extern "C" void EnableMotion_140D8BAC0(Entity*);

// @decomp va=0x140d8bdc0 symbol=PhysBoxTakeDamage status=cleaned name=CPhysBox::vfunc_63 subsys=server_and_world
extern "C" int PhysBoxTakeDamage(Entity* self, const Damage& damage)
{
    if (self->flags & 1)
        return 0;
    int result = BaseTakeDamage_140D4C4C0(self, damage);
    if (damage.inflictor.Get())
    {
        Entity* attacker = damage.attacker.Get();
        Variant value;
        Fire_140D0D140(&self->onDamaged, value, attacker, self, 0.0f);
    }
    if (self->health > 0)
    {
        if (self->minimumForce != 0)
        {
            float x = damage.magnitude * damage.x;
            float y = damage.magnitude * damage.y;
            float z = damage.magnitude * damage.z;
            if (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z))) >= self->minimumForce && self->physics)
                EnableMotion_140D8BAC0(self);
        }
        if (self->minimumHealth > 0 && self->health < self->minimumHealth)
        {
            EnableMotion_140D8BAC0(self);
            using Apply = void (*)(Entity*, const Damage&);
            reinterpret_cast<Apply>(self->methods[0x588 / 8])(self, damage);
        }
    }
    return result;
}
}
