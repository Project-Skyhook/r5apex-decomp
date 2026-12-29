// Source Engine: Assigns or updates a smart-ammo tracked target slot and weight.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u) return nullptr;
    {
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

struct Weapon
{
    byte pad[0x1458];
    int count;
    unsigned targets[8];
    volatile float weights[8];
};

extern "C" void ScriptError_1408DDB70(const char*);
}

// @decomp va=0x140a54fa0 symbol=SmartAmmo_SetTarget_140A54FA0 status=cleaned name=SmartAmmo_SetTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SmartAmmo_SetTarget_140A54FA0(Weapon* self, byte* target, float weight)
{
    if (!target)
    {
        ScriptError_1408DDB70("SmartAmmo_Script_SetTarget: invalid target");
        return;
    }

    int i = 0;
    for (; i < self->count; ++i)
    {
        if (target == Resolve(self->targets[i]))
        {
            self->weights[i] = weight;
            return;
        }
    }

    if (i < 8)
    {
        self->targets[i] = *reinterpret_cast<unsigned*>(target + 8);
        self->weights[i] = weight;
        ++self->count;
    }
}
