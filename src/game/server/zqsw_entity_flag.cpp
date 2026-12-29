#include "vscript/script_instance.h"

namespace ServerFlagBinding
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void SetFlag_140CB6F80(void*, bool);
extern void ClearParent_140CFC360(void*);
extern void* FindClass_140D37170(float, void*, const char*);
extern void* FindSphere_140D37400(float, void*, const void*, float);
}
using namespace ServerFlagBinding;

// @decomp va=0x140d24e60 symbol=SetEntityFlag_140D24E60 status=cleaned name=SetEntityFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetEntityFlag_140D24E60(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    SetFlag_140CB6F80(entity, enabled != 0);
    return Finish(vm, 0);
}
