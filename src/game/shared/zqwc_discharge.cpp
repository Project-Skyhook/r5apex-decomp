// @decomp-ltcg
// Invokes SustainedDischargeBegin on the shared weapon, consuming ammo or flagging completion.
#include "tier0/platform.h"
#include <intrin.h>

namespace DischargeCallbacks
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
    byte pad[0x1678];
    void* callbacks[14];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172C944[][6];
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);


extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" byte* g_Globals_14D4EC368;
static DECOMP_NOINLINE void Consume_14101CD40(Weapon* self, unsigned amount)
{
    if (self->Field<byte>(0x1af4))
        return;
    unsigned cur = self->Field<unsigned>(0x1224);
    unsigned next = amount > cur ? 0 : cur - amount;
    if (cur != next)
    {
        short slot = self->Field<short>(0x58);
        if (slot != -1)
            _InterlockedOr16(*reinterpret_cast<short**>(g_Globals_14D4EC368 + 0x78) + 32 + slot, 512);
        self->Field<unsigned>(0x1224) = next;
    }
}
extern "C" int AmmoType_14101DA20(Weapon*);
extern "C" void ConsumePool_14101DC30(Weapon*, int, int);

static FORCEINLINE int Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[13][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_140B5EB70(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[13], &arg, 1, &result, nullptr);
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
        Unlink_140B34440(g_ScriptVM_14D4EA680->vm->shared + 0x4050, data);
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

// @decomp va=0x14100b5b0 symbol=BeginDischarge_14100B5B0 status=cleaned name=BeginDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginDischarge_14100B5B0(Weapon* self)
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
        byte& flag = self->Field<byte>(0x1294);
        if (self->Field<byte>(0x1961) && flag != 1)
        {
            using Change = void (*)(void*, byte*);
            auto* field = &self->Field<Change*>(0x1258);
            (*field)[0](field, &flag);
            flag = 1;
        }
        return false;
    }
    if (amount > 0)
    {
        if (self->Field<int>(0x1ac8) > 0)
        {
            Consume_14101CD40(self, amount);
            if (unsigned(self->Field<int>(0x2750)) - 1 <= 4)
                ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
        }
        else
            ConsumePool_14101DC30(self, AmmoType_14101DA20(self), amount);
    }
    return true;
}
}


