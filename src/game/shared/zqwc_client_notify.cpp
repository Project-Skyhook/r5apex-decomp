// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponNotify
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
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141723ED4;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE bool Valid(const unsigned& handle)
{
    if (handle == ~0u)
        return false;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) && entry.entity;
}

static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" void Update_140A4D770(Weapon*);
extern "C" void Attach_140A4D8F0(Weapon*, byte*);
extern "C" void Stop_140A4DE10(Weapon*, const char*);
extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" void* g_Notify_1417234D8;

// @decomp va=0x140a3cc30 symbol=ClientNotify_140A3CC30 status=matched name=ClientNotify subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientNotify_140A3CC30(Weapon* self)
{
    self->Field<byte>(0x1695) = 0;
    Update_140A4D770(self);
    Attach_140A4D8F0(self, Resolve(self->Field<unsigned>(0x1300)));
    if (self->Field<byte>(0x29f5))
    {
        const char* sound = self->Field<const char*>(0x2718);
        if (*sound)
            Stop_140A4DE10(self, sound);
        self->Field<byte>(0x29f5) = 0;
    }
    if (g_Active_1423312E8 && !g_Enabled_1423312F8)
        return;
    if (!self->Field<byte>(0x2a6d))
        return;
    self->Field<byte>(0x2a6d) = self->Field<byte>(0x1695);
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    self->Field<float>(0x2a74) = time;
    ScriptArg arg;
    _ReadWriteBarrier();
    void* notify = g_Notify_1417234D8;
    if (notify)
    {
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, notify, &arg, 1, nullptr, nullptr);
    }
    if (self->callbacks[2] && Valid(self->Field<unsigned>(0x2a70)))
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723ED4, 0);
            table[0](random, seed);
        }
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[2], &arg, 1, nullptr, nullptr);
    }
}
}
