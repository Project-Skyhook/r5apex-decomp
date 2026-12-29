// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from zqwc_client_ammo_regen.cpp ---
namespace src_m0 {
namespace ClientAmmoRegen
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
    void* callbacks[39];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_1417241D4;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;

extern "C" int g_CallbackSeeds_1417241EC;
extern "C" bool CanRegen_140A59AC0(Weapon*);
extern "C" float Delay_140A58FB0(Weapon*);
extern "C" bool Audible_140A59A50(Weapon*, byte*);
extern "C" void Emit_140A4D550(Weapon*, const char*);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE void Callback(Weapon* self, int index, int& seedKey, ScriptArg& arg)
{
    if (self->callbacks[index])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, seedKey, 0);
            table[0](random, seed);
        }
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[index], &arg, 1, nullptr, nullptr);
    }
}

static FORCEINLINE unsigned Capacity(Weapon* self)
{
    int count = self->Field<int>(0x1b58);
    return count <= 0 ? 0 : count;
}

// @decomp va=0x140a59c40 symbol=AmmoRegen_140A59C40 status=cleaned name=AmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int AmmoRegen_140A59C40(Weapon* self)
{
    if (!CanRegen_140A59AC0(self))
        return -1;
    byte* globals = g_ClientGlobals_14171F448;
    float now = *reinterpret_cast<float*>(globals + 0x28);
    int mode = self->Field<int>(0x18a4);
    if ((mode > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        now = self->Field<float>(0x1310);
    float delay;
    if (!mode)
        delay = self->Field<float>(0x189c);
    else
    {
        delay = Delay_140A58FB0(self);
        globals = g_ClientGlobals_14171F448;
    }
    int ammo = self->Field<int>(0x1334);
    bool draining = self->Field<byte>(0x1b87) && delay + self->Field<float>(0x1304) > now;
    int target = draining ? 0 : Capacity(self);
    float rate = self->Field<float>(0x1ba0);
    if (draining && delay > 0.f)
        rate = float(Capacity(self)) / delay;

    ScriptArg arg;
    if (self->Field<float>(0x2aac) <= 0.f)
    {
        float start = now - *reinterpret_cast<float*>(globals + 0x30);
        self->Field<float>(0x1658) = start;
        self->Field<float>(0x2aac) = start;
        Callback(self, 34, g_CallbackSeeds_1417241D4, arg);
    }
    int direction = ammo < target ? 1 : -1;
    float update = (now - self->Field<float>(0x1658)) * rate;
    if (update < 1.f)
        return 0;
    int ticks = int(update);
    int next = ammo + ticks * direction;
    now = _mm_cvtss_f32(_mm_set_ss(now - (update - float(ticks)) / rate));
    next = next < 0 ? 0 : next;
    next = (next * direction < target * direction ? next * direction : target * direction) * direction;
    if (next < 0)
        return 0;
    self->Field<float>(0x1658) = now;

    unsigned maximum = Capacity(self);
    self->Field<unsigned>(0x1334) = unsigned(next) < maximum ? unsigned(next) : maximum;
    if (unsigned(next) >= unsigned(target))
        Callback(self, 35, g_CallbackSeeds_1417241EC, arg);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && Audible_140A59A50(self, player))
    {
        const char* sound = self->Field<const char*>(0x1bd0);
        if ((*sound && next >= self->Field<int>(0x1bbc)) ||
            (*(sound = self->Field<const char*>(0x1bc8)) && next >= self->Field<int>(0x1bb8)) ||
            (*(sound = self->Field<const char*>(0x1bc0)) && next >= self->Field<int>(0x1bb4)))
            Emit_140A4D550(self, sound);
    }
    return 0;
}
}
} // namespace src_m0

// --- Merged from zqwc_client_ammo_tracker.cpp ---
namespace src_m1 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_Entries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14171F448;
extern "C" int g_StatusCount_14D4D96B4;
struct Status { const char* name; byte pad[32]; };
extern "C" Status g_StatusNames_1685ACBE0[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" int FindStatus_14089BE10(const char*);
extern "C" void ReadStatus_14089D7C0(byte*, int, float*, float*, bool);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool Active(byte* entity, int index)
{
    float start = 0.f, amount = 0.f;
    ReadStatus_14089D7C0(entity, index, &start, &amount, false);
    return amount > 0.f;
}

static FORCEINLINE int Find(const char* tracker)
{
    int total = g_StatusCount_14D4D96B4;
    int i = 0;
    if (total > 0)
    {
        const Status* it = g_StatusNames_1685ACBE0;
        for (; i < total; ++i, ++it)
            if (!Compare_1411C3A50(it->name, tracker))
                return i;
    }
    return -1;
}

static FORCEINLINE bool TeamActive(byte* self, byte* entity)
{
    byte* owner = Owner(Field<unsigned>(self, 0x1300));
    if (!owner)
        return false;
    int index;
    using Team = unsigned (*)(byte*);
    unsigned team = Field<Team*>(owner, 0)[0x2c0/8](owner);
    if (team == 2)
        index = Find("smart_ammo_tracker_imc");
    else if (team == 3)
        index = Find("smart_ammo_tracker_militia");
    else if (team <= 1)
        index = FindStatus_14089BE10("smart_ammo_tracker_neutral");
    else
        return false;
    if (index < 0)
        return false;
    if (Active(entity, index))
        return true;
    return false;
}

// @decomp va=0x1409f8560 symbol=AmmoTracker_1409F8560 status=cleaned name=AmmoTracker subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AmmoTracker_1409F8560(byte* self, byte* entity)
{
    using Get = byte* (*)(byte*);
    if (byte* parent = Field<Get*>(entity, 0)[0x3b0/8](entity))
        entity = parent;
    int count = Field<int>(self, 0x1560);
    int i;
    for (i = 0; i < count; ++i)
        if (Resolve(reinterpret_cast<unsigned*>(self + 0x1564)[i]) == entity)
        {
            if ((reinterpret_cast<float*>(self + 0x15a4))[i] >= Field<float>(g_WeaponGlobals_14171F448, 0x10))
                return true;
            break;
        }
    if (Field<bool>(self, 0x2474))
    {
        int index = Find("smart_ammo_tracker_all");
        if (Active(entity, index) || TeamActive(self, entity))
            return true;
    }
    return false;
}
} // namespace src_m1

// --- Merged from zqwc_client_begin_reload.cpp ---
namespace src_m2 {
namespace BeginClientReload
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
extern "C" void* ScriptHandle_1407D9330(byte*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172406C;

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
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void* g_CanReload_141723518;
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" void Prepare_140A4BF40(Weapon*);
extern "C" bool Ready_140A57D60(Weapon*);
extern "C" bool Start_140A4B9E0(Weapon*, bool, byte, int);
extern "C" void ClientReload_140A4BD40(Weapon*, bool);

// @decomp va=0x140a4bab0 symbol=BeginReload_140A4BAB0 status=cleaned name=BeginReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginReload_140A4BAB0(Weapon* self)
{
    self->Field<byte>(0x13a7) = 0;
    self->Field<byte>(0x13b1) = 1;
    self->Field<byte>(0x13b2) = 1;
    if (!self->Field<int>(0x13fc) && !self->Field<byte>(0x13ae))
        self->Field<byte>(0x13af) = 0;
    if (!self->Field<byte>(0x26fc))
        return false;
    if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4)
        return false;

    int reserve;
    if (!AmmoType_140A5A6A0(self))
        reserve = self->Field<int>(0x1338);
    else
    {
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        int type = *reinterpret_cast<int*>(self->Field<byte*>(0x16b8) + 0x268);
        reserve = reinterpret_cast<int*>(owner + 0x1ec8)[type];
    }
    if (!reserve)
        return false;
    int capacity = self->Field<int>(0x1b58);
    bool empty = false;
    if (capacity <= 0)
        return false;
    int ammo = self->Field<int>(0x1334);
    int missing = capacity - ammo;
    if (!ammo || (self->Field<byte>(0x13af) && self->Field<int>(0x13fc)) || self->Field<byte>(0x13a6))
        empty = true;
    if (missing)
    {
        void* callback = g_CanReload_141723518;
        if (callback)
        {
            byte* owner = Resolve(self->Field<unsigned>(0x1300));
            using Player = byte* (*)(byte*);
            byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
            ScriptArg pair[2];
            ScriptArg& result = pair[0];
            ScriptArg& arg = pair[1];
            result.type = 0x60000;
            result.value = 1;
            arg.object = ScriptHandle_1407D9330(player);
            arg.flags = 0;
            arg.kind = 35;
            InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, &arg, 1, &result, nullptr);
            if (!result.value)
                return false;
        }
        Reset_140A4C3A0(self);
        if (self->Field<byte>(0x1d5e) && self->Field<float>(0x1654) == 1.f)
            return false;
        Finish_140A46AE0(self);
        Prepare_140A4BF40(self);
        self->Field<float>(0x165c) = 0.f;
        SetState_140A43910(self, 10);
        self->Field<byte>(0x13b0) = Ready_140A57D60(self);
        byte variant = self->Field<byte>(0x1d1a);
        if (empty && Start_140A4B9E0(self, true, variant, self->Field<int>(0x13fc)))
            self->Field<byte>(0x13af) = 1;
        else
            Start_140A4B9E0(self, false, variant, self->Field<int>(0x13fc));
        ClientReload_140A4BD40(self, true);
        if (!self->Field<int>(0x13fc))
            self->Field<float>(0x1408) = Time();
        return true;
    }
    return false;
}
}
} // namespace src_m2

// --- Merged from zqwc_client_blend.cpp ---
namespace src_m3 {
namespace ClientBlend
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" byte* g_ClientGlobals_14171F448;
extern "C" int BaseBlend_1405F4D40(Weapon*, float, float, float);

static FORCEINLINE float Sample(Weapon* self, int frame, int i)
{
    byte* data = self->Field<byte*>(frame);
    float* values = *reinterpret_cast<float**>(data + 0x98);
    return values[2 + i];
}

// @decomp va=0x140a5b900 symbol=ClientBlend_140A5B900 status=cleaned name=ClientBlend subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientBlend_140A5B900(Weapon* self, float time, float previous, float end)
{
    int result = BaseBlend_1405F4D40(self, time, previous, end);
    if (result)
    {
        float start = *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x18);
        float t = (time - start) / (end - start);
        __m128 positive = _mm_max_ss(_mm_set_ss(t), _mm_setzero_ps());
        t = _mm_cvtss_f32(_mm_min_ss(positive, _mm_set_ss(1.f)));
        for (int i = 0; i < 8; ++i)
        {
            float a = Sample(self, 0xe0, i);
            float b = Sample(self, 0xe8, i);
            self->Field<float>(0x147c + i * 4) = a + (b - a) * t;
        }
    }
    return result;
}
}
} // namespace src_m3

// --- Merged from zqwc_client_charge.cpp ---
namespace src_m4 {
// Client weapon charge update.

extern "C" byte* g_WeaponGlobals_14171F448;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[20]; };
}
extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int UpdateAmmoRegen_140A5A520(byte*);
extern "C" void FinishCharge_140A4C4F0(byte*, bool, int);
extern "C" void NotifyCharge_1407CFFD0(byte*, byte*);

static DECOMP_NOINLINE bool GraceWindow_140A25F50(byte* self)
{
    float start = Field<float>(self, 0x164c);
    bool active = start > Field<float>(self, 0x1650) && start != 0.f;
    if (self[0x1d5c])
    {
        float duration = Field<float>(self, 0x1d34);
        if ((Field<float>(g_WeaponGlobals_14171F448, 0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x140a41620 symbol=UpdateCharge_140A41620 status=cleaned name=UpdateCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateCharge_140A41620(byte* self)
{
    if (UpdateAmmoRegen_140A5A520(self) == -1 && Field<float>(self, 0x1658) > -1.f)
        Field<float>(self, 0x1658) = -1.f;
    float duration = Field<float>(self, 0x1d34);
    if (duration == 0.f)
        return;
    if (Field<int>(self, 0x1344) == 4 && self[0x1d5c] && duration > 0.f &&
        Field<float>(self, 0x164c) > Field<float>(self, 0x1650) && Field<float>(self, 0x164c) > 0.f &&
        Field<float>(g_WeaponGlobals_14171F448, 0x28) - Field<float>(self, 0x164c) > duration)
    {
        Field<float>(self, 0x1654) = 1.f;
        FinishCharge_140A4C4F0(self, true, 0);
        NotifyCharge_1407CFFD0(Resolve(Field<u32>(self, 0x1300)), self);
    }
    int state = Field<int>(self, 0x1344);
    if (((state == 5 || state == 6) || GraceWindow_140A25F50(self) || self[0x1661]) && Field<int>(self, 0x1bdc))
    {
        int ticks = int((Field<float>(g_WeaponGlobals_14171F448, 0x28) - Field<float>(self, 0x164c)) / (1.f / 60.f));
        int previous = Field<int>(self, 0x1668);
        if (ticks != previous)
        {
            int count = ticks - previous;
            Field<int>(self, 0x1668) = ticks;
            int cost = count * Field<int>(self, 0x1bdc);
            if (cost > 0)
            {
                byte* owner = Resolve(Field<u32>(self, 0x1300));
                int remaining = Field<int>(owner, 0x1690) - cost;
                Field<int>(owner, 0x1690) = remaining >= 0 ? remaining : 0;
                Field<float>(owner, 0x16a8) = Field<float>(g_WeaponGlobals_14171F448, 0x28);
            }
        }
    }
}
} // namespace src_m4

// --- Merged from zqwc_client_clear_slots.cpp ---
namespace src_m5 {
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
} // namespace src_m5

// --- Merged from zqwc_client_clip.cpp ---
namespace src_m6 {
namespace ClientClip
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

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
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE byte* ResolveOwner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Update_140A5C3C0(Weapon*, byte*);
extern "C" const char* Name_1407DC230(byte*);

// @decomp va=0x140a502b0 symbol=SetClip_140A502B0 status=cleaned name=SetClip subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetClip_140A502B0(Weapon* self, int count, bool check, bool reset)
{
    using Check = bool (*)(byte*);
    using Player = byte* (*)(byte*);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner || !(*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner) || !owner[0x3a92])
    {
        Error_1408DDB70("Cannot be called on weapon owned by non-local player (%s)", Name_1407DC230(Resolve(self->Field<unsigned>(0x1300))));
        return;
    }
    int size = self->Field<int>(0x1b58);
    if (size <= 0)
    {
        Error_1408DDB70("Weapon doesn't use an ammo clip.");
        return;
    }
    if (count > size)
    {
        Error_1408DDB70("[%d] is greater than the weapon's max clip size [%d].", count, size);
        return;
    }
    if (count < 0)
    {
        Error_1408DDB70("Count [%d] is negative.", count);
        return;
    }
    if (reset && self->Field<float>(0x1ba0) > 0.f)
        self->Field<float>(0x1658) = -2.f;
    if (check && unsigned(count) < self->Field<unsigned>(0x1334) && self->Field<byte>(0x1b84))
        return;
    self->Field<unsigned>(0x1334) = unsigned(count) < unsigned(size) ? unsigned(count) : unsigned(size);
    self->Field<int>(0x13fc) = 0;
    owner = ResolveOwner(self->Field<unsigned>(0x1300));
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && player[0x3a92])
        self->Field<int>(0x63f8) = Update_140A5C3C0(self, player);
}
}
} // namespace src_m6

// --- Merged from zqwc_client_collect.cpp ---
namespace src_m7 {
namespace ClientWeaponCollect
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" u16 g_Ids_142371A50[35];

// @decomp va=0x140a396c0 symbol=CollectWeaponIds_140A396C0 status=cleaned name=CollectWeaponIds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollectWeaponIds_140A396C0(Weapon* self, u16* out)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return 0;
    using Get = byte*(*)(byte*);
    byte* player = (*reinterpret_cast<Get**>(owner))[0x550/8](owner);
    if (!player)
        return 0;
    int count = 0;
    for (int i=0; i<35; ++i)
        if (player[0x32b0+i])
            out[count++] = g_Ids_142371A50[i];
    if (self->Field<int>(0x29c0) == 1)
        out[count++] = *reinterpret_cast<volatile u16*>(&g_Ids_142371A50[12]);
    if (player[0x3ebe])
        out[count++] = *reinterpret_cast<u16*>(player + 0x3ebc);
    return count;
}
}
} // namespace src_m7
