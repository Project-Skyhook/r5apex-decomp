// Server AI sleep.
#include "tier0/platform.h"

namespace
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
struct Schedule { byte pad[0xb8]; };
struct NPC
{
    struct Methods
    {
        void* slots[400];
        int (*TranslateSchedule)(NPC*, int);
    }* methods;
    byte pad[0x61e8 - 8];
    Output onSleep;
};
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void AddFlag_140B59DB0(NPC*, int);
extern "C" void Stop_140EDD280(NPC*);
extern "C" Schedule g_Schedules_165C4EF30[];
extern "C" void SetSchedule_140EC7720(NPC*, Schedule*);
}

// @decomp va=0x140e8fb80 symbol=Sleep_140E8FB80 status=cleaned name=Sleep subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Sleep_140E8FB80(NPC* npc)
{
    AddFlag_140B59DB0(npc, 0x20);
    Stop_140EDD280(npc);
    Schedule* schedule = &g_Schedules_165C4EF30[npc->methods->TranslateSchedule(npc, 89)];
    if (schedule)
        SetSchedule_140EC7720(npc, schedule);
    Variant value;
    Fire_140D0D140(&npc->onSleep, value, npc, npc, 0.0f);
}
