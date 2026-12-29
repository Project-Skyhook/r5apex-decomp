#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script binding: weapon precache entry point.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

namespace ClientScriptOps
{
struct DamageDef
{
    const char* name;
    char subName[0x10c];
    u8 flag;
    u8 reserved[11];
};

extern DamageDef* definitions_164C68CE0;
extern int definitionCount_164C68CF8;
extern bool PrecacheWeapon_1405C37E0(const char*);
extern void RaiseError_1408DDB70(const char*, ...);
extern void PushString_141061A50(VM*, const char*, int);
extern void PushAsset_141061B50(VM*, const char*, int);
extern const char** GetIndexedAsset_14087A790(void*, const char**, int);

static FORCEINLINE int GetInteger(const Value* arg)
{
    return arg->type == 0x05000002 ? arg->integer : int(arg->number);
}

static FORCEINLINE int Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int PushAsset(VM* vm, const char* name)
{
    int result = -1;
    PushAsset_141061B50(vm, name, result);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        result = 1;
    else
        SQ_HandleError_141055B50(shared->errorHandler, vm);
    return result;
}
}
using namespace ClientScriptOps;

// @decomp va=0x1408f9d40 symbol=SQ_Client_PrecacheWeapon status=cleaned name=SQ_Client_PrecacheWeapon subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_PrecacheWeapon(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    if (!name || name[0] == '\0')
    {
        RaiseError_1408DDB70("Null weapon name\n");
    }
    else if (!PrecacheWeapon_1405C37E0(name))
    {
        RaiseError_1408DDB70("Couldn't precache '%s'.\n", name);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1408fa570 symbol=SQ_Client_GetDamageDefFlag status=cleaned name=SQ_Client_GetDamageDefFlag subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_GetDamageDefFlag(VM* vm)
{
    s32 idx = GetInteger(&vm->args[1]);
    DamageDef* item;
    if (idx < 1 || idx >= definitionCount_164C68CF8)
    {
        RaiseError_1408DDB70("Invalid damage def id %d", idx);
        item = &definitions_164C68CE0[0];
    }
    else
    {
        item = &definitions_164C68CE0[idx];
    }
    SQ_PushBool_141061CD0(vm, item->flag);
    return Finish(vm, 1);
}

// @decomp va=0x1408fa610 symbol=SQ_Client_GetDamageDefName status=cleaned name=SQ_Client_GetDamageDefName subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_GetDamageDefName(VM* vm)
{
    s32 idx = GetInteger(&vm->args[1]);
    DamageDef* item;
    if (idx < 1 || idx >= definitionCount_164C68CF8)
    {
        RaiseError_1408DDB70("Invalid damage def id %d", idx);
        item = &definitions_164C68CE0[0];
    }
    else
    {
        item = &definitions_164C68CE0[idx];
    }
    PushString_141061A50(vm, item->subName, -1);
    return Finish(vm, 1);
}

// @decomp va=0x1408fd190 symbol=SQ_Client_GetIndexedAsset status=cleaned name=SQ_Client_GetIndexedAsset subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_GetIndexedAsset(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    s32 idx = GetInteger(&vm->args[1]);
    const char* outStr;
    const char** res = GetIndexedAsset_14087A790(ent, &outStr, idx);
    return PushAsset(vm, *res);
}
