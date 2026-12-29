// Server sv demo consistency check ent, set custom smart ammo target, try clear parent, and related helpers.
#include "vscript/script_instance.h"

namespace EntitySearch
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void SetCustomTarget_140E461A0(void*, bool);
extern void ClearParent_140CFC360(void*);
extern void* FindClass_140D37170(float, void*, const char*);
extern void* FindSphere_140D37400(float, void*, const void*, float);
}
using namespace EntitySearch;


// @decomp va=0x140e62890 symbol=SvDemo_ConsistencyCheckEnt_140E62890 status=cleaned name=SvDemo_ConsistencyCheckEnt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SvDemo_ConsistencyCheckEnt_140E62890(VM* vm)
{
    Value arg = vm->args[1];
    CastType(vm, &arg, &g_entityClass_1423A29D0);
    return Finish(vm, 0);
}

// @decomp va=0x140e63360 symbol=SetCustomSmartAmmoTarget_140E63360 status=cleaned name=SetCustomSmartAmmoTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetCustomSmartAmmoTarget_140E63360(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    SetCustomTarget_140E461A0(entity, enabled != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e637e0 symbol=TryClearParent_140E637E0 status=cleaned name=TryClearParent subsys=server_and_world
extern "C" DECOMP_NOINLINE int TryClearParent_140E637E0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    if (entity)
        ClearParent_140CFC360(entity);
    return Finish(vm, 0);
}

// @decomp va=0x140e64bf0 symbol=Entities_FindByClassname_140E64BF0 status=cleaned name=Entities_FindByClassname subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindByClassname_140E64BF0(VM* vm)
{
    const char* label = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushEntity_140B38440(vm, FindClass_140D37170(arg.tagLane, entity, label + 0x40));
    return Finish(vm, 1);
}

// @decomp va=0x140e64ad0 symbol=Entities_FindInSphere_140E64AD0 status=cleaned name=Entities_FindInSphere subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindInSphere_140E64AD0(VM* vm)
{
    Value* args = vm->args;
    float radius = args[3].type == 0x5000004 ? args[3].number : float(args[3].integer);
    const void* center = reinterpret_cast<const u8*>(&args[2]) + 4;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushEntity_140B38440(vm, FindSphere_140D37400(arg.tagLane, entity, center, radius));
    return Finish(vm, 1);
}
