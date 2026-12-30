// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityInputs
{
struct DirtyTable
{
    byte reserved[0x40];
    short flags[0x8000];
};

struct Globals
{
    byte header[0x10];
    float curtime;
    byte state[0x78 - 0x14];
    DirtyTable* dirty;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Input
{
    byte header[0x10];
    float value;
    byte data[0x24 - 0x14];
    int type;

    FORCEINLINE float Float() const { return type == 1 ? value : 0.0f; }
};

struct Entity
{
    byte base[0x58];
    short index;

    FORCEINLINE void MarkDirty()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->dirty->flags[index], 0x200);
    }

    template <class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            MarkDirty();
            field = value;
        }
    }

    byte state[0xe0 - 0x5a];
    u8 red, green, blue;
    byte render[0x4c4 - 0xe3];
    int visibilityFlags;
    byte collision[0x5ac - 0x4c8];
    int passThroughThickness;
    float passThroughDirection;
};

struct Beam : Entity
{
    byte effects[0xb84 - 0x5b4];
    float width, endWidth;
};

struct CombatCharacter : Entity
{
    byte combat[0x15d8 - 0x5b4];
    int sharedEnergy, maxSharedEnergy;
    byte regen[8];
    float regenRate;
};

extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void EntDB3_SubAmmoAndStamp(CombatCharacter*, int);
extern "C" void SetNetRGBNV(Entity*, int, int, int);

// @decomp va=0x140b617f0 symbol=Method_140B617F0 status=cleaned name=SetPassThroughThickness subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B617F0(Entity* self, int value)
{
    self->Set(self->passThroughThickness, value);
}

// @decomp va=0x140b61830 symbol=Method_140B61830 status=cleaned name=SetPassThroughDirection subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B61830(Entity* self, float value)
{
    self->Set(self->passThroughDirection, value);
}

// @decomp va=0x140b61880 symbol=Method_140B61880 status=cleaned name=SetVisibilityFlags subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B61880(Entity* self, int value)
{
    self->MarkDirty();
    self->visibilityFlags = value;
}

// @decomp va=0x140b59060 symbol=Method_140B59060 status=cleaned name=AddSharedEnergy subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B59060(CombatCharacter* self, int value)
{
    if (value < 0)
        return DevWarning_8ddb70("Energy must be positive to add energy. Tried to add %i energy\n", value);
    const int total = self->sharedEnergy + value;
    self->Set(self->sharedEnergy, self->maxSharedEnergy < total ? self->maxSharedEnergy : total);
}

// @decomp va=0x140b590c0 symbol=Method_140B590C0 status=cleaned name=TakeSharedEnergy subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B590C0(CombatCharacter* self, int value)
{
    if (value < 0)
        return DevWarning_8ddb70("Energy must be positive to take energy. Tried to take %i energy\n", value);
    EntDB3_SubAmmoAndStamp(self, value);
}

// @decomp va=0x140b590e0 symbol=Method_140B590E0 status=cleaned name=SetSharedEnergyTotal subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B590E0(CombatCharacter* self, int value)
{
    if (value < 0)
        return DevWarning_8ddb70("Total Energy must be positive. Gave %i energy\n", value);
    self->Set(self->maxSharedEnergy, value);
}

// @decomp va=0x140b59130 symbol=Method_140B59130 status=cleaned name=SetSharedEnergyRegenRate subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B59130(CombatCharacter* self, float value)
{
    self->Set(self->regenRate, value);
}

// @decomp va=0x140b6f7f0 symbol=InputWidth_140B6F7F0 status=cleaned name=InputWidth subsys=particles
extern "C" DECOMP_NOINLINE void InputWidth_140B6F7F0(Beam* self, const Input* input)
{
    float value = input->Float();
    self->Set(self->width, 102.3f < value ? 102.3f : value);
    value = input->Float();
    self->Set(self->endWidth, 102.3f < value ? 102.3f : value);
}

// @decomp va=0x140b6f8b0 symbol=InputColorRed_140B6F8B0 status=cleaned name=InputColorRed subsys=particles
extern "C" DECOMP_NOINLINE void InputColorRed_140B6F8B0(Entity* self, const Input* input)
{
    const float value = input->Float();
    const float clamped = value < 0.0f ? 0.0f : (255.0f < value ? 255.0f : value);
    SetNetRGBNV(self, static_cast<int>(clamped), self->green, self->blue);
}

// @decomp va=0x140b6f8f0 symbol=InputColorGreen_140B6F8F0 status=cleaned name=InputColorGreen subsys=particles
extern "C" DECOMP_NOINLINE void InputColorGreen_140B6F8F0(Entity* self, const Input* input)
{
    const float value = input->Float();
    const float clamped = value < 0.0f ? 0.0f : (255.0f < value ? 255.0f : value);
    SetNetRGBNV(self, self->red, static_cast<int>(clamped), self->blue);
}

// @decomp va=0x140b6f930 symbol=InputColorBlue_140B6F930 status=cleaned name=InputColorBlue subsys=particles
extern "C" DECOMP_NOINLINE void InputColorBlue_140B6F930(Entity* self, const Input* input)
{
    const float value = input->Float();
    const float clamped = value < 0.0f ? 0.0f : (255.0f < value ? 255.0f : value);
    SetNetRGBNV(self, self->red, self->green, static_cast<int>(clamped));
}
} // namespace EntityInputs
