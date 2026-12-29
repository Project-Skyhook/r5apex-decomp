// @decomp-remove-flags /GT
// @decomp-flags /GA
// Registers server script functions for damage definition queries.
#include "tier0/platform.h"
#include <intrin.h>

namespace DamageDefScript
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

struct RuntimeEntry : Entry
{
    RuntimeEntry()
    {
        _ReadWriteBarrier();
        args.memory = nullptr;
        args.capacity = 0;
        args.growth = 0;
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
};

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140C86810();
extern "C" void Callback_140C869B0();
extern "C" void Callback_140C86A50();
extern "C" void Callback_140C86AF0();
extern "C" void Callback_140C86B80();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    const int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x140c38d80 symbol=Script_RegisterDamageDefFunctions status=cleaned name=Script_RegisterDamageDefFunctions subsys=server_and_world
extern "C" void Script_RegisterDamageDefFunctions()
{
    using namespace DamageDefScript;
    void* vm = g_Script_14D4EA680;
    {
        static RuntimeEntry entry;
        entry.help = "Get number of damage defs defined";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DamageDef_GetCount";
        entry.native = "DamageDef_GetCount";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Callback_140C86B80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get damage def name";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DamageDef_GetName";
        entry.native = "DamageDef_GetName";
        entry.paramCount = 0;
        entry.type = 34;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_140C86AF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DamageDef_GetObituary";
        entry.native = "DamageDef_GetObituary";
        entry.paramCount = 0;
        entry.type = 34;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_140C86A50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DamageDef_GetDeathProtection";
        entry.native = "DamageDef_GetDeathProtection";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_140C869B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_DamageDef_GetSettingByKeyField";
        entry.native = "Script_DamageDef_GetSettingByKeyField";
        entry.paramCount = 0;
        entry.type = 36;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 34);
        entry.callback = Callback_140C86810;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
