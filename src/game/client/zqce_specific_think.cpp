// Client entities: invokes a specific physics think callback with timing checks.
// @decomp-ltcg
extern "C" __declspec(selectany) int _fltused = 0x9875;
// @decomp-flags /d2SSAOptimizer- /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientEntityThink
{
struct __multiple_inheritance Entity;
using Method = void (Entity::*)();
static_assert(sizeof(Method) == 16, "member pointer");
struct alignas(16) ThinkFn { Method method; s64 reserved; };
struct alignas(8) Context
{
    byte think[16];
    byte pad[20];
    int next, last;
};
struct Base { void* methods; };
struct Interface { void* table; };
struct Entity : Base, Interface
{
    byte data[0x48];
    u32 flags;
    byte pad[0x50c - 0x5c];
    int next;
    byte pad2[0x74c - 0x510];
    int last;
    byte pad3[0x788 - 0x750];
    Context* contexts;
    s64 capacity, growSize;
    int count;
};
struct Globals
{
    byte data[0x10];
    float curtime;
    byte pad[0x40 - 0x14];
    int tick;
    float interval;
};
struct ConVar
{
    byte data[0x68];
    float value;
};
extern "C" Globals* g_GlobalVars_14171F448;
extern "C" ConVar* g_ThinkLimit_14232C938;
extern "C" double PlatTime_140466C00();
extern "C" void SetNextThink_1407D7290(Entity*, float, const char*);

static FORCEINLINE void CheckHasThink(Entity* self)
{
    if (static_cast<byte>(self->flags >> 22) & 1)
        return;
    if (self->next >= 0)
        return;
    for (int i = 0; i < self->count; ++i)
        if (self->contexts[i].next >= 0)
            return;
    self->flags |= 1 << 22;
}

static FORCEINLINE void CallThink(Entity* self, const ThinkFn& function)
{
    ThinkFn copy = function;
    Method& think = copy.method;
    float limit = g_ThinkLimit_14232C938->value;
    if (limit != 0.f)
        PlatTime_140466C00();
    if (think)
        (self->*think)();
    if (limit != 0.f)
        PlatTime_140466C00();
}

// @decomp va=0x14084ece0 symbol=PhysicsRunSpecificThink_14084ECE0 status=cleaned name=PhysicsRunSpecificThink subsys=client_entities
extern "C" DECOMP_NOINLINE bool PhysicsRunSpecificThink_14084ECE0(Entity* self, int index, ThinkFn think)
{
    int next = index < 0 ? self->next : self->contexts[index].next;
    if (next <= 0 || next > g_GlobalVars_14171F448->tick)
        return true;
    if (index < 0)
        SetNextThink_1407D7290(self, -1.f, nullptr);
    else
        self->contexts[index].next = -1;
    CheckHasThink(self);
    CallThink(self, think);
    float time = g_GlobalVars_14171F448->curtime;
    _ReadWriteBarrier();
    int tick = time == -1.f ? -1 : int(time / g_GlobalVars_14171F448->interval + 0.5f);
    if (index < 0)
        self->last = tick;
    else
        self->contexts[index].last = tick;
    return !(self->flags & 1);
}
}

