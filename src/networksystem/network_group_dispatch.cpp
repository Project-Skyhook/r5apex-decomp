#include "tier0/platform.h"

namespace
{
struct NetworkGroup;
struct GroupMethods
{
    byte pad00[0x18];
    int (*Count)(NetworkGroup*);
    byte pad20[0x30];
    void (*Reset)(NetworkGroup*, int);
};
struct NetworkGroup
{
    GroupMethods* methods;
};
extern "C" NetworkGroup* g_NetworkGroup_1634F13D8;
extern "C" byte g_NetworkState_1634E13D8;
}

// @decomp va=0x1403139b0 symbol=Net_DispatchSubItems status=cleaned name=Net_DispatchSubItems subsys=network
extern "C" DECOMP_NOINLINE void Net_DispatchSubItems(void*, NetworkGroup* target)
{
    if (!target)
        return;

    void* matched = (target != g_NetworkGroup_1634F13D8) ? nullptr : &g_NetworkState_1634E13D8;
    if (!matched)
        return;
    int n = target->methods->Count(target);
    for (int i = 0; i < n; ++i)
        target->methods->Reset(target, i);
}
