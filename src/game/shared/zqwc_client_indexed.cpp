// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponIndexed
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
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_141723EA4[];

// @decomp va=0x140a3b9c0 symbol=ClientIndexed_140A3B9C0 status=cleaned name=ClientIndexed subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientIndexed_140A3B9C0(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723EA4[index].id, 0);
        table[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4D9700->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? ScriptHandle_1407D9330(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, args, 2, result, nullptr);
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

            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            args[0].type = 0x230000;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, arguments, count, result, nullptr);
        return true;
    }
}
}
