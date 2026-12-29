// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from wc3_weapon_noise_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: EmitWeaponNoise implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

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
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}




struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        int (*GetSeed)(RandomStream*);
    }* methods;
};
extern "C" RandomStream g_Random_14241D000;
extern "C" bool Suppress_140FFD790(byte*);
extern "C" bool Ignore_140B55BB0(byte*);
extern "C" void UpdatePosition_140D00790(byte*);
extern "C" void Emit_140E06BD0(int, byte*, int, float, byte*, int, void*);

// @decomp va=0x141010fc0 symbol=EmitWeaponNoise_141010FC0 status=cleaned name=EmitWeaponNoise subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EmitWeaponNoise_141010FC0(byte* self, float radius, float duration, bool update)
{
    RandomStream* stream = &g_Random_14241D000;
    int seed = stream->methods->GetSeed(stream);
    byte* owner = Resolve(Field<u32>(self, 0x11f0));
    if (update && !Suppress_140FFD790(self) && owner)
    {
        using IsPlayer = bool(*)(byte*);
        if (Field<IsPlayer*>(owner, 0)[0x2e8 / 8](owner) && Ignore_140B55BB0(owner))
            return;
        SetTime(owner, 0x15c0, EffectiveTime_1410038B0(self));
        if (Resolve(Field<u32>(owner, 0x15c4)) != self)
        {
            Changed(owner);
            Field<u32>(owner, 0x15c4) = Field<u32>(self, 8);
        }
    }
    byte* source = Resolve(Field<u32>(self, 0x11f0));
    if (source)
    {
        if (byte(Field<u32>(source, 0x230) >> 11) & 1)
            UpdatePosition_140D00790(source);
    }
    else
    {
        if (byte(Field<u32>(self, 0x230) >> 11) & 1)
            UpdatePosition_140D00790(self);
        source = self;
    }
    Emit_140E06BD0(0x200001, source + 0x450, int(radius), duration, owner, 1, nullptr);
    stream->methods->Seed(stream, seed);
}
} // namespace src_u0

// --- Merged from wc3_weapon_stage_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: UpdateWeaponStage implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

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
} // namespace src_u1

// --- Merged from wc3_zoom_transition_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: SetZoomTransition implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}




extern "C" float Zoom_140BEE700(byte*);
extern "C" float GetValue_14101EE10(byte*);

static FORCEINLINE void SetValue(byte* self, size_t offset, float value)
{
    if (Field<float>(self, offset) != value)
    {
        using Notify = void(*)(byte*, byte*);
        Field<Notify*>(self, 0x1258)[0](self + 0x1258, self + offset);
        Field<float>(self, offset) = value;
    }
}

// @decomp va=0x14101ec10 symbol=SetZoomTransition_14101EC10 status=cleaned name=SetZoomTransition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetZoomTransition_14101EC10(byte* self, float target, float duration)
{
    using IsPlayer = bool(*)(byte*);
    byte* owner = Resolve(Field<u32>(self, 0x11f0));
    if (!owner || !Field<IsPlayer*>(owner, 0)[0x2e8 / 8](owner))
        owner = nullptr;
    float zoom = Zoom_140BEE700(owner);
    if (duration <= 0.f || zoom <= Field<float>(self, 0x1994))
    {
        SetValue(self, 0x1308, target);
        SetValue(self, 0x130c, target);
        SetValue(self, 0x1314, 0.f);
    }
    else
    {
        SetValue(self, 0x1308, GetValue_14101EE10(self));
        SetValue(self, 0x130c, target);
        SetValue(self, 0x1310, duration);
        SetValue(self, 0x1314, duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
    }
}
} // namespace src_u2
