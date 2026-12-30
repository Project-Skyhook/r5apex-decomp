// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "game/server/entity_output_variant.h"

namespace
{
using EntityOutput::Variant;
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* globals_14D4EC368;

template<int Offset, int Method>
struct Property
{
    int value;

    FORCEINLINE void Set(int newValue)
    {
        if (value != newValue)
        {
            byte* outer = reinterpret_cast<byte*>(this) - Offset;
            using Changed = void (*)(byte*, int*);
            (*reinterpret_cast<Changed**>(outer))[Method / 8](outer, &value);
            value = newValue;
        }
    }
};
struct Entity
{
    void** methods;
    u32 handle;
    byte pad[0x58 - 12];
    short index;
    byte gap[0x234 - 0x5a];
    Property<0x234, 0x6f8> flags;
    byte gap2[0x488 - 0x238];
    Property<0x488, 0x7a0> maximum;
    Property<0x48c, 0x7b8> health;
    byte gap3[0x4a4 - 0x490];
    byte damageMode;
    byte gap4[0x5b4 - 0x4a5];
    byte options;
    byte gap5[0xb18 - 0x5b5];
    int state;
    u32 attacker;
};
struct Damage { byte pad[0x2c]; u32 source; byte gap[0x80 - 0x30]; };
struct Output { void* methods; Variant value; };
extern "C" void Fire_140D0D140(Output*, const Variant&, Entity*, Entity*, float);
extern "C" void InitDamage_140C37840(Damage*);
extern "C" void Destroy_140DF2DB0(Entity*, Entity*, Damage*);

static FORCEINLINE void SetDamageMode(Entity* self, byte mode)
{
    _ReadBarrier();
    if (self->damageMode != mode)
    {
        short index = self->index;
        if (index != -1)
            _InterlockedOr16(globals_14D4EC368->flags + 32 + index, 0x200);
        self->damageMode = mode;
    }
}

static FORCEINLINE void UpdateHealth(Entity* self, int health, Entity* attacker, int offset)
{
    self->health.Set(health);
    if (!self->maximum.value)
        self->maximum.Set(1);
    float ratio = float(self->health.value) / float(self->maximum.value);
    if (ratio < 0.f)
        ratio = 0.f;
    else if (ratio > 1.f)
        ratio = 1.f;
    Output* output = reinterpret_cast<Output*>(reinterpret_cast<byte*>(self) + offset);
    output->value.scalar = ratio;
    output->value.type = 1;
    // The health output always carries a floating-point fraction.
    Variant value(output->value);
    value.type = 1;
    Fire_140D0D140(output, value, attacker, self, 0.f);
}
}

// @decomp va=0x140df2b50 size=318 symbol=UpdateDamageHealth_140DF2B50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateDamageHealth_140DF2B50(Entity* self, int health, Entity* attacker)
{
    if (health != self->health.value)
    {
        UpdateHealth(self, health, attacker, 0x1220);
        if (self->health.value <= 0)
        {
            Damage damage;
            InitDamage_140C37840(&damage);
            damage.source = self->handle;
            Destroy_140DF2DB0(self, attacker, &damage);
            return false;
        }
    }
    return true;
}

// @decomp va=0x140d4bbd0 size=495 symbol=UpdateBreakableHealth_140D4BBD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateBreakableHealth_140D4BBD0(Entity* self, int health, Entity* attacker)
{
    if (health != self->health.value)
    {
        UpdateHealth(self, health, attacker, 0xba0);
        if (self->health.value <= 0)
        {
            if (self->state != 7)
            {
                self->attacker = attacker ? attacker->handle : ~0u;
                reinterpret_cast<void(*)(Entity*)>(self->methods[0x8a0 / 8])(self);
            }
            return false;
        }
        if (self->options & 1)
        {
            SetDamageMode(self, 0);
            self->flags.Set(self->flags.value & ~0x800);
        }
        else
        {
            SetDamageMode(self, 2);
            self->flags.Set(self->flags.value | 0x800);
        }
    }
    return true;
}
