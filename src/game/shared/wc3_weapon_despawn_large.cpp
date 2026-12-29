// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: RegisterWeaponDespawnFunctions implementation.
#include "tier0/platform.h"

namespace WeaponDespawnScript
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
extern "C" void Callback_1410291B0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4EA680;
    args.memory[index] = value;
    return vm;
}
}

// @decomp va=0x140fea950 symbol=RegisterWeaponDespawnFunctions status=cleaned name=RegisterWeaponDespawnFunctions subsys=weapons_and_combat
extern "C" void RegisterWeaponDespawnFunctions()
{
    using namespace WeaponDespawnScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Dropped weapons disappear after this much time";
        entry.name = "Weapon_SetDespawnTime";
        entry.native = "Weapon_SetDespawnTime";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_1410291B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
