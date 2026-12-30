// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ObserverEntity
{
    byte pad[0x58];
    s16 index;
    byte gap[0x78 - 0x5a];
    const char* className;
};

extern "C" bool CheckSelfObs_140BCBC00(ObserverEntity*);
extern "C" void SetView_140DD4540(ObserverEntity*, ObserverEntity*, bool);
extern "C" void Player_AssignLinkedEntity_140DBCDD0(ObserverEntity*, ObserverEntity*);
extern "C" bool Player_TryAssignSlot_140DBCEB0(ObserverEntity*, ObserverEntity*, int);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char* EntGetDebugName_140B61E30(ObserverEntity*);
}

// @decomp va=0x140dd60f0 size=159 symbol=Player_SetObserverTarget_140DD60F0 status=cleaned name=CBasePlayer__SetObserverTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetObserverTarget_140DD60F0(ObserverEntity* self, ObserverEntity* target)
{
    if (target == nullptr)
    {
        if (CheckSelfObs_140BCBC00(self))
            SetView_140DD4540(self, self, true);
        Player_AssignLinkedEntity_140DBCDD0(self, nullptr);
        return;
    }
    if (!Player_TryAssignSlot_140DBCEB0(self, target, 0))
    {
        const char* cls = target->className;
        if (cls == nullptr)
            cls = "";
        s16 idx = target->index;
        int entIdx = idx;
        if (idx == -1)
            entIdx = 0;
        ScriptError_1408DDB70(
            "Entity %s(%d) of class '%s' is not a valid observer target",
            EntGetDebugName_140B61E30(target), entIdx, cls);
    }
}
