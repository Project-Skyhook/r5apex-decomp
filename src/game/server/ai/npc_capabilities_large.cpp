// Server AI NPC capability application and target capability checks.
#include "tier0/platform.h"
#include <intrin.h>

namespace AINPCCapabilities
{
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0xc8 - 0x5a];
    u32 flags;
    byte pad3[0x5980 - 0xcc];
    int* schedule;
    byte pad4[0x5b40 - 0x5988];
    int type;
    byte pad5[0x5bf8 - 0x5b44];
    u32 capabilities, options;
    byte pad6[0x5e28 - 0x5c00];
    NPC* target;
    byte pad7[0x10];
    byte active;
    byte pad8[0x63f3 - 0x5e41];
    bool enabled;
};
struct Settings
{
    byte pad[0x1917];
    bool bit2, reserved, bit3, bit0, bit1, bit25, bit23, reserved2, clearFlag;
    byte pad2[0x1a58 - 0x1920];
    bool allowed;
    byte pad3[8];
    bool bit10;
    byte pad4[0x1e10 - 0x1a62];
};
extern Settings* settings_165E4B850;
struct Changes { byte pad[0x40]; short words[65536]; };
struct Globals { byte pad[0x78]; Changes* changes; };
extern Globals* globals_14D4EC368;
extern void SetFlag_140B59DB0(NPC*, u32);
extern void* Query_140B54880(NPC*);
extern bool Check_140EC37D0(NPC*);

static FORCEINLINE void SetOption(NPC* self, bool enabled, u32 mask)
{
    self->options = enabled ? self->options | mask : self->options & ~mask;
}
}
using namespace AINPCCapabilities;

// @decomp va=0x140e989f0 symbol=AI_ApplyCapabilities_140E989F0 status=cleaned name=AI_ApplyCapabilities subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ApplyCapabilities_140E989F0(NPC* self)
{
    auto& settings = settings_165E4B850[self->type];
    SetOption(self, settings.bit2, 1u << 2);
    SetOption(self, settings.bit0, 1u << 0);
    SetOption(self, settings.bit1, 1u << 1);
    SetOption(self, settings.bit3, 1u << 3);
    SetOption(self, settings.bit25, 1u << 25);
    SetOption(self, settings.bit23, 1u << 23);
    if (settings.clearFlag)
    {
        if (self->flags & 0x800)
        {
            u32 flags = self->flags & ~0x800u;
            if (self->flags != flags)
            {
                if (self->index != -1)
                    _InterlockedOr16(&globals_14D4EC368->changes->words[self->index], 0x200);
                self->flags = flags;
            }
        }
    }
    else
        SetFlag_140B59DB0(self, 0x800);
    if (!settings.bit10)
        self->capabilities &= ~0x400u;
}

// @decomp va=0x140ea3ba0 symbol=AI_CheckTargetCapabilities_140EA3BA0 status=cleaned name=AI_CheckTargetCapabilities subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckTargetCapabilities_140EA3BA0(NPC* self)
{
    NPC* target = self->target;
    if (!(target->capabilities & 0x1800) || !target->enabled || !Query_140B54880(target))
        return false;
    if (self->active)
        return true;
    if (!(self->capabilities & 0x80) || (self->options & 0x200000) || !settings_165E4B850[self->type].allowed)
        return false;
    if (self->schedule)
    {
        int id = *self->schedule;
        if (id == 58)
            return false;
        if (id == 30)
            return false;
        if (id == 31)
            return false;
    }
    return Check_140EC37D0(self);
}
