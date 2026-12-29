// Server script registration for player tasklist functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace PlayerTasklistScript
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
extern "C" void Callback_140C8B8B0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

}

// @decomp va=0x140c06b20 symbol=Script_RegisterPlayerTasklistFunctions status=cleaned name=Script_RegisterPlayerTasklistFunctions subsys=server_and_world
extern "C" void Script_RegisterPlayerTasklistFunctions()
{
    using namespace PlayerTasklistScript;
    void* vm = g_Script_14D4EA680;
    {
        static Entry entry;
        entry.type = 13;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.params = "";
        entry.name = "CreatePlayerTasklist";
        entry.native = "Script_CreatePlayerTasklist";
        entry.paramCount = 0;
        entry.callback = Callback_140C8B8B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
