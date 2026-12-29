// @decomp-ltcg
// Invokes SustainedDischargeBegin on the client weapon and consumes ammo pool if positive.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientDischargeCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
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
    void* callbacks[14];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141723FDC;
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);


extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void ConsumePool_140A5A790(Weapon*, int, int);

static FORCEINLINE int Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723FDC, 0);
        table[0](random, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_1407D9330(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[13], &arg, 1, &result, nullptr);
    int answer = 0;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = 0; break;
    case 1: answer = int(result.number); break;
    case 5: answer = result.integer; break;
    case 6: answer = result.value; break;
    }
    void* data = result.object;
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4D9700->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

// @decomp va=0x140a468f0 symbol=BeginClientDischarge_140A468F0 status=cleaned name=BeginClientDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginClientDischarge_140A468F0(Weapon* self)
{
    if (!self->callbacks[13])
        return false;
    int amount = Invoke(self);
    if (amount < 0)
    {
        Warning_1408DDB70("SustainedDischargeBegin callback returned a negative value %i.\n", amount);
        return false;
    }
    if (!amount)
    {
        if (self->Field<byte>(0x19f1))
            self->Field<byte>(0x13a4) = 1;
        return false;
    }
    if (amount > 0)
    {
        if (self->Field<int>(0x1b58) > 0)
        {
            if (!self->Field<byte>(0x1b84))
            {
                unsigned& cur = self->Field<unsigned>(0x1334);
                if (unsigned(amount) > cur)
                    cur = 0;
                else
                    cur -= amount;
            }
            if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4)
                ConsumePool_140A5A790(self, AmmoType_140A5A6A0(self), amount);
        }
        else
            ConsumePool_140A5A790(self, AmmoType_140A5A6A0(self), amount);
    }
    return true;
}
}




