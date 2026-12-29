// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine audio/script layer: registers SmartAmmo custom fraction source script bindings.
#include "tier0/platform.h"

namespace AudioScript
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

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_1410473F0();
extern "C" void Callback_141047320();
extern "C" void Callback_141047240();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x1410464a0 symbol=Miles_RegisterSmartAmmo_1410464A0 status=cleaned name=Miles_RegisterSmartAmmo subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RegisterSmartAmmo_1410464A0()
{
    using namespace AudioScript;
    void* vm = g_Script_14D4EA680;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Set a source for a lock-on warning";
        entry.name = "SmartAmmo_SetCustomFractionSource";
        entry.native = "Script_SmartAmmo_Server_SetCustomFractionSource";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 1);
        entry.callback = Callback_1410473F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Clear a source for a lock-on warning. Pass in null for target player to clear all lock-on warnings for the given source.";
        entry.name = "SmartAmmo_ClearCustomFractionSource";
        entry.native = "Script_SmartAmmo_Server_ClearCustomFractionSource";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_141047320;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Get the current fraction value for the given source and target";
        entry.name = "SmartAmmo_GetCustomFractionSource";
        entry.native = "Script_SmartAmmo_Server_GetCustomFractionSource";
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
        entry.callback = Callback_141047240;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
