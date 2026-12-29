// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqwc_client_select_target.cpp ---
namespace src_m0 {
namespace ClientSelectTarget
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];

struct Vector { float x, y, z; };
FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

FORCEINLINE bool IsValid(unsigned handle)
{
    if (handle == ~0u)
        return false;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) && entry.entity;
}

struct Globals
{
    byte pad[0x28];
    float time;
};
extern "C" Globals* g_Time_14171F448;
extern "C" unsigned g_ModeOffset_1423880E0;
extern "C" bool Eligible_140869210(Weapon*);
extern "C" Weapon* Candidate_140868C20(Weapon*);
extern "C" void UpdatePosition_14061F810(Weapon*);

// @decomp va=0x1409dc4e0 symbol=SelectTarget_1409DC4E0 status=cleaned name=SelectTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Weapon* SelectTarget_1409DC4E0(Weapon* self)
{
    int state = self->Field<int>(0x2c90);
    if (state == 4)
        return nullptr;
    if (state == 8)
        return nullptr;
    if (self->Field<bool>(0x2c7c) && IsValid(self->Field<unsigned>(0x2c84)))
        return nullptr;
    if (!self->Field<bool>(0x730))
    {
        float time = g_Time_14171F448->time;
        if (time >= self->Field<float>(0x1790) && time <= self->Field<float>(0x1794))
            return nullptr;
    }
    if (!Eligible_140869210(self))
        return nullptr;
    if (self->Field<bool>(0x3ae0))
        return nullptr;
    Weapon* target = Candidate_140868C20(self);
    if (!target)
        return nullptr;
    if (target->Field<bool>(0x730))
        return nullptr;
    if (!(self->Field<u64>(0x9e8) & target->Field<u64>(0x9e8)))
        return nullptr;
    UpdatePosition_14061F810(self);
    using Position = const Vector* (*)(Weapon*);
    const Vector& pos = *target->Field<Position*>(0)[8](target);
    float dx = self->Field<float>(0x14c) - pos.x;
    float dy = self->Field<float>(0x150) - pos.y;
    if (dx*dx + dy*dy <= 100.f)
        return nullptr;
    using Check = bool (*)(Weapon*);
    int mode = *(int*)(self->Field<byte*>(0x2240) + g_ModeOffset_1423880E0);
    if ((mode == 1 || mode == 3) && !target->Field<Check*>(0)[0x4b8/8](target))
    {
        if (Resolve(target->Field<unsigned>(0x118)) == self)
            return nullptr;
    }
    return target;
}
}
} // namespace src_m0

// --- Merged from zqwc_client_setmods.cpp ---
namespace src_m1 {
namespace ClientMods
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
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Parse_1408E71A0(byte*, int, void*, unsigned*);
extern "C" bool Apply_140A58780(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void Refresh_1407E2D90(void*, Weapon*, void*, void*);

static FORCEINLINE unsigned Capacity(int count)
{
    return count > 0 ? count : 0;
}

static FORCEINLINE unsigned Limit(unsigned count, unsigned max)
{
    return count < max ? count : max;
}

// @decomp va=0x140a5b480 symbol=SetMods_140A5B480 status=cleaned name=SetMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SetMods_140A5B480(Weapon* self, byte* vm)
{
    if (*reinterpret_cast<int*>(*reinterpret_cast<byte**>(vm + 0x58) + 0x10) != 0x8000040)
    {
        Error_1408DDB70("Argument must be array of mod names.");
        return 0;
    }
    if (!self->Field<byte>(0x7fc))
    {
        Error_1408DDB70("Cannot be called on nonpredicted weapons from client script");
        return 0;
    }
    unsigned bits;
    if (!Parse_1408E71A0(vm, 2, self->Field<void*>(0x16b8), &bits))
    {
        Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", &self->Field<char>(0x16c0));
        return 0;
    }
    unsigned mods = bits;
    self->Field<unsigned>(0x168c) = self->Field<unsigned>(0x1684) | mods;
    if (!Apply_140A58780(self))
    {
        Error_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", &self->Field<char>(0x16c0));
        return 0;
    }
    self->Field<unsigned>(0x1688) = mods;
    _ReadWriteBarrier();
    if (!Resolve(self->Field<unsigned>(0x1300)))
    {
        Apply_140A58780(self);
        int amount = self->Field<int>(0x1b60);
        int size = self->Field<int>(0x1b58);
        if (amount < 0)
            amount = size <= 0 ? 0 : size;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(size)) > 0)
        {
            unsigned maximum = size <= 0 ? 0 : size;
            unsigned clip = unsigned(amount) >= maximum ? maximum : amount;
            self->Field<unsigned>(0x1334) = clip < maximum ? clip : (self->Field<int>(0x1b58) <= 0 ? 0 : self->Field<int>(0x1b58));
            if (!AmmoType_140A5A6A0(self))
            {
                unsigned remaining = amount - clip;
                unsigned capacity = Capacity(self->Field<int>(0x1b5c));
                self->Field<unsigned>(0x1338) = Limit(remaining, capacity);
            }
            else
                self->Field<unsigned>(0x1338) = Limit(0, Capacity(self->Field<int>(0x1b5c)));
        }
        else
        {
            if (!AmmoType_140A5A6A0(self))
                self->Field<unsigned>(0x1338) = Limit(amount, Capacity(self->Field<int>(0x1b5c)));
            else
                self->Field<unsigned>(0x1338) = Limit(0, Capacity(self->Field<int>(0x1b5c)));
        }
        int charges = self->Field<int>(0x1b98);
        self->Field<int>(0x133c) = charges < 0 ? -1 : charges;
        Refresh_1407E2D90(nullptr, self, self->Field<void*>(0x16b8), &self->Field<byte>(0x1870));
    }
    return 0;
}
}
} // namespace src_m1

// --- Merged from zqwc_client_stage.cpp ---
namespace src_m2 {
// Advances a client weapon stage activity and sets playback rate and duration.

namespace ClientWeaponStage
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
extern "C" int g_CallbackSeeds_1417241BC;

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


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

extern "C" bool Ready_140A57D60(Weapon*);
extern "C" int Lookup_140A582A0(Weapon*, int);
extern "C" void SetRate_140A56DA0(Weapon*, float);

// @decomp va=0x140a447d0 symbol=ClientStage_140A447D0 status=cleaned name=ClientStage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientStage_140A447D0(Weapon* self)
{
    if (!Resolve(self->Field<unsigned>(0x1300)))
        return false;

    float duration;
    if (self->Field<byte>(0x1d5e) && self->Field<float>(0x1654) == 1.f)
    {
        self->Field<byte>(0x13b0) = Ready_140A57D60(self);
        int activity = self->Field<int>(0x1404) + 549;
        int selected = Lookup_140A582A0(self, activity);
        if (selected == activity || !Play_140A35C70(self, selected))
            Play_140A35C70(self, activity);
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        if (self->Field<float>(0x165c) == -1.f)
            duration += self->Field<float>(0x1d48);
        SetState_140A43910(self, 20);
    }
    else
    {
        duration = self->Field<float>(0x165c);
        if (duration == -1.f)
            duration = self->Field<float>(0x1e64);
        else
            duration -= Time();
        int selected = Activity_140A57DC0(self, 548);
        if (selected == 548 || !Play_140A35C70(self, selected))
            Play_140A35C70(self, 548);
        SetState_140A43910(self, 19);
    }
    float end = duration + Time();
    float next = self->Field<float>(0x130c);
    __m128 limit = _mm_set_ss(end);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    SetRate_140A56DA0(self, 1.f);
    if (self->callbacks[33])
    {
        ScriptArg first;
        bool starting = self->Field<float>(0x165c) == -1.f;
        first.flags = 0;
        first.kind = 6;
        first.value = starting;
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_1417241BC, 0);
            table[0](random, seed);
        }
        ScriptArg args[2];
        void* handle = ScriptHandle_1407D9330(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[0].object = handle;
        args[1] = first;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[33], args, 2, nullptr, nullptr);
    }
    for (int remaining = 1; remaining > 0; --remaining)
        self->Field<float>(0x165c) = end;
    return true;
}
}
} // namespace src_m2

// --- Merged from zqwc_client_start.cpp ---
namespace src_m3 {
namespace ClientWeaponStart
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


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" int Reserve_140A5A830(Weapon*);
extern "C" void Notify_140A3C810(Weapon*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" bool Loaded_140A5AC80(Weapon*);
extern "C" bool Available_140A5ABB0(Weapon*);
extern "C" bool ClientEnd_140A44520(Weapon*, bool, bool);

// @decomp va=0x140a43b60 symbol=ClientStart_140A43B60 status=cleaned name=ClientStart subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientStart_140A43B60(Weapon* self, bool immediate)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return false;
    if (self->Field<int>(0x1344) == 1 && !immediate)
        return true;
    if (owner[0x730])
        return false;
    self->Field<float>(0x1340) = 0.f;
    ClientIdle_140A439B0(self);
    if (self->Field<byte>(0x19f1) && self->Field<float>(0x1d34) == 0.f && !(self->Field<float>(0x1de8) > 0.f))
        self->Field<byte>(0x13a4) = 1;
    if (self->Field<int>(0x1b58) > 0 && !(!AmmoType_140A5A6A0(self) ? self->Field<int>(0x1338) : Reserve_140A5A830(self)) && self->Field<unsigned>(0x1334) > 0)
        self->Field<byte>(0x13ad) = 0;
    self->Field<byte>(0x1640) = 1;
    self->Field<byte>(0x1641) = 0;
    self->Field<byte>(0x13a7) = 0;
    self->Field<byte>(0x13bc) = 0;
    self->Field<byte>(0x1350) = 0;
    self->Field<int>(0x134c) = 0;
    if (immediate)
    {
        Notify_140A3C810(self);
        return true;
    }
    bool played = false;
    if (self->Field<byte>(0x13ac))
        played = TryPlay_140A58440(self, 452);
    owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && player[0x2604] && unsigned(self->Field<int>(0x27e0)) - 1 > 4 && !self->Field<byte>(0x1e4c))
    {
        played = TryPlay_140A58440(self, 450);
        if (!played)
            return true;
    }
    else if (!played)
    {
        if (!self->Field<byte>(0x13ab))
            played = TryPlay_140A58440(self, 451);
        if (!played)
            played = TryPlay_140A58440(self, 449);
    }
    float duration = 0.f;
    if (played)
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    self->Field<byte>(0x13ab) = 1;
    self->Field<byte>(0x13ac) = 0;
    float end = duration + Time();
    float next = self->Field<float>(0x130c);
    __m128 limit = _mm_set_ss(end);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    SetState_140A43910(self, 1);
    Notify_140A3C810(self);
    if (self->Field<int>(0x1b58) > 0 && !Loaded_140A5AC80(self) && Available_140A5ABB0(self) &&
        unsigned(self->Field<int>(0x27e0)) - 1 > 4)
        ClientEnd_140A44520(self, player && player[0x2604], false);
    return true;
}
}
} // namespace src_m3

// --- Merged from zqwc_client_start_charge.cpp ---
namespace src_m4 {
namespace ClientStartCharge
{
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
extern "C" int g_CallbackSeeds_141723FAC;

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


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Stop_140A4C450(Weapon*);
extern "C" void Reset_140A607A0(Weapon*, bool);
extern "C" float Fraction_140A50850(Weapon*);

static FORCEINLINE bool Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723FAC, 0);
        table[0](random, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_1407D9330(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[11], &arg, 1, &result, nullptr);
    bool answer = false;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = false; break;
    case 1: answer = result.number != 0.f; break;
    case 5: answer = result.integer != 0; break;
    case 6: answer = result.value; break;
    }
    void* data = result.object;
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4D9700->vm->shared + 0x4050, data);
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


// @decomp va=0x140a4c010 symbol=StartCharge_140A4C010 status=cleaned name=StartCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartCharge_140A4C010(Weapon* self)
{
    if ((!g_Active_1423312E8 || g_Enabled_1423312F8) && self->Field<byte>(0x3968))
    {
        Stop_140A4C450(self);
        Reset_140A607A0(self, true);
    }
    if (self->callbacks[11] && !Invoke(self))
        return;
    if (!self->Field<byte>(0x1d5c))
        self->Field<int>(0x1664) = 0;
    float duration = self->Field<float>(0x1d34);
    bool timed = duration > 0.f;
    if (!timed)
        self->Field<float>(0x1654) = 1.f;
    float now = Time();
    float elapsed = !timed ? 0.f : Fraction_140A50850(self) * duration;
    self->Field<float>(0x164c) = now - elapsed;
    self->Field<int>(0x1668) = 0;
    SetState_140A43910(self, 5);
    self->Field<byte>(0x1661) = 1;
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    self->Field<u64>(0x13d8) = 0;
    int selected = Activity_140A57DC0(self, 472);
    if ((selected == 472 || !Play_140A35C70(self, selected)) && !Play_140A35C70(self, 472))
    {
        int index = self->Field<int>(0x24e4);
        int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
        selected = Activity_140A57DC0(self, activity);
        if (selected == 468 || !Play_140A35C70(self, selected))
            Play_140A35C70(self, 468);
    }
    if (owner)
    {
        int slot = self->Field<int>(0x27e0);
        if (unsigned(slot) - 1 <= 4 && owner[0x1750])
        {
            byte* data = self->Field<byte*>(0x16b8);
            if (!data[0x275] && data[0x274])
            {
                using Animate = void (*)(byte*, Weapon*, int, float, float, bool);
                (*reinterpret_cast<Animate**>(owner))[0x860 / 8](owner, self, 794, self->Field<float>(0x1e40), 0.f, slot == 2);
            }
        }
    }
    self->Field<float>(0x1340) = Time();
    _ReadWriteBarrier();
    if (!g_Active_1423312E8 || g_Enabled_1423312F8)
        self->Field<byte>(0x3968) = 1;
}
}
} // namespace src_m4

// --- Merged from zqwc_client_store_targets.cpp ---
namespace src_m5 {
namespace ClientSmartTargets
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
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" byte* g_Client_14D415040;
extern "C" const char* Name_1407DC230(Weapon*);
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140a55060 symbol=StoreSmartTargets_140A55060 status=cleaned name=StoreSmartTargets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StoreSmartTargets_140A55060(Weapon* self)
{
    if (!self->Field<byte>(0x1448))
    {
        Error_1408DDB70("Can only store smart ammo targets while the smart ammo system is enabled\n");
        return;
    }
    if (!self->Field<byte>(0x7fc))
    {
        using Check = bool (*)(byte*);
        if (!(*reinterpret_cast<Check**>(g_Client_14D415040))[0x7e8 / 8](g_Client_14D415040))
            Error_1408DDB70("Can't store smart ammo targets on nonpredicted weapon (%s)\n", Name_1407DC230(self));
        return;
    }
    for (int i = 0; i < 8; ++i)
    {
        const unsigned& handle = self->Field<unsigned>(0x145c + i * 4);
        byte* target;
        if (handle == ~0u)
            target = nullptr;
        else
        {
            const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
            target = entry.serial == (handle >> 16) ? entry.entity : nullptr;
            _ReadWriteBarrier();
            if (target && self->Field<float>(0x147c + i * 4) < 1.f)
                target = nullptr;
        }
        unsigned& stored = self->Field<unsigned>(0x153c + i * 4);
        if (Resolve(stored) != target)
        {
            if (target)
                stored = *reinterpret_cast<unsigned*>(target + 8);
            else
                stored = ~0u;
        }
    }
}
}
} // namespace src_m5

// --- Merged from zqwc_client_target_state.cpp ---
namespace src_m6 {
namespace ClientTargetState
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(ptrdiff_t offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}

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


struct Target
{
    byte* entity;
    float start, duration, amount, fraction;
    float x,y,z;
    float distance, delay;
    bool active;
};
extern "C" float Required_1409F5F60(Weapon*,byte*);
extern "C" float Delay_1409F30A0(Weapon*,byte*);
extern "C" float Distance_1409F9020(Weapon*,byte*);

// @decomp va=0x1409f8dd0 symbol=TargetState_1409F8DD0 status=cleaned name=TargetState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TargetState_1409F8DD0(Weapon* self, byte* entity, Target* __restrict out)
{
    memset(out,0,sizeof(*out));
    byte* parent = (*reinterpret_cast<byte*(***)(byte*)>(entity))[0x3b0/8](entity);
    if (parent)
        entity = parent;
    out->entity = entity;
    int count = self->Field<int>(0x1458);
    for (int i=0; i<count; ++i)
    {
        if (Resolve(self->Field<unsigned>(0x145c+4*ptrdiff_t(i))) != entity)
            continue;
        int total = self->Field<int>(0x1560);
        for (int j=0; j<total; ++j)
        {
            if (Resolve(self->Field<unsigned>(0x1564+4*ptrdiff_t(j))) == entity)
            {
                out->start = self->Field<float>(0x1584+4*ptrdiff_t(j));
                out->duration = self->Field<float>(0x15a4+4*ptrdiff_t(j));
                break;
            }
        }
        out->amount = self->Field<float>(0x147c+4*ptrdiff_t(i));
        float amount = out->amount;
        float required = Required_1409F5F60(self,entity);
        out->x = self->Field<float>(0x14dc+4*ptrdiff_t(i));
        out->y = self->Field<float>(0x14fc+4*ptrdiff_t(i));
        float z = self->Field<float>(0x151c+4*ptrdiff_t(i));
        out->active = true;
        out->z = z;
        float fraction = amount/required;
        out->fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction),_mm_setzero_ps()),_mm_set_ss(1.f)));
        break;
    }
    out->delay = Delay_1409F30A0(self,entity);
    out->distance = Distance_1409F9020(self,entity);
}
}
} // namespace src_m6

// --- Merged from zqwc_client_trace_clear.cpp ---
namespace src_m7 {
namespace ClientCombatTrace
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    FORCEINLINE bool IsPlayer() {return (*reinterpret_cast<bool(***)(Entity*)>(this))[0x4b8/8](this);}
};
struct Vector {float x,y,z;};
struct Ray
{
    byte prefix[0x50];
    void* transform;
    byte reserved[8];
    int type;
    int flags;
    byte tail[8];
};
struct Surface { const char* name; int id; int flags; };
struct alignas(16) Trace
{
    byte prefix[0x30];
    float fraction;
    byte reserved[4];
    bool allSolid, startSolid;
    byte padding[6];
    Surface surface;
    int flags;
    byte tail[0x12c];
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
    Entity* skip;
    Entity** link;
};
struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
};
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" TraceEngine* g_EngineTrace_14D413E80;
extern "C" byte* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, Vector*);
extern "C" void* g_Methods_141446210;
extern "C" void Destroy_140716530(Filter*);
extern "C" Surface g_Surface_14131BA60;

// @decomp va=0x140a0c930 symbol=ClearHull_140A0C930 status=cleaned name=ClearHull subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClearHull_140A0C930(Entity* self, Vector* start, Vector* end)
{
    Entity* player = nullptr;
    if (self->IsPlayer()) player = self;
    auto hull = self->IsPlayer() ? self : nullptr;
    Vector mins = self->Field<Vector>(0x468);
    Vector maxs = self->Field<Vector>(0x474);
    if (hull)
    {
        mins = hull->Field<Vector>(0x2638);
        maxs = hull->Field<Vector>(0x2644);
    }
    int type = self->Field<byte>(0x484);
    int mask = self->IsPlayer() ? self->Field<int>(0x18c4) : (*reinterpret_cast<int(***)(Entity*)>(self))[0x488/8](self);
    int group = player ? 8 : self->Field<int>(0x4d8);
    Trace trace;
    memset(&trace,0,sizeof(trace));
    trace.fraction = 1.f;
    Surface surface = g_Surface_14131BA60;
    trace.flags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    void** methods = &g_Methods_141446210;
    alignas(16) Filter filter;
    trace.surface = surface;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    filter.flags = group;
    filter.entries = filter.local;
    filter.capacity = 16;
    filter.grow = -1;
    filter.reserved = 0;
    filter.count = 0;
    filter.table = methods;
    filter.skip = self;
    filter.link = nullptr;
    Vector up = {0.f,0.f,1.f};
    alignas(16) Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray,start,end,&mins,&maxs,&up);
    ray.type = type;
    ray.flags = 0;
    g_EngineTrace_14D413E80->TraceRay(&ray,mask,&filter,&trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468+0x6c))
        DrawTrace_1405A9CA0(&trace,end);
    bool clear = !(trace.fraction < 1.f || trace.allSolid || trace.startSolid);
    filter.table = methods;
    if (filter.link)
        *filter.link = nullptr;
    Destroy_140716530(&filter);
    return clear;
}
}
} // namespace src_m7
