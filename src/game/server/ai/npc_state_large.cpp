// Server AI NPC slot setter and state toggle helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace NPCState
{
struct Globals { byte pad[0x78]; byte* records; };
extern Globals* globals_14D4EC368;
extern void* vm_14D4EA680;
struct Text { byte header[9]; char data[0x117]; };
extern Text* Format_140222110(Text*, const char*, ...);
extern void Error_141057610(void*, const char*);
struct Entity
{
    void** methods;
    byte pad[0x50];
    short index;
    byte pad2[0x234 - 0x5a];
    unsigned flags;
    byte pad3[0x5bfc - 0x238];
    unsigned state;
    byte pad4[0xb8];
    unsigned extra;
    byte pad5[0x64b0 - 0x5cbc];
    int slot;
};
extern void Assign_140D07440(Entity*, void*);
static FORCEINLINE void Change(unsigned* flags, u32 value)
{
    if (*flags != value)
    {
        auto self = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(flags) - 0x234);
        using Notify = void (*)(Entity*, u32*);
        reinterpret_cast<Notify>(self->methods[223])(self, flags);
        *flags = value;
    }
}
}
using namespace NPCState;

// @decomp va=0x140ebccc0 symbol=AI_SetSlot_140EBCCC0 status=cleaned name=AI_SetSlot subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetSlot_140EBCCC0(Entity* self, void* target, int slot)
{
    if (unsigned(slot) <= 3)
    {
        Assign_140D07440(self, target);
        if (self->slot != slot)
        {
            if (self->index != -1)
                _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->records + 0x40) + self->index, 0x200);
            self->slot = slot;
        }
    }
    else
    {
        Text text;
        auto message = Format_140222110(&text, "invalid slot %d not in range 0 to %d\n", slot, 3);
        Error_141057610(vm_14D4EA680, message->data);
    }
}

// @decomp va=0x140ec02e0 symbol=AI_ToggleState_140EC02E0 status=cleaned name=AI_ToggleState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ToggleState_140EC02E0(Entity* self, bool enabled)
{
    if (enabled)
    {
        self->state |= 1u << 24;
        _ReadWriteBarrier();
        Change(&self->flags, self->flags | 0x400);
        self->extra |= 0x400;
    }
    else
    {
        self->state &= ~(1u << 24);
        _ReadWriteBarrier();
        Change(&self->flags, self->flags & ~0x400u);
        self->extra &= ~0x400u;
    }
}
