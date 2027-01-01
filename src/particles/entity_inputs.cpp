// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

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
    byte timing[0x28 - 0x14];
    float gameTime;
    byte state[0x78 - 0x2c];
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
    byte render[0x21c - 0xe3];
    u32 highlightTeams;
    byte highlight[0x4a0 - 0x220];
    u32 phaseFlags;
    byte visibility[0x4c4 - 0x4a4];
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
    int lockoutThreshold;
    byte regen[4];
    float regenRate;
    float nextRegen;
    float penaltyEnd;
};

struct Player : CombatCharacter
{
    byte movement[0x695d - 0x15f4];
    bool activateJetpack;
    byte equipment[0x7a88 - 0x695e];
    int survivalArmor, survivalHelmet;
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

// @decomp va=0x140b611e0 symbol=Method_140B611E0 status=cleaned name=SetForceVisibleInPhaseShift subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B611E0(Entity* self, bool enabled)
{
    if (enabled)
        self->Set(self->phaseFlags, self->phaseFlags | 1u);
    else
        self->Set(self->phaseFlags, self->phaseFlags & ~1u);
}

// @decomp va=0x140b61230 symbol=Method_140B61230 status=cleaned name=SetSeeOtherNonShifters subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B61230(Entity* self, bool enabled)
{
    if (enabled)
        self->Set(self->phaseFlags, self->phaseFlags | 2u);
    else
        self->Set(self->phaseFlags, self->phaseFlags & ~2u);
}

// @decomp va=0x140b61280 symbol=Method_140B61280 status=cleaned name=SetCanBeAimAssistTrackedWhilePhased subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B61280(Entity* self, bool enabled)
{
    if (enabled)
        self->Set(self->phaseFlags, self->phaseFlags | 4u);
    else
        self->Set(self->phaseFlags, self->phaseFlags & ~4u);
}

// @decomp va=0x140b5ad70 symbol=Method_140B5AD70 status=cleaned name=HighlightSetTeamBitField subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B5AD70(Entity* self, u32 teams)
{
    self->Set(self->highlightTeams, teams);
}

// @decomp va=0x140b59240 symbol=Method_140B59240 status=cleaned name=SetSharedEnergyLockoutThreshold subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B59240(CombatCharacter* self, int value)
{
    self->Set(self->lockoutThreshold, value > -1 ? value : -1);
}

// @decomp va=0x140becfd0 symbol=Method_140BECFD0 status=cleaned name=SetActivateJetpack subsys=particles
extern "C" DECOMP_NOINLINE void Method_140BECFD0(Player* self, bool value)
{
    self->Set(self->activateJetpack, value);
}

// @decomp va=0x140bfd820 symbol=Method_140BFD820 status=cleaned name=SetSurvivalArmorType subsys=particles
extern "C" DECOMP_NOINLINE void Method_140BFD820(Player* self, int value)
{
    self->Set(self->survivalArmor, value);
}

// @decomp va=0x140bfd860 symbol=Method_140BFD860 status=cleaned name=SetSurvivalHelmetType subsys=particles
extern "C" DECOMP_NOINLINE void Method_140BFD860(Player* self, int value)
{
    self->Set(self->survivalHelmet, value);
}

extern "C" bool CanUseJetpack_140BEC190(Player*, const Vector*);

// @decomp va=0x140becfc0 symbol=Method_140BECFC0 status=cleaned name=CanUseJetpack subsys=particles
extern "C" DECOMP_NOINLINE bool Method_140BECFC0(Player* self, const Vector* velocity)
{
    return CanUseJetpack_140BEC190(self, velocity);
}
} // namespace EntityInputs
