// Server script player command dispatch helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptPlayerCommand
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
struct Server
{
    PAD16(slot0_)    PAD16(slot1_)    PAD16(slot2_)
    PAD16(slot3_)    PAD16(slot4_)    PAD16(slot5_)
    PAD16(slot6_)    PAD16(slot7_)    PAD16(slot8_)

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void CommandA(int) = 0;
    virtual void CommandB(int) = 0;
};
#undef PAD4
#undef PAD16
extern "C" Server* g_server_14D4EC388;
extern "C" void ReportRange_1408DDB70(const char*, ...);
extern "C" char g_entityClass_1423A29D0;
extern "C" Entity* ResolveEntity_141056980(VM*, Value*, void*);
}
using namespace ScriptPlayerCommand;

// @decomp va=0x140e62c40 symbol=SQ_DispatchPlayerCommand_140E62C40 status=cleaned name=SQ_DispatchPlayerCommand subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchPlayerCommand_140E62C40(VM* vm)
{
    Value arg = vm->args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    if (entity && entity->IsPlayer())
        g_server_14D4EC388->CommandB(entity->index);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
    return Finish(vm, 0);
}

// @decomp va=0x140e62ce0 symbol=SQ_DispatchPlayerCommand_140E62CE0 status=cleaned name=SQ_DispatchPlayerCommand subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchPlayerCommand_140E62CE0(VM* vm)
{
    Value arg = vm->args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    if (entity && entity->IsPlayer())
        g_server_14D4EC388->CommandA(entity->index);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
    return Finish(vm, 0);
}
