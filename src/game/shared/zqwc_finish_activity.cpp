// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Clears activity timers, invokes finish callbacks, and transitions the weapon to its next animation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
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


struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" int g_StageSeed_14172CA94;
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" float SequenceDuration_140CC5940(byte*, byte*, int);
extern "C" void SetFinish_140E85E50(byte*, float);
extern "C" void Reset_1410078B0(byte*);
extern "C" bool CanUpdate_14100EF00(byte*);
extern "C" void Update_141009AB0(byte*);
extern "C" float Rate_14101BE50(byte*);
extern "C" bool IsSelected_140B52D20(void*, byte*);
extern "C" void Select_141008170(byte*, bool);

// @decomp va=0x14100b7c0 symbol=FinishActivity_14100B7C0 status=cleaned name=FinishActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FinishActivity_14100B7C0(byte* self)
{
    SetTime(self, 0x1230, 0.f);
    Reset_1410078B0(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (Field<void*>(self, 0x16e8))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CA94, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.tag = 35;
        arg.object = handle;
        void* vmachine = g_ScriptVM_14D4EA680;
        void* callback = Field<void*>(self, 0x16e8);
        InvokeCallback_141055BF0(vmachine, callback, &arg, 1, nullptr, nullptr);
    }
    if (self[0x1d66] && Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x1568) && CanUpdate_14100EF00(self))
    {
        if (self[0x1570] != 1)
        {
            Changed(self);
            self[0x1570] = 1;
        }
        Update_141009AB0(self);
        if (self[0x1570])
        {
            Changed(self);
            self[0x1570] = 0;
        }
    }
    float now = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    float rate = Rate_14101BE50(self);
    float delay = rate != 0.f ? 1.f / rate : 0.f;
    SetFinish_140E85E50(self, delay + Field<float>(self, 0x180c) + now);
    int sequence = Field<int>(self, 0xfe0);
    if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
        LoadModel_140B4F170(self);
    byte* model = Field<byte*>(self, 0xfd8);
    if (!model || !Field<void*>(model, 8))
        model = nullptr;
    SetTime(self, 0x1230, SequenceDuration_140CC5940(self, model, sequence) + now);
    SetTime(self, 0x11f4, now);
    SetTime(self, 0x1568, now);
    if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4 && owner)
    {
        using Inventory = void* (*)(byte*);
        if (IsSelected_140B52D20(Field<Inventory*>(owner, 0)[0xa58 / 8](owner), self))
            Select_141008170(self, true);
    }
}


