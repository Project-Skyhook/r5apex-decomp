// Server script registration for script mover functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ScriptMoverScript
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

extern "C" void Callback_1407AD660();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

}

// @decomp va=0x140c29420 symbol=Script_RegisterScriptMoverFunctions status=cleaned name=Script_RegisterScriptMoverFunctions subsys=server_and_world
extern "C" void Script_RegisterScriptMoverFunctions(void* vm)
{
    using namespace ScriptMoverScript;
    {
        static Entry entry;
        entry.type = 6;
        entry.args.count = 0;
        entry.help = "";
        entry.name = "ScriptMover_UseNewTrain";
        entry.native = "ScriptMover_UseNewTrain";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.callback = Callback_1407AD660;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
