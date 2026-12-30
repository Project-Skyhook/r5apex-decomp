#include "tier0/platform.h"

namespace
{
struct Argument
{
    union
    {
        void* entity;
        bool flag;
        int number;
    };
    int reserved;
    u16 flags;
    u16 type;
};
extern "C" void CallScript_141055BF0(void*, void*, Argument*, int, void*, void*);
extern "C" void* g_ScriptVM_14D4D9700;
}

// @decomp va=0x140709cf0 symbol=CallEntityEvent_140709CF0 status=cleaned name=CallEntityEvent subsys=client_entities
extern "C" DECOMP_NOINLINE void CallEntityEvent_140709CF0(void*, void* callback, void*, void*, int, void* first, void* second, void* third, bool flag, int number)
{
    Argument args[5];
    args[0].flags = 0;
    args[1].flags = 0;
    args[2].flags = 0;
    args[3].flags = 0;
    args[3].entity = nullptr;
    args[4].flags = 0;
    args[4].entity = nullptr;
    args[0].entity = first;
    args[0].type = 0x23;
    args[1].entity = second;
    args[1].type = 0x23;
    args[2].entity = third;
    args[2].type = 0x23;
    args[3].type = 0x6;
    args[3].flag = flag;
    args[4].type = 0x5;
    args[4].number = number;
    CallScript_141055BF0(g_ScriptVM_14D4D9700, callback, args, 5, nullptr, nullptr);
}

// @decomp va=0x1408eb590 symbol=CallWithEntities_1408EB590 status=cleaned name=CallWithEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void CallWithEntities_1408EB590(void* vm, void* callback, void*, void*, int, void* first, void* second, void* third, void* fourth)
{
    Argument args[4];
    args[0].flags = 0;
    args[1].flags = 0;
    args[2].flags = 0;
    args[3].flags = 0;
    args[0].entity = first;
    args[0].type = 0x23;
    args[1].entity = second;
    args[1].type = 0x23;
    args[2].entity = third;
    args[2].type = 0x23;
    args[3].entity = fourth;
    args[3].type = 0x23;
    CallScript_141055BF0(vm, callback, args, 4, nullptr, nullptr);
}
