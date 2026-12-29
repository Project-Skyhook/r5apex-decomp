// Server AI NPC tag reader, slot release, and motor reset helpers.
#include "tier0/platform.h"
#include <string.h>

namespace AITags
{
struct Vector { float x, y, z; };
extern Vector zero_167215060;
struct Entity
{
    void** methods;
    byte pad[0x234 - 8];
    u32 flags;
    byte pad2[0xdc3 - 0x238];
    byte turning;
    byte pad3[0x59b7 - 0xdc4];
    byte pending;
    byte pad4[0x5ca0 - 0x59b8];
    int state;
    Vector target;
    byte active;
    byte pad5[0x5dd0 - 0x5cb1];
    void* owner;
    byte pad6[8];
    int slot;
    byte pad7[0x63ff - 0x5de4];
    byte moving;
};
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
struct Motor { void** methods; Entity* npc; byte pad[8]; int mode; };
struct Reader { void** methods; };
struct Bits { u32 words[3]; };
struct Slots { int count; u32 words[3]; };
extern void* table_165DB0F00;
extern int Lookup_140C95E10(void*, const char*);
extern Slots* GetSlots_140CA5FE0(void*, void*);
}
using namespace AITags;

// @decomp va=0x140eb6d00 symbol=AI_ReadTags_140EB6D00 status=cleaned name=AI_ReadTags subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReadTags_140EB6D00(void*, Reader* reader, Bits* result)
{
    if (result)
        memset(result, 0, sizeof(*result));
    using Read = void (*)(Reader*, char*, int, int);
    char token[256];
    reinterpret_cast<Read>(reader->methods[20])(reader, token, sizeof(token), 0);
    while (*token)
    {
        int bit = Lookup_140C95E10(table_165DB0F00, token);
        if (bit != -1)
            result->words[s64(bit) >> 5] |= 1 << (bit & 31);
        reinterpret_cast<Read>(reader->methods[20])(reader, token, sizeof(token), 0);
    }
}

// @decomp va=0x140edd280 symbol=AI_ReleaseSlot_140EDD280 status=cleaned name=AI_ReleaseSlot subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReleaseSlot_140EDD280(Entity* self)
{
    if (self->owner && self->slot)
    {
        int slot = self->slot;
        using GetTarget = void* (*)(Entity*);
        auto target = reinterpret_cast<GetTarget>(self->methods[127])(self);
        if (target && slot)
        {
            auto slots = GetSlots_140CA5FE0(self->owner, target);
            slots->words[s64(slot) >> 5] &= ~(1 << (slot & 31));
        }
    }
    self->slot = 0;
}

// @decomp va=0x140f0fd70 symbol=AI_ResetMotor_140F0FD70 status=cleaned name=AI_ResetMotor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ResetMotor_140F0FD70(Motor* self)
{
    auto npc = self->npc;
    npc->active = 0;
    npc->state = 0;
    npc->target.x = zero_167215060.x;
    npc->target.y = zero_167215060.y;
    npc->target.z = zero_167215060.z;
    self->npc->moving = 0;
    self->npc->turning = 0;
    self->npc->pending = 0;
    npc = self->npc;
    self->mode = 5;
    Change(&npc->flags, npc->flags & ~(1u << 19));
}
