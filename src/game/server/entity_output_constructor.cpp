#include "tier0/platform.h"

namespace
{
struct Methods;
struct Output
{
    Methods* volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;

    FORCEINLINE void Init(Methods* table, int initial)
    {
        value = initial;
        handle = -1;
        type = initial;
        methods = table;
    }
};

struct Entity
{
    Methods* methods;
    byte body[0xb08];
    Methods* volatile secondary;
    byte padB18[4];
    volatile int index;
    byte padB20[0x58];
    Output first;
    Output second;
};
static_assert(offsetof(Entity, second) == 0xba0, "Output layout");

extern "C" Methods g_methods_141519788;
extern "C" Methods g_methods_141520D20;
extern "C" Methods g_methods_1414DA970;
extern "C" Methods g_methods_141526F10;
extern "C" void BaseEntCtorFlag_140CE3770(Entity*, bool);
}

// @decomp va=0x140d858c0 symbol=ConstructEntity_140D858C0 status=cleaned name=ConstructEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* ConstructEntity_140D858C0(void* storage)
{
    auto* entity = static_cast<Entity*>(storage);
    BaseEntCtorFlag_140CE3770(entity, false);
    entity->methods = &g_methods_141519788;
    entity->secondary = &g_methods_141520D20;
    entity->index = -1;
    entity->first.Init(&g_methods_1414DA970, 0);
    entity->second.Init(&g_methods_141526F10, 0);
    return entity;
}
