// Server script weapon creation helpers across spawn modes.
#include "tier0/platform.h"

namespace ServerWeaponScript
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
}

using namespace ServerWeaponScript;

#include "mathlib/vector.h"
extern "C" void* Script_CreateWeapon_Mode01(const char*, const Vector*, const Vector*);
extern "C" void* Script_CreateWeapon_Mode10(const char*, const Vector*, const Vector*);
extern "C" void* Script_CreateWeapon_Mode00(const char*, const Vector*, const Vector*);
extern "C" void PushEntity_140B38440(VM*, void*);

// @decomp va=0x140e642d0 symbol=SQ_CreateWeapon_Mode01_140E642D0 status=cleaned name=SQ_CreateWeapon_Mode01 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreateWeapon_Mode01_140E642D0(VM* vm)
{
    Value* args = vm->args;
    const char* name = static_cast<const char*>(args[1].object) + 0x40;
    void* weapon = Script_CreateWeapon_Mode01(
        name,
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[2]) + 4),
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[3]) + 4));
    PushEntity_140B38440(vm, weapon);
    return Finish(vm, 1);
}

// @decomp va=0x140e64330 symbol=SQ_CreateWeapon_Mode10_140E64330 status=cleaned name=SQ_CreateWeapon_Mode10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreateWeapon_Mode10_140E64330(VM* vm)
{
    Value* args = vm->args;
    const char* name = static_cast<const char*>(args[1].object) + 0x40;
    void* weapon = Script_CreateWeapon_Mode10(
        name,
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[2]) + 4),
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[3]) + 4));
    PushEntity_140B38440(vm, weapon);
    return Finish(vm, 1);
}

// @decomp va=0x140e64390 symbol=SQ_CreateWeapon_Mode00_140E64390 status=cleaned name=SQ_CreateWeapon_Mode00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreateWeapon_Mode00_140E64390(VM* vm)
{
    Value* args = vm->args;
    const char* name = static_cast<const char*>(args[1].object) + 0x40;
    void* weapon = Script_CreateWeapon_Mode00(
        name,
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[2]) + 4),
        reinterpret_cast<const Vector*>(reinterpret_cast<const u8*>(&args[3]) + 4));
    PushEntity_140B38440(vm, weapon);
    return Finish(vm, 1);
}
