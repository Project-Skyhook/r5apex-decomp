// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UpdateWeaponStage implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
namespace
{
struct ScriptArg
{
    union { void* object; bool value; float real; int number; };
    int pad;
    union { int type; struct { short flags; short tag; }; };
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


struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" int GetStage_1410138A0(byte*);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TryActivity_140FF8F00(byte*, int);
extern "C" int g_StageSeed_14172CC14;
extern "C" void Release_141057590(void*, ScriptArg*);
extern "C" void OnStage_14100EF90(byte*);
extern "C" float SequenceDuration_140CC5940(byte*, byte*, int);
extern "C" void SetFinish_140E85E50(byte*, float);

// @decomp va=0x141006250 symbol=UpdateWeaponStage_141006250 status=cleaned name=UpdateWeaponStage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateWeaponStage_141006250(byte* self)
{
    int stage = GetStage_1410138A0(self);
    int prev = Field<int>(self, 0x1554);
    if (prev == stage)
        return;
    if (prev >= stage)
        return;
    int activity = SelectActivity_14101ABA0(self, 0x1dd);
    bool active;
    if (activity == 0x1dd || !(active = TryActivity_140FF8F00(self, activity)))
        active = TryActivity_140FF8F00(self, 0x1dd);
    if (self[0x1552] != active)
    {
        Changed(self);
        self[0x1552] = active;
    }
    if (Field<void*>(self, 0x1768))
    {
        ScriptArg result;
        result.type = 0;
        result.object = nullptr;
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CC14, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        arg.object = ScriptHandle_140B5EB70(self);
        arg.type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x1768), &arg, 1, &result, nullptr);
        bool handled = false;
        switch (int(result.tag))
        {
        case 0: handled = false; break;
        case 1: handled = result.real != 0.f; break;
        case 5: handled = result.number != 0; break;
        case 6: handled = result.value; break;
        }
        Release_141057590(g_ScriptVM_14D4EA680, &result);
        if (!handled)
        {
            SetTime(self, 0x1230, 0.f);
            OnStage_14100EF90(self);
        }
    }
    if (self[0x1552])
    {
        float rate = Field<float>(self, 0xff4);
        int sequence = Field<int>(self, 0xfe0);
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            model = nullptr;
        float duration = SequenceDuration_140CC5940(self, model, sequence) / rate;
        float finish = EffectiveTime_1410038B0(self) + duration;
        SetTime(self, 0x1230, finish);
        SetFinish_140E85E50(self, finish);
    }
    if (Field<int>(self, 0x1554) != stage)
    {
        Changed(self);
        Field<int>(self, 0x1554) = stage;
    }
}
