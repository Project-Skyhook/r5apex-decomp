// Engine: Implements the "toggle" console command to flip or cycle a ConVar value.

#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

extern "C" char g_Global_141324120[];

struct ConArgs
{
    u32 pad0;
    int argc;
    u8 pad8[0x408];
    const char* argv[16];

    __forceinline const char* Arg(int i) const
    {
        return (i >= 0 && i < argc) ? argv[i] : g_Global_141324120;
    }
};

struct ConVarData
{
    u8 pad0[0x58];
    const char* strValue;
    u8 pad60[0x0C];
    int intValue;
};

struct ConVarVtbl
{
    void* slot0;
    void (*SetValueInt)(void*, int);
    void* slot2;
    void (*SetValueStr)(void*, const char*);
};

struct ConCommandBaseVtbl
{
    void* slot0[2];
    bool (*IsFlagSet)(void*, u32);
};

struct ConCommandBase
{
    ConCommandBaseVtbl* vtable;
    u8 pad8[0x30];
    u32 flags;
    u32 pad3C;
    ConVarVtbl* cvVtbl;
    ConVarData* parent;
};

struct ICvarVtbl
{
    void* slots[16];
    ConCommandBase* (*FindCommandBase)(void*, const char*);
};

struct ICvar
{
    ICvarVtbl* vtable;
};

extern "C" ICvar* g_Global_14D40B348;
extern "C" int g_Global_14180A128;
extern "C" ConVarData* g_Global_1418450E8;
extern "C" u8 g_Global_14B37B885;
extern "C" int g_Global_14B37BE40;
extern "C" int g_Global_16073AE08;
extern "C" void sub_140470890(ConCommandBase* var);

// @decomp va=0x1402137c0 symbol=Func_1402137C0 status=cleaned name=Toggle_f subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402137C0(void* unused, ConArgs* args)
{
    int argc = args->argc;
    if (argc < 2)
        return;

    const char* name1 = (args->argc <= 1) ? g_Global_141324120 : args->argv[1];
    ConCommandBase* var = g_Global_14D40B348->vtable->FindCommandBase(g_Global_14D40B348, name1);

    const char* name2 = (args->argc <= 1) ? g_Global_141324120 : args->argv[1];
    ConCommandBase* check = g_Global_14D40B348->vtable->FindCommandBase(g_Global_14D40B348, name2);
    if (!check)
        return;
    if (check->vtable->IsFlagSet(check, 0x2u))
        return;
    if (check->vtable->IsFlagSet(check, 0x10u))
        return;
    if (check->vtable->IsFlagSet(check, 0x400000u) && g_Global_14180A128 >= 2)
        return;
    if (check->vtable->IsFlagSet(check, 0x4000u) && g_Global_1418450E8->intValue == 0 && !g_Global_14B37B885)
        return;
    if (check->vtable->IsFlagSet(check, 0x2000u) && g_Global_16073AE08 <= 0 && g_Global_14B37BE40 == 3 && g_Global_14180A128 >= 2)
        return;

    if (argc == 2)
    {
        var->cvVtbl->SetValueInt(&var->cvVtbl, var->parent->intValue == 0);
    }
    else
    {
        int i;
        for (i = 2; i < argc; ++i)
        {
            const char* cur = args->Arg(i);
            const char* val;
            if (var->flags & 0x1000u)
                val = "FCVAR_NEVER_AS_STRING";
            else
                val = var->parent->strValue ? var->parent->strValue : g_Global_141324120;

            if (strcmp(val, cur) == 0)
                break;
        }

        ++i;
        if (i >= argc)
            i = 2;

        const char* nextStr = args->Arg(i);
        var->cvVtbl->SetValueStr(&var->cvVtbl, nextStr);
    }

    sub_140470890(var);
}
