// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server skydive script functions.
#include "tier0/platform.h"

namespace SkydiveScript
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
extern "C" void Callback_140C8C830();
extern "C" void Callback_140C8CA30();
extern "C" void Callback_140C8CAB0();
extern "C" void Callback_140C8CB80();
extern "C" void Callback_140C8CC80();
extern "C" void Callback_140C8CDA0();
extern "C" void Callback_140C8CEC0();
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

// @decomp va=0x140c01ee0 symbol=Script_RegisterSkydiveFunctions status=cleaned name=Script_RegisterSkydiveFunctions subsys=server_and_world
extern "C" void Script_RegisterSkydiveFunctions(void* vm)
{
    using namespace SkydiveScript;
    {
        static Entry entry;
        entry.type = 1;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_CalculatePitch";
        entry.native = "Skydive_CalculatePitch_Script";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 3);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CEC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_CalculateYaw";
        entry.native = "Skydive_CalculateYaw_Script";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CDA0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_CalculateSpeed";
        entry.native = "Skydive_CalculateSpeed_Script";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CC80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_CalculateStrafeAngle";
        entry.native = "Skydive_CalculateStrafeAngle_Script";
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CB80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_UpdatePoseParameterTargets";
        entry.native = "Skydive_UpdatePoseParameterTargets_Script";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CAB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_UpdatePoseParameters";
        entry.native = "Skydive_UpdatePoseParameters_Script";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 1);
        entry.callback = Callback_140C8CA30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Skydive_CalculateVelocity";
        entry.native = "Skydive_CalculateVelocity_Script";
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 9);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        entry.callback = Callback_140C8C830;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
