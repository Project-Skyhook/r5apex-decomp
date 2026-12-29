// Source Engine: Script binding returning the smart-ammo target list for a weapon.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace WeaponScriptResult
{
struct Shared
{
    byte pad[0x4050];
    byte objects[0x3d8];
    void* handler;
    byte reserved[8];
    int error;
};
struct VM
{
    byte reserved[0x58];
    byte* stack;
    Shared* shared;
};
struct Value
{
    union { u32* data; const char* text; float number; int integer; };
    int length;
    u16 flags;
    u16 type;
};
extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" __declspec(noalias) void PushValue_141059A60(VM*, Value*);
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE int PushResult(VM* vm, const Value& arg)
{
    alignas(16) Value value;
    _mm_store_ps(reinterpret_cast<float*>(&value), _mm_loadu_ps(reinterpret_cast<const float*>(&arg)));
    PushValue_141059A60(vm, &value);
    if (value.type == 0x23)
    {
        u32* data = value.data;
        if (data && (value.flags & 2))
        {
            if (*data & 0x8000000)
                Unlink_140B34440(vm->shared->objects, data);
            _ReadWriteBarrier();
            if (value.flags & 1)
                Free_14117FCF0(data, 8);
        }
    }
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}
using namespace WeaponScriptResult;



extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" __declspec(noalias) void SmartAmmoTargets_140FB8DE0(Value*, void*);

// @decomp va=0x141025c80 symbol=Script_GetSmartAmmoTargets status=cleaned name=Script_GetSmartAmmoTargets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_GetSmartAmmoTargets(VM* vm)
{
    void* weapon;
    if (!GetReceiver_1410586E0(vm, &weapon))
        return -1;
    Value targets;
    if (!static_cast<byte*>(weapon)[0x1338])
    {
        ScriptError_1408DDB70("Can only get smart ammo targets while the smart ammo system is enabled\n");
        targets.flags = targets.type = 0;
        targets.data = nullptr;
    }
    else
        SmartAmmoTargets_140FB8DE0(&targets, weapon);
    return PushResult(vm, targets);
}
