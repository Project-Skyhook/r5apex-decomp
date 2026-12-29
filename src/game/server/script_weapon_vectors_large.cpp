// Server script weapon vector getter helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponVector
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

extern "C" bool GetInstance_1410586E0(VM*, u8**);
extern "C" void PushVector_141061D30(VM*, const float*);
extern "C" u32 g_field_142387E38;
extern "C" u32 g_field_142387D60;
extern "C" u32 g_group_1423864AC;
}
using namespace WeaponVector;

// @decomp va=0x140e72d90 symbol=SQ_GetWeaponVector_140E72D90 status=cleaned name=SQ_GetWeaponVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetWeaponVector_140E72D90(VM* vm)
{
    u8* weapon;
    if (!GetInstance_1410586E0(vm, &weapon))
        return -1;
    int mode = *reinterpret_cast<int*>(weapon + 0x6280);
    u8* vector;
    if (mode && mode != 5)
        vector = *reinterpret_cast<u8**>(weapon + 0x5f08) + g_group_1423864AC + g_field_142387E38;
    else
        vector = (u8(*reinterpret_cast<u32*>(weapon + 0x234) >> 1) & 1) ? weapon + 0x6620 : weapon + 0x6608;
    PushVector_141061D30(vm, reinterpret_cast<const float*>(vector));
    return Finish(vm, 1);
}

// @decomp va=0x140e72e30 symbol=SQ_GetWeaponVector_140E72E30 status=cleaned name=SQ_GetWeaponVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetWeaponVector_140E72E30(VM* vm)
{
    u8* weapon;
    if (!GetInstance_1410586E0(vm, &weapon))
        return -1;
    int mode = *reinterpret_cast<int*>(weapon + 0x6280);
    u8* vector;
    if (mode && mode != 5)
        vector = *reinterpret_cast<u8**>(weapon + 0x5f08) + g_group_1423864AC + g_field_142387D60;
    else
        vector = (u8(*reinterpret_cast<u32*>(weapon + 0x234) >> 1) & 1) ? weapon + 0x6614 : weapon + 0x65fc;
    PushVector_141061D30(vm, reinterpret_cast<const float*>(vector));
    return Finish(vm, 1);
}
