#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct Visual { byte pad[0x1300]; bool dirty; };
struct Target { byte pad[0x2a80]; Visual* visual; };
struct Entry { Target* entity; unsigned serial; byte pad[20]; };
struct Slots { byte pad[0x44]; unsigned handles[2]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x848/8];
        Slots* (*SlotsFor)(Entity*);
    }* methods;
    byte pad[0xc8 - 8];
    unsigned handles[2];
    bool dirty[2];
};
struct Value { void* object; unsigned unused; u16 flags, type; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void* g_CallbackA_141723278;
extern "C" void* g_CallbackB_141723298;
extern "C" void* g_Script_14D4D9700;
extern "C" void* GetScriptObject_1407D9330(Entity*);
extern "C" void CallScript_141055BF0(void*, void*, Value*, int, void*, void*);
static FORCEINLINE void Invalidate(const unsigned& id)
{
    if (id == ~0u)
        return;
    Entry& entry = g_Entities_141F33F58[id & 0xffff];
    if (entry.serial == (id >> 16) && entry.entity && entry.entity->visual)
        entry.entity->visual->dirty = true;
}
}

// @decomp va=0x1407d44a0 symbol=HandleSlotEvent_1407D44A0 status=cleaned name=HandleSlotEvent subsys=animation
extern "C" DECOMP_NOINLINE void HandleSlotEvent_1407D44A0(Entity* self, int event)
{
    void* callback = nullptr;
    switch (event)
    {
    case 99:
    case 100:
    {
        unsigned i = event - 99;
        Invalidate(self->handles[i]);
        self->handles[i] = ~0u;
        return;
    }
    case 101:
    case 102:
    {
        unsigned i = event - 101;
        Invalidate(self->handles[i]);
        Invalidate(self->methods->SlotsFor(self)->handles[i]);
        self->handles[i] = ~0u;
        self->dirty[i] = true;
        return;
    }
    case 107:
        callback = g_CallbackA_141723278;
        break;
    case 108:
        callback = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_CallbackB_141723298))));
        break;
    default:
        return;
    }
    if (callback)
    {
        Value arg;
        void* object = GetScriptObject_1407D9330(self);
        arg.type = 35;
        arg.flags = 0;
        arg.object = object;
        CallScript_141055BF0(g_Script_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
}

