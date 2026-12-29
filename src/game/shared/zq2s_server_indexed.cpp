// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerWeaponIndexed
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x78];
    unsigned top;
    byte space[12];
    ScriptArg* stack;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    byte pad[0x1678];
    void* callbacks[34];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(Weapon*);
extern "C" void ScriptCall_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_14172C944[];

// @decomp va=0x140fffd20 symbol=InvokeServerWeaponCallback_140FFFD20 status=cleaned name=InvokeServerWeaponCallback subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InvokeServerWeaponCallback_140FFFD20(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_141725118 != -1)
    {
        auto* random = &g_Random_14241D000;
        int seed = HashThreeWords_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[index].id, 0);
        random->methods[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4EA680->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? GetScriptInstance_140B5EB70(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        ScriptCall_141055BF0(g_ScriptVM_14D4EA680, callback, args, 2, result, nullptr);
        return true;
    }
    else
    {
        union
        {
            ScriptArg arg;
            __declspec(align(16)) ScriptArg value;
        };
        if (extra)
        {
            value = *extra;

            void* obj = self ? GetScriptInstance_140B5EB70(self) : nullptr;
            args[0].flags = 0;
            args[0].kind = 35;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? GetScriptInstance_140B5EB70(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        ScriptCall_141055BF0(g_ScriptVM_14D4EA680, callback, arguments, count, result, nullptr);
        return true;
    }
}
}
