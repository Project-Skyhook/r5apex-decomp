// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: RegisterSmartAmmoFunctions implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace SmartAmmoScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE1FE0();
extern "C" void Callback_140FE1F00();
extern "C" void Callback_140FE1E20();
extern "C" void Callback_140FE1D90();
extern "C" void Callback_140FE1D00();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))] = value;
}
}

// @decomp va=0x140fb9620 symbol=RegisterSmartAmmoFunctions status=cleaned name=RegisterSmartAmmoFunctions subsys=weapons_and_combat
extern "C" void RegisterSmartAmmoFunctions(void* vm)
{
    using namespace SmartAmmoScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns maximum bursts to fire on a single target";
        entry.name = "SmartAmmo_GetMaxTargetedBurst";
        entry.native = "SmartAmmo_GetMaxTargetedBurst_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns time it will take to lock onto given target";
        entry.name = "SmartAmmo_GetTargetingTime";
        entry.native = "SmartAmmo_GetTargetingTime_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns maximum value the lock \"fraction\" can have";
        entry.name = "SmartAmmo_GetTargetMaxLocks";
        entry.native = "SmartAmmo_GetTargetMaxLocks_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns whether the given weapon is tracking the given entity";
        entry.name = "SmartAmmo_IsTrackingEntity";
        entry.native = "SmartAmmo_IsTrackingEntity_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1D90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if this is a valid smart ammo target";
        entry.name = "SmartAmmo_IsValidTarget";
        entry.native = "SmartAmmo_IsValidTarget_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1D00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
