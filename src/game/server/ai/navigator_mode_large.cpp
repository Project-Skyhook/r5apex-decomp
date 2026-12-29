// Server AI navigator mode setter.
// @decomp-flags /volatile:iso
#include "tier0/platform.h"

namespace AINavMode
{
struct Vector { float x, y, z; };
extern Vector zero_167215060;
struct Navigator;
struct NPC
{
    void** methods;
    byte pad[0x234 - 8];
    u32 flags;
    byte pad2[0x5c28 - 0x238];
    Navigator* navigator;
    byte pad3[0x5ca0 - 0x5c30];
    int state;
    Vector target;
    byte active;
    byte pad4[0x5e02 - 0x5cb1];
    byte moving;
    byte pad5[0x63fd - 0x5e03];
    bool alternate;
};
struct Route
{
    byte pad[0x10];
    void* first;
    byte pad2[0x9c - 0x18];
    int count;
};
struct Navigator
{
    void** methods;
    NPC* owner;
    byte pad[8];
    int mode;
    bool reset, dirty;
    byte pad2[0x40 - 0x1e];
    Route* route;
};
static FORCEINLINE void Change(u32* flags, u32 value)
{
    if (*flags != value)
    {
        auto npc = reinterpret_cast<NPC*>(reinterpret_cast<byte*>(flags) - 0x234);
        using Update = void (*)(NPC*, u32*);
        reinterpret_cast<Update>(npc->methods[223])(npc, flags);
        *flags = value;
    }
}
}
using namespace AINavMode;

// @decomp va=0x140f11590 symbol=AI_SetNavMode_140F11590 status=cleaned name=AI_SetNavMode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetNavMode_140F11590(Navigator* self, int mode)
{
    self->mode = mode;
    if (mode != 5)
    {
        auto npc = self->owner;
        if (npc->state)
        {
            npc->active = 0;
            npc->state = 0;
            npc->target.x = zero_167215060.x;
            npc->target.y = zero_167215060.y;
            npc->target.z = zero_167215060.z;
        }
    }
    u32* flags = &self->owner->flags;
    if (!self->mode)
        Change(flags, *static_cast<volatile u32*>(flags) | (1u << 19));
    else
        Change(flags, *static_cast<volatile u32*>(flags) & ~(1u << 19));
}
