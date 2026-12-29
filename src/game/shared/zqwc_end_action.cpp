// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Finishes the current weapon action, invoking completion callbacks and updating animation state.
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
extern "C" int g_StageSeed_14172CA64;
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

template<class T>
static FORCEINLINE void SetValue(byte* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}
static DECOMP_NOINLINE void SetFinish_140E85E50(byte* self, float value)
{
    SetTime(self, 0x11f8, value);
    float upper = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Field<float>(self, 0x11fc)), _mm_set_ss(value)));
    SetTime(self, 0x11fc, upper);
}

extern "C" bool Update_141009AB0(byte*);
extern "C" bool Release_14101F8B0(byte*);
extern "C" float Rate_14101BE50(byte*);
extern "C" void ResetActivity_1410078B0(byte*);
extern "C" bool IsSelected_140B52D20(void*, byte*);
extern "C" bool SelectActivity_141008170(byte*, bool);
extern "C" void Play_140EBA070(byte*, int, float);
extern "C" void Animate_140CC92B0(byte*);

using Check = bool (*)(byte*);
using Inventory = void* (*)(byte*);
using Event = void (*)(byte*, byte*, int, float);
using Sequence = void (*)(byte*, byte*, int, float, float, bool);

// @decomp va=0x14100f060 symbol=EndAction_14100F060 status=cleaned name=EndAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool EndAction_14100F060(byte* self, bool force, bool dispatch)
{
    SetValue<byte>(self, 0x1551, 0);
    if (Field<void*>(self, 0x16d8))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CA64, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.tag = 35;
        arg.object = handle;
        void* vmachine = g_ScriptVM_14D4EA680;
        void* callback = Field<void*>(self, 0x16d8);
        InvokeCallback_141055BF0(vmachine, callback, &arg, 1, nullptr, nullptr);
    }
    if (!self[0x1ccc])
        SetValue(self, 0x1554, 0);
    float now = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    SetTime(self, 0x1540, now);
    bool active = dispatch && (force || self[0x1ccb]);
    if (self[0x1cd0] && active)
    {
        float rate = Rate_14101BE50(self);
        float delay = rate == 0.f ? 0.f : 1.f / rate;
        SetTime(self, 0x1540, delay + Field<float>(self, 0x180c) + Field<float>(self, 0x1540));
    }
    float duration = Field<float>(self, 0x1ca4);
    if (duration > 0.f)
    {
        float progress = (Field<float>(self, 0x1540) - Field<float>(self, 0x153c)) / duration;
        SetTime(self, 0x1544, progress);
        if (Field<float>(self, 0x1544) > 1.f)
            SetTime(self, 0x1544, 1.f);
        if (self[0x1cce] && Field<float>(self, 0x1544) == 1.f)
        {
            SetFinish_140E85E50(self, Field<float>(self, 0x1cb8) + Field<float>(self, 0x1540) + Field<float>(self, 0x1ca8));
            SetTime(self, 0x154c, -1.f);
        }
    }
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    bool handled = false;
    if (active)
    {
        SetState_141007750(self, 6);
        if (owner)
        {
            if (Field<Check*>(owner, 0)[0x2e8 / 8](owner))
                handled = Update_141009AB0(self);
            else if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4 && now > Field<float>(self, 0x11f4))
            {
                byte* settings = Field<byte*>(self, 0x15a8);
                if (settings[0x6a0])
                {
                    if (settings[0x6a1] && !self[0xdc0])
                    {
                        byte* entity = Field<Check*>(owner, 0)[0x230 / 8](owner) ? owner : nullptr;
                        Play_140EBA070(entity, 0x36, 0.f);
                        Animate_140CC92B0(entity);
                    }
                }
                else
                    handled = Release_14101F8B0(self);
            }
            if (Field<int>(self, 0x1234) == 6)
                SetState_141007750(self, 5);
            if (handled && !self[0x1ccd])
                SetTime(self, 0x1544, 0.f);
        }
    }
    else
        ResetActivity_1410078B0(self);

    if (owner)
    {
        if (unsigned(Field<int>(self, 0x2750)) - 1 <= 4 && owner[0x1718] && Field<byte*>(self, 0x15a8)[0x276])
        {
            if (Field<byte*>(self, 0x15a8)[0x275] && Field<Check*>(owner, 0)[0x230 / 8](owner))
            {
                Field<Event*>(owner, 0)[0xa70 / 8](owner, self, 0x317, 0.f);
                Field<Event*>(owner, 0)[0xa70 / 8](owner, self, 0x31a, 0.f);
            }
            Field<Sequence*>(owner, 0)[0xa68 / 8](owner, self, 0x319, -1.f, -1.f, true);
        }
        if (!handled && unsigned(Field<int>(self, 0x2750)) - 1 <= 4 &&
            IsSelected_140B52D20(Field<Inventory*>(owner, 0)[0xa58 / 8](owner), self))
        {
            SetTime(self, 0x1230, 0.f);
            ResetActivity_1410078B0(self);
            if (Field<Check*>(owner, 0)[0x2e8 / 8](owner))
                SelectActivity_141008170(self, true);
        }
    }
    return handled;
}


