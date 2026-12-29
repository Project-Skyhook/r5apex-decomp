// Server script player value dispatch helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptPlayerDispatch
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
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void SendA(int, int) = 0;
    virtual void SendB(int, int) = 0;
    virtual void SendC(int, int) = 0;
};
#undef PAD4
#undef PAD16
extern Server* g_server; // 0x14d4ec388
extern "C" void ReportRange_1408DDB70(const char*, ...);
extern "C" char g_entityClass_1423A29D0;
extern "C" Entity* ResolveEntity_141056980(VM*, Value*, void*);
}
using namespace ScriptPlayerDispatch;

// @decomp va=0x140e62a00 symbol=SQ_DispatchPlayerValue_140E62A00 status=cleaned name=SQ_DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchPlayerValue_140E62A00(VM* vm)
{
    Value* args = vm->args;
    int value = args[2].type == 0x5000002 ? args[2].integer : static_cast<int>(args[2].number);
    Value arg = args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    if (entity && entity->IsPlayer())
        g_server->SendC(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
    return Finish(vm, 0);
}

// @decomp va=0x140e62ac0 symbol=SQ_DispatchPlayerValue_140E62AC0 status=cleaned name=SQ_DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchPlayerValue_140E62AC0(VM* vm)
{
    Value* args = vm->args;
    int value = args[2].type == 0x5000002 ? args[2].integer : static_cast<int>(args[2].number);
    Value arg = args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    if (entity && entity->IsPlayer())
        g_server->SendB(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
    return Finish(vm, 0);
}

// @decomp va=0x140e62b80 symbol=SQ_DispatchPlayerValue_140E62B80 status=cleaned name=SQ_DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchPlayerValue_140E62B80(VM* vm)
{
    Value* args = vm->args;
    int value = args[2].type == 0x5000002 ? args[2].integer : static_cast<int>(args[2].number);
    Value arg = args[1];
    Entity* entity = ResolveEntity_141056980(vm, &arg, &g_entityClass_1423A29D0);
    if (entity && entity->IsPlayer())
        g_server->SendA(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
    return Finish(vm, 0);
}
