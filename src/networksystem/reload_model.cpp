// @decomp-ltcg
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
extern "C" NetworkGroup* volatile g_NetworkGroup_1634F13D8;
extern "C" byte g_NetworkState_1634E13D8;
}


static DECOMP_NOINLINE void DispatchNetworkGroup_1403139B0(const void*, NetworkGroup* target)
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

struct NetCmdArg
{
    u8 pad00[0x04];
    s32 argc;           // +0x04
    u8 pad08[0x410];
    const char* argv0;  // +0x418
};

extern "C" s32 __fastcall V_stricmp_140466D30(const char* a, const char* b);

// @decomp va=0x140313a20 symbol=NetCmd_ReloadModel status=cleaned name=sub_140313a20 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetCmd_ReloadModel(const NetCmdArg* args)
{
    if (args->argc == 2)
        V_stricmp_140466D30(args->argv0, "model");
    DispatchNetworkGroup_1403139B0(args, g_NetworkGroup_1634F13D8);
}
