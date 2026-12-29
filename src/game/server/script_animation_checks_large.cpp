// Server script queries for first- and third-person animation playback state.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptPlayerAnimationChecks
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

#define PAD4(n) virtual void n##a() = 0; virtual void n##b() = 0; virtual void n##c() = 0; virtual void n##d() = 0;
#define PAD16(n) PAD4(n##a) PAD4(n##b) PAD4(n##c) PAD4(n##d)
struct Entity
{
    PAD16(slot0_)    PAD16(slot1_)    PAD16(slot2_)
    PAD16(slot3_)    PAD16(slot4_)
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual bool IsPlayer() = 0;
    u8 pad[0x50];
    u16 index;
};
#undef PAD4
#undef PAD16
extern "C" char g_entityClass_1423A29D0;
extern "C" Entity* ResolveEntity_141056980(VM*, Value*, void*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool PlayingParentedFirstAndThirdPerson_140BFD450(Entity*);
extern "C" bool PlayingFirstAndThirdPerson_140BFD390(Entity*);
extern "C" bool PlayingFirstPerson_140BFD270(Entity*);
}
using namespace ScriptPlayerAnimationChecks;

// @decomp va=0x140e61040 symbol=SQ_IsPlayingParentedFirstAndThirdPersonAnimation_140E61040 status=cleaned name=SQ_IsPlayingParentedFirstAndThirdPersonAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsPlayingParentedFirstAndThirdPersonAnimation_140E61040(VM* vm)
{
    Value arg = vm->args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    bool playing = [entity]() -> bool
    {
        if (!entity)
        {
            ReportError_1408DDB70("IsPlayingParentedFirstAndThirdPersonAnimation(): No entity given\n");
            return false;
        }
        else if (!entity->IsPlayer())
        {
            ReportError_1408DDB70("IsPlayingParentedFirstAndThirdPersonAnimation(): Given entity is not a player\n");
            return false;
        }
        else
            return PlayingParentedFirstAndThirdPerson_140BFD450(entity);
    }();
    PushBool_141061CD0(vm, playing);
    return Finish(vm, 1);
}

// @decomp va=0x140e611c0 symbol=SQ_IsPlayingFirstAndThirdPersonAnimation_140E611C0 status=cleaned name=SQ_IsPlayingFirstAndThirdPersonAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsPlayingFirstAndThirdPersonAnimation_140E611C0(VM* vm)
{
    Value arg = vm->args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    bool playing = [entity]() -> bool
    {
        if (!entity)
        {
            ReportError_1408DDB70("IsPlayingFirstAndThirdPersonAnimation(): No entity given\n");
            return false;
        }
        else if (!entity->IsPlayer())
        {
            ReportError_1408DDB70("IsPlayingFirstAndThirdPersonAnimation(): Given entity is not a player\n");
            return false;
        }
        else
            return PlayingFirstAndThirdPerson_140BFD390(entity);
    }();
    PushBool_141061CD0(vm, playing);
    return Finish(vm, 1);
}

// @decomp va=0x140e613d0 symbol=SQ_IsPlayingFirstPersonAnimation_140E613D0 status=cleaned name=SQ_IsPlayingFirstPersonAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsPlayingFirstPersonAnimation_140E613D0(VM* vm)
{
    Value arg = vm->args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    bool playing = [entity]() -> bool
    {
        if (!entity)
        {
            ReportError_1408DDB70("IsPlayingFirstPersonAnimation(): No entity given\n");
            return false;
        }
        else if (!entity->IsPlayer())
        {
            ReportError_1408DDB70("IsPlayingFirstPersonAnimation(): Given entity is not a player\n");
            return false;
        }
        else
            return PlayingFirstPerson_140BFD270(entity);
    }();
    PushBool_141061CD0(vm, playing);
    return Finish(vm, 1);
}
