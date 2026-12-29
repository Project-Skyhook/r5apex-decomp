// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Invokes the start-action callback if present and starts timed weapon action playback.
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

template<class T>
static FORCEINLINE void SetValue(byte* self, size_t offset, T value, byte*& globals)
{
    if (Field<T>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<T>(self, offset) = value;
    }
}
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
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
template <typename T>
static FORCEINLINE void Clear(byte* self, int offset)
{
    T& value = Field<T>(self, offset);
    if (value)
    {
        using Change = void (*)(void*, void*);
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, &value);
        value = 0;
    }
}
struct ScriptArg
{
    union { void* object; bool value; int integer; float number; };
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
    struct Methods
    {
        void (*seed)(Random*, int);
        void* reserved;
        float (*range)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_StartSeed_14172CA4C;
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);

static FORCEINLINE bool Invoke(byte* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StartSeed_14172CA4C, 0);
        g_Random_14241D000.methods->seed(&g_Random_14241D000, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_140B5EB70(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x16d0), &arg, 1, &result, nullptr);
    bool answer = false;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = 0; break;
    case 1: answer = result.number != 0.f; break;
    case 5: answer = result.integer != 0; break;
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

extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
static FORCEINLINE void Idle(byte* self)
{
    int index = Field<int>(self, 0x2454);
    int base = unsigned(index) - 1 <= 2 && self[0x2952 + index] ? index + 0x1d4 : 0x1d4;
    int activity = SelectActivity_14101ABA0(self, base);
    if (activity == 0x1d4 || !TrySequence_140FF8F00(self, activity))
        TrySequence_140FF8F00(self, 0x1d4);
}
static FORCEINLINE bool Try(byte* self, int action)
{
    int sequence = SelectActivity_14101ABA0(self, action);
    if (sequence != action && TrySequence_140FF8F00(self, sequence))
        return true;
    return TrySequence_140FF8F00(self, action);
}
extern "C" float Progress_141013470(byte*);
extern "C" void Play_140EBA070(byte*, int, float);
extern "C" void Animate_140CC92B0(byte*);
extern "C" void Event_140BFB9C0(byte*, int, int, float, float, float, bool);

// @decomp va=0x14100e950 symbol=StartAction_14100E950 status=cleaned name=StartAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartAction_14100E950(byte* self)
{
    if (Field<void*>(self, 0x16d0) && !Invoke(self))
        return;
    if (!self[0x1ccc])
        SetValue(self, 0x1554, 0);
    if (!(Field<float>(self, 0x1ca4) > 0.f))
        SetValue(self, 0x1544, 1.f);
    byte* globals = g_WeaponGlobals_14D4EC368;
    float now = Field<float>(globals, 0x28);
    float duration = Field<float>(self, 0x1ca4);
    float elapsed = !(duration > 0.f) ? 0.f : Progress_141013470(self) * duration;
    SetValue(self, 0x153c, now - elapsed, globals);
    SetValue(self, 0x1558, 0, globals);
    SetState_141007750(self, 5);
    SetValue<byte>(self, 0x1551, 1);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using Check = bool (*)(byte*);
    byte* entity = owner ? (Field<Check*>(owner, 0)[0x230 / 8](owner) ? owner : nullptr) : nullptr;
    _ReadWriteBarrier();
    if (entity)
    {
        if (Field<float>(self, 0x2248) > 0.f)
        {
            float current = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
            float time = g_Random_14241D000.methods->range(&g_Random_14241D000, Field<float>(self, 0x2244), Field<float>(self, 0x2248)) + current;
            if (time > Field<float>(entity, 0x5d38))
                Field<float>(entity, 0x5d38) = time;
        }
        byte* settings = Field<byte*>(self, 0x15a8);
        if (settings[0x6a0] && !settings[0x6a1] && !self[0xdc0])
        {
            Play_140EBA070(entity, 0x36, 0.f);
            Animate_140CC92B0(entity);
        }
    }
    else
    {
        byte* settings = Field<byte*>(self, 0x15a8);
        if (Field<Check*>(owner, 0)[0x2e8 / 8](owner) && settings[0x6a0] && !settings[0x6a1] && !self[0xdc0])
        {
            byte* player = Field<Check*>(owner, 0)[0x2e8 / 8](owner) ? owner : nullptr;
            Event_140BFB9C0(player, 8, 0x36, 0.1f, 0.1f, -1.f, true);
        }
        Clear<int>(self, 0x12c8);
        Clear<int>(self, 0x12cc);
        if (!Try(self, 0x1d8))
            Idle(self);
    }
    if (owner)
    {
        int type = Field<int>(self, 0x2750);
        if (unsigned(type) - 1 <= 4 && owner[0x1718])
        {
            byte* settings = Field<byte*>(self, 0x15a8);
            if (!settings[0x275] && settings[0x274])
            {
                using Sequence = void (*)(byte*, byte*, int, float, float, bool);
                Field<Sequence*>(owner, 0)[0xa68 / 8](owner, self, 0x31a, Field<float>(self, 0x1db0), 0.f, type == 2);
            }
        }
    }
    SetValue(self, 0x1230, Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
}


