// Server script entity.
#include "vscript/script_instance.h"
using namespace ScriptBinding;

extern SQTypeTag g_entityClass_1423A29D0;
extern void Apply_140E3DD30(void*, void*, const char*);
extern void Apply_140E3DA80(void*, void*, const char*, bool);
extern void Apply_140DD4720(void*, void*, bool);
extern void Apply_140DD8480(void*, int, int);
extern void Apply_140CFA4A0(void*, int, int);

// @decomp va=0x140e717b0 symbol=ScriptEntity_140E717B0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E717B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Apply_140DD8480(receiver, 10, 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e767d0 symbol=ScriptEntity_140E767D0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E767D0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Apply_140CFA4A0(receiver, 2, 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e74fd0 symbol=ScriptEntity_140E74FD0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E74FD0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    int flag = vm->args[2].integer;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140DD4720(receiver, other, flag != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e65570 symbol=ScriptEntity_140E65570 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E65570(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DD30(receiver, other, name + 0x40);
    return Finish(vm, 0);
}

// @decomp va=0x140e655f0 symbol=ScriptEntity_140E655F0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E655F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DA80(receiver, other, name + 0x40, true);
    return Finish(vm, 0);
}

// @decomp va=0x140e65670 symbol=ScriptEntity_140E65670 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E65670(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DA80(receiver, other, name + 0x40, false);
    return Finish(vm, 0);
}
