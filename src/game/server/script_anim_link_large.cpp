// Server script helpers for entity animation linking and view entity assignment.
#include "vscript/script_instance.h"

namespace ScriptServerEntityChecks
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool GetReceiver_1410586E0(VM*, u8**);
extern "C" u8 Linked_140B61670(u8*, void*);
extern "C" void SetAnimating_140DDA3A0(u8*, u8*);
}
using namespace ScriptServerEntityChecks;

// @decomp va=0x140d14270 symbol=SQ_IsLinkedToEnt_140D14270 status=cleaned name=SQ_IsLinkedToEnt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsLinkedToEnt_140D14270(VM* vm)
{
    u8* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    bool linked;
    if (!entity)
    {
        ReportError_1408DDB70("IsLinkedToEnt: Argument given is not an entity\n");
        linked = false;
    }
    else
        linked = Linked_140B61670(receiver, entity) != 0;
    PushBool_141061CD0(vm, linked);
    return Finish(vm, 1);
}

// @decomp va=0x140e780b0 symbol=SQ_AnimViewEntity_SetEntity_140E780B0 status=cleaned name=SQ_AnimViewEntity_SetEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_AnimViewEntity_SetEntity_140E780B0(VM* vm)
{
    u8* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        ReportError_1408DDB70("AnimViewEntity_SetEntity(): invalid entity specified\n");
    else
    {
        using GetAnimating = u8* (*)(void*);
        u8* animating = (*reinterpret_cast<GetAnimating**>(entity))[0x188 / 8](entity);
        if (!animating)
            ReportError_1408DDB70("AnimViewEntity_SetEntity(): entity must be a CBaseAnimating\n");
        else
            SetAnimating_140DDA3A0(receiver, animating);
    }
    return Finish(vm, 0);
}
