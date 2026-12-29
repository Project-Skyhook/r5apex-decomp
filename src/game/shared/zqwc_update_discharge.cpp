// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Steps a sustained weapon discharge interval, updating aim vectors and ending when inactive.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

namespace
{
struct ScriptArg
{
    union { void* object; bool value; int number; float real; };
    int pad;
    union { int type; struct { short flags; short kind; }; };
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);


extern "C" int g_CallbackSeeds_14172C944[][6];

static DECOMP_NOINLINE bool CallWeaponMethod_140FFFD20(byte* self, int method, int, ScriptArg* result, ScriptArg* input, bool top)
{
    void** callbacks = reinterpret_cast<void**>(self + 0x1678);
    if (!callbacks[method])
        return false;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    void* context = nullptr;
    if (top)
    {
        byte* vm = Field<byte*>(static_cast<byte*>(g_ScriptVM_14D4EA680), 8);
        ScriptArg object = Field<ScriptArg*>(vm, 0x88)[Field<unsigned>(vm, 0x78) - 1];
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].object = handle;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else if (input)
    {
        alignas(16) ScriptArg arg = *input;
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].type = 0x230000;
        args[0].object = handle;
        args[1] = arg;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else
    {
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg arg;
        arg.type = 0x230000;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], &arg, 1, result, context);
    }
    return true;
}


struct Vector { float x, y, z; };
extern "C" bool Process_14100BD50(byte*);
extern "C" void Advance_14100D650(byte*);
extern "C" void Begin_140DD6E00(byte*);
extern "C" void End_140DD7210(byte*);
extern "C" void Eye_140FEAAA0(Vector*, byte*, byte*);
extern "C" void Angles_140BF4FC0(byte*, Vector*);
extern "C" void Forward_14042C150(Vector*, Vector*);
extern "C" void GetPosition_140E9B940(byte*, Vector*);
extern "C" void Aim_140EA36B0(byte*, void*, Vector*, byte*, Vector*);
extern "C" void Prepare_14100B0C0(Vector*, Vector*, bool, int, int);
extern "C" void FinishActivity_14100B7C0(byte*);
extern "C" void Release_141057590(void*, ScriptArg*);

// @decomp va=0x14100bb00 symbol=UpdateDischarge_14100BB00 status=cleaned name=UpdateDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateDischarge_14100BB00(byte* self)
{
    if (!(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x29c8)))
        return;
    byte enabled = self[0x1d67];
    bool active = true;
    if (enabled)
    {
        active = Process_14100BD50(self);
        enabled = self[0x1d67];
    }
    Field<float>(self, 0x29c8) += Field<float>(self, 0x1d60);
    if (enabled)
        Advance_14100D650(self);
    if (!active || !self[0x1d64])
        return;
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using Check = bool (*)(byte*);
    union Work
    {
        Vector vec;
        ScriptArg result;
    } work;
    byte* player;
    if (owner && Field<Check*>(owner, 0)[0x2e8 / 8](owner))
    {
        player = owner;
        Begin_140DD6E00(owner);
        Vector angles, forward;
        Vector& eye = work.vec;
        Eye_140FEAAA0(&eye, owner, self);
        Angles_140BF4FC0(owner, &angles);
        Forward_14042C150(&angles, &forward);
        Prepare_14100B0C0(&eye, &forward, true, 0, 0);
    }
    else
    {
        player = nullptr;
        if (Field<Check*>(owner, 0)[0x230 / 8](owner))
        {
            byte* entity = Field<Check*>(owner, 0)[0x230 / 8](owner) ? owner : nullptr;
            Vector origin;
            Vector& direction = work.vec;
            GetPosition_140E9B940(entity, &origin);
            using Target = void* (*)(byte*);
            Aim_140EA36B0(entity, Field<Target*>(entity, 0)[0x3f8 / 8](entity), &origin, self, &direction);
            Prepare_14100B0C0(&origin, &direction, true, 0, 0);
        }
    }
    work.result.flags = 0;
    ScriptArg& result = work.result;
    result.kind = 0;
    result.object = nullptr;
    if (CallWeaponMethod_140FFFD20(self, 15, 0, &result, nullptr, true))
    {
        bool keep = true;
        switch (result.kind)
        {
        case 0: keep = false; break;
        case 1: keep = result.real != 0.f; break;
        case 5: keep = result.number != 0; break;
        case 6: keep = result.value; break;
        }
        if (!keep)
            FinishActivity_14100B7C0(self);
    }
    Release_141057590(g_ScriptVM_14D4EA680, &result);
    if (player)
        End_140DD7210(player);
}

namespace Discharge
{
__declspec(dllexport) bool Dispatch(byte* self, int method, ScriptArg* result, ScriptArg* input, bool top)
{
    return CallWeaponMethod_140FFFD20(self, method, 0, result, input, top);
}
}


