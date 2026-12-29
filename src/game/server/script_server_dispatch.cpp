// Server script entity integer dispatch helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ScriptServer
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

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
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
struct Server
{
    PAD16(slot0_) PAD16(slot1_) PAD16(slot2_) PAD16(slot3_)
    PAD4(slot4_)
    virtual void Slot68() = 0;
    virtual void SendA(int, int) = 0;
    virtual void SendB(int, int) = 0;
    virtual void SendC(int, int) = 0;
};
#undef PAD16
#undef PAD4
extern Server* g_server; // 0x14d4ec388
}

using namespace ScriptServer;

// @decomp va=0x140e6c3a0 symbol=SQ_SendEntityIntC_140E6C3A0 status=cleaned name=SQ_SendEntityIntC subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SendEntityIntC_140E6C3A0(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    Value* arg = vm->args + 1;
    int value = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    int index = *reinterpret_cast<short*>(entity + 0x58);
    g_server->SendC(static_cast<short>(index) == -1 ? 0 : index, value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6c440 symbol=SQ_SendEntityIntB_140E6C440 status=cleaned name=SQ_SendEntityIntB subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SendEntityIntB_140E6C440(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    Value* arg = vm->args + 1;
    int value = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    int index = *reinterpret_cast<short*>(entity + 0x58);
    g_server->SendB(static_cast<short>(index) == -1 ? 0 : index, value);
    return Finish(vm, 0);
}

// @decomp va=0x140e6c4e0 symbol=SQ_SendEntityIntA_140E6C4E0 status=cleaned name=SQ_SendEntityIntA subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SendEntityIntA_140E6C4E0(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    Value* arg = vm->args + 1;
    int value = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    int index = *reinterpret_cast<short*>(entity + 0x58);
    g_server->SendA(static_cast<short>(index) == -1 ? 0 : index, value);
    return Finish(vm, 0);
}
