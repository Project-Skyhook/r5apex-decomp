// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Switches a weapon between activity states while honoring grace windows and finish callbacks.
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

static FORCEINLINE void SetTime(byte* self, size_t offset, float value, byte*& globals)
{
    if (Field<float>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<float>(self, offset) = value;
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
extern "C" int g_StageSeed_14172CB24;
extern "C" void SetState_141007750(byte*, int);
extern "C" bool TryActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(byte* self)
{
    float start = Field<float>(self, 0x153c);
    bool active = start > Field<float>(self, 0x1540) && start != 0.f;
    if (self[0x1ccc])
    {
        float duration = Field<float>(self, 0x1ca4);
        if ((Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
extern "C" void OnStage_14100EF90(byte*);
extern "C" void FinishActivity_14100B7C0(byte*);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
extern "C" void Clear_14101C950(byte*);

// @decomp va=0x141008500 symbol=SwitchActivity_141008500 status=cleaned name=SwitchActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SwitchActivity_141008500(byte* self)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (!owner || Field<int>(self, 0x1234) == 11)
        return false;
    if (Field<int>(self, 0x1234) == 4)
        return true;
    if (self[0x1240])
    {
        Changed(self);
        self[0x1240] = 0;
    }
    self[0x29e4] = 0;
    if (!GraceWindow_140FEAB90(self))
        OnStage_14100EF90(self);
    if (Field<int>(self, 0x1234) == 7 && Field<float>(self, 0x1568) > Field<float>(g_WeaponGlobals_14D4EC368, 0x28))
        FinishActivity_14100B7C0(self);
    SetState_141007750(self, 4);
    if (Field<void*>(self, 0x1718))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CB24, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.tag = 35;
        arg.object = handle;
        void* vmachine = g_ScriptVM_14D4EA680;
        void* callback = Field<void*>(self, 0x1718);
        InvokeCallback_141055BF0(vmachine, callback, &arg, 1, nullptr, nullptr);
    }
    float duration = 0.f;
    bool active = false;
    int activity = SelectActivity_14101ABA0(self, 0x1ca);
    if ((activity != 0x1ca && TrySequence_140FF8F00(self, activity)) || TrySequence_140FF8F00(self, 0x1ca))
    {
        duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
        active = true;
    }
    else
        TryActivity_14101B220(self, 0x1d4);
    if (owner[0x308] == 12)
        duration *= 0.5f;
    byte* globals = g_WeaponGlobals_14D4EC368;
    float time = duration + Field<float>(globals, 0x28);
    SetTime(self, 0x11f8, time, globals);
    SetTime(self, 0x1230, time, globals);
    if (Field<int>(self, 0x1244) != -1)
        Clear_14101C950(self);
    if (self[0x1298])
    {
        using Change = void (*)(void*, byte*);
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + 0x1298);
        self[0x1298] = 0;
    }
    return active;
}
