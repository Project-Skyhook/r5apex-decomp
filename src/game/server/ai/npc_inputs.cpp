// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace NPCInputs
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
};

struct NPC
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

    byte state[0xd8 - 0x5a];
    static constexpr u32 DisableAimAssist = 0x400u;
    u32 networkFlags;
    byte ai[0x5c48 - 0xdc];
    struct Navigator
    {
        byte state[0xc4];
        float speedScale;
    }* navigator;
};

// @decomp va=0x140eb9290 symbol=Input_140EB9290 status=cleaned name=InputDisableAimAssist subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Input_140EB9290(NPC* self)
{
    self->Set(self->networkFlags, self->networkFlags | NPC::DisableAimAssist);
}

// @decomp va=0x140eb92e0 symbol=Input_140EB92E0 status=cleaned name=InputEnableAimAssist subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Input_140EB92E0(NPC* self)
{
    self->Set(self->networkFlags, self->networkFlags & ~NPC::DisableAimAssist);
}

// @decomp va=0x140eb9330 symbol=Input_140EB9330 status=cleaned name=InputSetMoveSpeedScale subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Input_140EB9330(NPC* self, const Input* input)
{
    if (input->type == 1 && input->value > 0.0f)
        self->navigator->speedScale = input->value;
}
} // namespace NPCInputs
