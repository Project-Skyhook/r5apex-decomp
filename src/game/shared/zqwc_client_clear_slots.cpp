// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ClientWeaponClear
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1458];
    int active;
    int ids[8];
    int states[8];
    float weights[8];
    byte reserved[32];
    int flags[8];
    float offsets[8];
    float times[8];
    int tags[8];
    byte reserved2[8];
    int secondary[8];
    int counts[8];
    float starts[8];
};
extern "C" bool Predicted_140A386C0(Weapon*);
extern "C" void* g_Player_14D4138E0;
extern "C" byte* g_Engine_14D415040;
extern "C" void Warn_1408DDB70(const char*, ...);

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
extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141724234;

extern "C" void Stop_140A3FA00(Weapon*);
extern "C" bool g_Predict_1423312E8;
extern "C" bool g_Active_1423312F8;

static FORCEINLINE void Reset(Weapon* self)
{
    if (Predicted_140A386C0(self) && g_Player_14D4138E0)
    {
        for (int i=0; i<8; ++i)
        {
            if (self->ids[i] != -1)
                self->ids[i] = -1;
            self->states[i] = 0;
            if (self->weights[i] != 0.f)
                self->weights[i] = 0.f;
            if (self->flags[i] != 0)
                self->flags[i] = 0;
            if (self->offsets[i] != 0.f)
                self->offsets[i] = 0.f;
            if (self->times[i] != 0.f)
                self->times[i] = -3.402823466e38f;
            {
                if (self->secondary[i] != -1)
                    self->secondary[i] = -1;
                if (self->counts[i] != 0)
                    self->counts[i] = 0;
                if (self->starts[i] != 0.f)
                    self->starts[i] = -1.f;
            }
            if (self->tags[i] != -1)
                self->tags[i] = -1;
        }
        self->active = 0;
    }
    else
    {
        using Check = bool(*)(byte*);
        if (!(*reinterpret_cast<Check**>(g_Engine_14D415040))[0x7e8 / 8](g_Engine_14D415040))
            Warn_1408DDB70("Cannot be called from non-predicted client script");
    }
}
// @decomp va=0x1409f5690 symbol=ClearWeaponSlots_1409F5690 status=cleaned name=ClearWeaponSlots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearWeaponSlots_1409F5690(Weapon* self)
{
    if (self->Field<int>(0x166c) > 0 && self->Field<int>(0x1670) >= 1)
        Stop_140A3FA00(self);
    self->Field<byte>(0x1448) = 0;
    if (!self->Field<byte>(0x23fc))
        Reset(self);
    if (!g_Predict_1423312E8 || g_Active_1423312F8)
    {
        if (self->Field<byte>(0x1449) != self->Field<byte>(0x1448))
        {
            self->Field<byte>(0x1449) = self->Field<byte>(0x1448);
            if (self->Field<void*>(0x1838))
            {
                if (g_Seed_14171FB20 != -1)
                {
                    auto* random = g_Random_14D415020;
                    auto* table = random->methods;
                    int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141724234, 0);
                    table[0](random, seed);
                }
                ScriptArg arg;
                void* handle = ScriptHandle_1407D9330(self);
                arg.flags = 0;
                arg.kind = 35;
                arg.object = handle;
                InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->Field<void*>(0x1838), &arg, 1, nullptr, nullptr);
            }
        }
    }
}
}
