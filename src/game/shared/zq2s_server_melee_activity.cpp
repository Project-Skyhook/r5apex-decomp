// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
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
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct ScriptArg
{
    void* object;
    int pad;
    short flags, kind;
};
extern "C" void ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);

static DECOMP_NOINLINE void Script_Dispatch2b_1407A7F10(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    ScriptCall_141055BF0(vm, cb, args, 2, ctx, nullptr);
}

namespace ServerMelee
{
__declspec(dllexport) void Dispatch(void* vm, void* cb, void* ctx, void* arg0, void* arg1)
{
    Script_Dispatch2b_1407A7F10(vm, cb, 0, 0, ctx, arg0, arg1);
}
struct Models { void* (**methods)(Models*, int); };
extern "C" Models* g_Models_14D4EC360;
extern "C" void* g_Melee_141725CD8;
extern "C" void* g_VM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(byte*);
extern "C" bool StartActivity_141000480(byte*, int, byte);
extern "C" float Weapon_GetCustomActivityDur_Sv_141000b10(byte*);
extern "C" void LoadModel_140B4F170(byte*);
extern "C" int LookupActivity_140B41320(byte*, const char*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void CPlayer_vfunc_333(byte*, byte*, int, float, float, bool);

// @decomp va=0x14101ea30 symbol=MeleeActivity_14101EA30 status=cleaned name=MeleeActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MeleeActivity_14101EA30(byte* self)
{
    int index = Field<int>(self, 0x1a58);
    index = index < 1 ? 1 : index;
    StartActivity_141000480(self, 492 + (index < 3 ? index : 3), 4);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using Check = bool (*)(byte*);
    if (!owner || !Field<Check*>(owner, 0)[0x2e8/8](owner))
        return;
    const char* name = Field<const char*>(self, 0x1a60);
    if (name && *name)
    {
        float zero = _mm_cvtss_f32(_mm_setzero_ps());
        __m128 duration = _mm_set_ss(-1.f);
        if (Field<int>(self, 0x1244) != -1)
        {
            float seconds = Weapon_GetCustomActivityDur_Sv_141000b10(self);
            __m128 value = _mm_set_ss(seconds);
            __m128 minimum = _mm_set_ss(0.f);
            duration = _mm_max_ss(minimum, value);
        }
        if (!Field<void*>(owner, 0xfd8) && g_Models_14D4EC360->methods[1](g_Models_14D4EC360, Field<short>(owner, 0xde)))
            LoadModel_140B4F170(owner);
        byte* header = Field<byte*>(owner, 0xfd8);
        unsigned activity;
        if (header && Field<void*>(header, 8))
        {
            activity = LookupActivity_140B41320(header, name);
            if (activity == ~0u)
            {
                DevWarning_8ddb70("Invalid melee activity: %s", name);
                return;
            }
        }
        else
            activity = 0;
        CPlayer_vfunc_333(owner, self, activity, 0.2f, 0.2f, _mm_cvtss_f32(duration) != zero);
    }
    if (void* callback = g_Melee_141725CD8)
        Script_Dispatch2b_1407A7F10(g_VM_14D4EA680, callback, 0, 0, nullptr, GetScriptInstance_140B5EB70(owner), GetScriptInstance_140B5EB70(self));
}
}
