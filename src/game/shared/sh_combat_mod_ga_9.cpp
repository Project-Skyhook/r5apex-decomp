// Turret: registers script callback bindings for turret creation.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace TurretCreationScript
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
extern "C" void Callback_140FE1BE0();
extern "C" void Callback_140FE1B60();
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

extern "C" void* g_VM_14D4EA680;

// @decomp va=0x140fbd4f0 symbol=RegisterTurretCreationFunctions status=cleaned name=RegisterTurretCreationFunctions subsys=weapons_and_combat
extern "C" void RegisterTurretCreationFunctions()
{
    using namespace TurretCreationScript;
    void* vm = g_VM_14D4EA680;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "";
        entry.params = "vector origin, vector angles, entity ownerEnt, asset turretModel, string turretSettingsName";
        entry.name = "CreateTurretEnt";
        entry.native = "Script_CreateTurretEnt";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.paramCount = 0;
        entry.type = 0xd;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 5);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 34);
        entry.callback = Callback_140FE1BE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.params = "vector origin, vector angles, entity ownerEnt, asset model";
        entry.name = "CreateControlPanelEnt";
        entry.native = "Script_CreateControlPanelEnt";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.paramCount = 0;
        entry.type = 0xd;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140FE1B60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
