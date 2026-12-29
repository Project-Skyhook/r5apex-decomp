// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerAmmoRegen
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
    byte pad[0x1678];
    void* callbacks[39];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172CC74;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
extern "C" byte* g_ServerGlobals_14D4EC368;

extern "C" int g_CallbackSeeds_14172CC8C;
extern "C" bool CanRegen_14101CE40(Weapon*);
extern "C" float Delay_14101BE50(Weapon*);
extern "C" bool Audible_14101CDD0(Weapon*, byte*);
extern "C" void Emit_1410101C0(Weapon*, const char*);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE void Callback(Weapon* self, int index, int& seedKey, ScriptArg& arg)
{
    if (self->callbacks[index])
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, seedKey, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[index], &arg, 1, nullptr, nullptr);
    }
}

static FORCEINLINE unsigned Capacity(Weapon* self)
{
    int count = self->Field<int>(0x1ac8);
    return count <= 0 ? 0 : count;
}

extern "C" void SetAmmo_14101CBF0(Weapon*, int);
static FORCEINLINE void SetTime(Weapon* self, float time)
{
    if (self->Field<float>(0x1548) != time)
    {
        short id = self->Field<short>(0x58);
        if (id != -1)
            _InterlockedOr16(*reinterpret_cast<short**>(g_ServerGlobals_14D4EC368 + 0x78) + 32 + id, 512);
        self->Field<float>(0x1548) = time;
    }
}

// @decomp va=0x14101cfc0 symbol=AmmoRegen_14101CFC0 status=cleaned name=AmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int AmmoRegen_14101CFC0(Weapon* self)
{
    if (!CanRegen_14101CE40(self))
        return -1;
    float now = *reinterpret_cast<float*>(g_ServerGlobals_14D4EC368 + 0x28);
    int mode = self->Field<int>(0x1814);
    if ((mode > 0 || (!self->Field<int>(0x2750) && !self->Field<byte>(0x1961))) && self->Field<int>(0x29bc) > 0)
        now = self->Field<float>(0x1200);
    float delay;
    if (!mode)
        delay = self->Field<float>(0x180c);
    else
    {
        float frequency = Delay_14101BE50(self);
        delay = (frequency == 0.f ? 0.f : 1.f/frequency) + self->Field<float>(0x180c);
    }
    int ammo = self->Field<int>(0x1224);
    bool draining = self->Field<byte>(0x1af7) && delay + self->Field<float>(0x11f4) > now;
    int target = draining ? 0 : Capacity(self);
    float rate = self->Field<float>(0x1b10);
    if (draining && delay > 0.f)
        rate = float(Capacity(self)) / delay;

    ScriptArg arg, result;
    if (self->Field<float>(0x1548) <= 0.f)
    {
        float start = now - *reinterpret_cast<float*>(g_ServerGlobals_14D4EC368 + 0x30);
        SetTime(self,start);
        Callback(self, 34, g_CallbackSeeds_14172CC74, arg);
    }
    int direction = ammo < target ? 1 : -1;
    float update = (now - self->Field<float>(0x1548)) * rate;
    if (!(update < 1.f))
    {
        int ticks = int(update);
        int next = ammo + ticks * direction;
        now -= (update - float(ticks)) / rate;
        next = next < 0 ? 0 : next;
        next = (next * direction < target * direction ? next * direction : target * direction) * direction;
        if (next < 0)
            return 0;
        SetTime(self,now);
        SetAmmo_14101CBF0(self,next);
        if (unsigned(next) >= unsigned(target))
            Callback(self, 35, g_CallbackSeeds_14172CC8C, result);
        byte* owner = Resolve(self->Field<unsigned>(0x11f0));
        using IsPlayer = bool (*)(byte*);
        if (owner && (*reinterpret_cast<IsPlayer**>(owner))[0x2e8 / 8](owner) && Audible_14101CDD0(self, owner))
        {
            const char* sound = self->Field<const char*>(0x1b40);
            if ((*sound && next >= self->Field<int>(0x1b2c)) ||
                (*(sound = self->Field<const char*>(0x1b38)) && next >= self->Field<int>(0x1b28)) ||
                (*(sound = self->Field<const char*>(0x1b30)) && next >= self->Field<int>(0x1b24)))
                Emit_1410101C0(self, sound);
        }
    }
    return 0;
}
}






