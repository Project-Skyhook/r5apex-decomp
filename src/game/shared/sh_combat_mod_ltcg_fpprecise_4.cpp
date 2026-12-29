// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from zqwc_client_collect_nearby.cpp ---
namespace src_m0 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace ClientNearby
{
struct Entry { byte* entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[0x34]; int clients; };
struct Filter
{
    bool (**methods)(Filter*, byte*);
    int team;
    float x, y, z, radius, height;
};
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" Entry g_Positive_141F33F78[], g_Negative_141FB3EF8[];
extern "C" Globals* g_Time_14171F448;
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" byte** g_Npcs_14231EB30;
extern "C" int g_NpcCount_14231EB48;
extern "C" byte** g_Others_164C7C8E0;
extern "C" s64 g_OtherCount_164C7C8F8;
extern "C" bool (*g_Filter_1414BD840[])(Filter*, byte*);
extern "C" float g_Radius_142346BEC;
extern "C" float g_Height_142346BF0;
extern "C" void UpdatePosition_14061F810(byte*);
extern "C" int g_Nearby_142346BF8[17];

static FORCEINLINE bool Visit(Filter& filter, byte* entity)
{
    if (entity[0x58] & 1 || entity[0x730])
        return true;
    return filter.methods[0](&filter, entity);
}

// @decomp va=0x140a6e6b0 symbol=CollectNearby_140A6E6B0 status=cleaned name=CollectNearby subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CollectNearby_140A6E6B0()
{
    memset(g_Nearby_142346BF8, 0, sizeof(g_Nearby_142346BF8));
    unsigned handle = g_Player_14172E9CC.value;
    if (handle == ~0u)
        return;
    const Entry& slot = g_Entries_141F33F58[u16(handle)];
    if (slot.serial != g_Player_14172E9CC.serial)
        return;
    byte* player = slot.entity;
    if (!player)
        return;
    Filter filter;
    filter.methods = g_Filter_1414BD840;
    filter.team = Field<int>(player, 0x3f0);
    UpdatePosition_14061F810(player);
    filter.x = Field<float>(player, 0x14c);
    filter.y = Field<float>(player, 0x150);
    filter.z = Field<float>(player, 0x154);
    filter.radius = g_Radius_142346BEC * Field<float>(player, 0x4030);
    filter.height = g_Height_142346BF0 * Field<float>(player, 0x4030);
    byte** cursor = g_NpcCount_14231EB48 > 0 ? g_Npcs_14231EB30 : nullptr;
    for (int i = 0; i < g_NpcCount_14231EB48; ++i, ++cursor)
        if (!Visit(filter, *cursor))
            break;

    using Get = byte* (*)(byte*);
    int i = 1;
    if (i <= g_Time_14171F448->clients)
    {
        s64 idx = i;
        do
        {
            if (idx < 1 || i > g_Time_14171F448->clients)
                continue;

            Entry* entry;
            if (idx <= -2)
                entry = g_Negative_141FB3EF8 - (idx - 1);
            else if (idx >= 0)
                entry = g_Positive_141F33F78 + (idx - 1);
            else
                continue;
            byte* object = entry->entity;
            if (!object)
                continue;
            byte* base = Field<Get*>(object, 0)[6](object);
            if (!base)
                continue;
            byte* target = Field<Get*>(base, 0)[0x550/8](base);
            if (target && !Visit(filter, target))
                break;
        } while (++i, ++idx, i <= g_Time_14171F448->clients);
    }
    for (int i = 0; i < int(g_OtherCount_164C7C8F8); ++i)
        if (!Visit(filter, g_Others_164C7C8E0[i]))
            break;
}
}
} // namespace src_m0

// --- Merged from zqwc_client_count.cpp ---
namespace src_m1 {
// Plays a client weapon count activity when the tracked counter increases and updates timing.

namespace ClientWeaponCount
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
extern "C" int g_CallbackSeeds_141724174;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" int Count_140A50C50(Weapon*);
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Release_141057590(ScriptVM*, ScriptArg*);
extern "C" void Studio_1407CA870(Weapon*);
extern "C" float SequenceTime_1401D6100(byte*, int, float*);

static DECOMP_NOINLINE float EffectiveTime_140A3E670(Weapon* self)
{
    byte* globals = g_ClientGlobals_14171F448;
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        return self->Field<float>(0x1310);
    return *reinterpret_cast<float*>(globals + 0x28);
}

static FORCEINLINE float Duration(Weapon* self, int sequence)
{
    using Model = void* (*)(void*);
    if (!self->Field<byte*>(0x10e0) && self->Field<Model*>(0x10)[11](&self->Field<Model*>(0x10)))
        Studio_1407CA870(self);
    byte* studio = self->Field<byte*>(0x10e0);
    if (studio)
    {
        byte* group = *reinterpret_cast<byte**>(studio + 0x10);
        int count = !group ? *reinterpret_cast<int*>(*reinterpret_cast<byte**>(studio + 8) + 0xc0) :
            *reinterpret_cast<int*>(group + 0x20);
        if (sequence < count && sequence >= 0)
            return SequenceTime_1401D6100(studio, sequence, &self->Field<float>(0xf34));
    }
    return 0.1f;
}

// @decomp va=0x140a42460 symbol=ClientCount_140A42460 status=cleaned name=ClientCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientCount_140A42460(Weapon* self)
{
    int count = Count_140A50C50(self);
    if (self->Field<int>(0x1664) == count)
        return;
    if (self->Field<int>(0x1664) >= count)
        return;
    int activity = Activity_140A57DC0(self, 477);
    bool played;
    if (activity == 477 || !(played = Play_140A35C70(self, activity)))
        played = Play_140A35C70(self, 477);
    self->Field<byte>(0x1662) = played;
    if (self->callbacks[30])
    {
        ScriptArg result;
        result.type = 0;
        result.object = nullptr;
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141724174, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        arg.object = ScriptHandle_1407D9330(self);
        arg.type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[30], &arg, 1, &result, nullptr);
        bool accepted = false;
        switch (result.kind)
        {
        case 0: accepted = false; break;
        case 1: accepted = result.number != 0.f; break;
        case 5: accepted = result.integer != 0; break;
        case 6: accepted = result.value; break;
        }
        Release_141057590(g_ScriptVM_14D4D9700, &result);
        if (!accepted)
        {
            self->Field<float>(0x1340) = 0.f;
            Reset_140A4C3A0(self);
        }
    }
    if (self->Field<byte>(0x1662))
    {
        float rate = self->Field<float>(0xf20);
        float duration = Duration(self, self->Field<int>(0xf2c));
        float end = EffectiveTime_140A3E670(self) + duration / rate;
        float next = self->Field<float>(0x130c);
        __m128 limit = _mm_set_ss(end);
        self->Field<float>(0x1340) = end;
        self->Field<float>(0x1308) = end;
        self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    }
    self->Field<int>(0x1664) = count;
}
}
} // namespace src_m1

// --- Merged from zqwc_client_counter.cpp ---
namespace src_m2 {
namespace ClientCounter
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

static FORCEINLINE float EffectiveTime(Weapon* self)
{
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    return time;
}

extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" bool CanStart_140A55B60(Weapon*);
extern "C" bool ShouldDelay_140A59370(Weapon*);
extern "C" float Delay_140A593E0(Weapon*);

static FORCEINLINE float Scale(Weapon* self, byte* player, int axis)
{
    if (Resolve(*reinterpret_cast<unsigned*>(player + 0x3dc)))
    {
        if (*reinterpret_cast<int*>(player + 0x262c) == 2)
            return self->Field<float>(0x2018 + axis);
        return self->Field<float>(0x2010 + axis);
    }
    return self->Field<float>(0x2020 + axis);
}

// @decomp va=0x140a59090 symbol=StartCounter_140A59090 status=cleaned name=StartCounter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartCounter_140A59090(Weapon* self)
{
    int& count = self->Field<int>(0x1674);
    if (count < 255)
        ++count;
    int value = count;
    if (!g_Active_1423312E8 || g_Enabled_1423312F8)
    {
        if (value == 1)
        {
            int& serial = self->Field<int>(0x2a04);
            serial = (serial + 1) % 1000;
        }
    }
    if (value != 1)
        return;
    float now = EffectiveTime(self);
    if (CanStart_140A55B60(self))
    {
        self->Field<float>(0x1374) = now;
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if (player)
        {
            float x = Scale(self, player, 0);
            self->Field<float>(0x1378) = x == 0.f ? 0.f : self->Field<float>(0x1380) / x;
            float y = Scale(self, player, 4);
            self->Field<float>(0x137c) = y == 0.f ? 0.f : self->Field<float>(0x1384) / y;
        }
    }
    if (ShouldDelay_140A59370(self))
    {
        self->Field<float>(0x13cc) = Delay_140A593E0(self);
        self->Field<float>(0x13c8) = now;
    }
}
}
} // namespace src_m2

// --- Merged from zqwc_client_cycle.cpp ---
namespace src_m3 {
namespace ClientWeaponCycle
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
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static FORCEINLINE float EffectiveTime(Weapon* self)
{
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    return time;
}

struct Angles { float pitch, yaw; };
struct ViewAngles { Angles aim; float roll; };
extern "C" bool CanPlay_140A46260(Weapon*, int);
extern "C" void SetStage_140A4E000(Weapon*, int);
extern "C" void GetAngles_140856C10(byte*, ViewAngles*);
extern "C" byte* g_Limit_142346688;
extern "C" float Delay_140A58FB0(Weapon*);

static FORCEINLINE bool Play(Weapon* self, int activity)
{
    int selected = Activity_140A57DC0(self, activity);
    return (selected != activity && Play_140A35C70(self, selected)) || Play_140A35C70(self, activity);
}

// @decomp va=0x140a45100 symbol=ClientCycle_140A45100 status=cleaned name=ClientCycle subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientCycle_140A45100(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (!CanPlay_140A46260(self, 23))
        return false;
    if (self->Field<byte*>(0x16b8)[0x278])
    {
        int stage = 0;
        int count = self->Field<int>(0x166c);
        if (count)
        {
            int index = self->Field<int>(0x1670);
            stage = !index ? 1 : (index >= count - 1 ? 3 : 2);
        }
        SetStage_140A4E000(self, stage);
    }
    if (self->Field<byte>(0x19f1))
        self->Field<byte>(0x13a4) = 1;
    self->Field<byte>(0x1640) = 1;
    self->Field<byte>(0x1641) = 1;
    SetState_140A43910(self, 14);

    ViewAngles angles;
    using Check = bool (*)(byte*);
    if (player && (*reinterpret_cast<Check**>(player))[0x4b8 / 8](player) && player[0x3a92] &&
        (*reinterpret_cast<Check**>(player))[0x4b8 / 8](player) && player[0x3a93])
        GetAngles_140856C10(player, &angles);
    else
        *reinterpret_cast<double*>(&angles.aim) = *reinterpret_cast<double*>(player + 0x1ebc);
    if (!(angles.aim.pitch < *reinterpret_cast<float*>(g_Limit_142346688 + 0x68) && Play(self, 543)))
        Play(self, 542);
    self->Field<byte>(0x1350) = 2;
    self->Field<float>(0x1304) = EffectiveTime(self);
    float duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    float now = EffectiveTime(self);
    float delay = Delay_140A58FB0(self) + now;
    float end = duration + self->Field<float>(0x1304);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    self->Field<float>(0x130c) = delay;
    return true;
}
}
} // namespace src_m3

// --- Merged from zqwc_client_detach.cpp ---
namespace src_m4 {
namespace ClientWeaponDetach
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


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

extern "C" byte g_Active_1423312E8;
extern "C" byte* g_Option_142346108;
extern "C" void FinishCharge_140A4C4F0(Weapon*, bool, int);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" void Cleanup_140A3FA00(Weapon*);
extern "C" void Reset_140A592B0(Weapon*);
extern "C" void Stop_1409F5690(Weapon*);
extern "C" void Clear_140A5DF00(Weapon*);
extern "C" void Notify_140A59870(Weapon*);
extern "C" void Hide_1407D9F20(Weapon*);
extern "C" void Detach_140A39620(Weapon*);
extern "C" bool CanKeep_14086E850(byte*, int);
extern "C" void Switch_1408700B0(byte*, int);
extern "C" void ClientNotify_140A3CC30(Weapon*);
extern "C" void Release_1406207F0(byte*);

// @decomp va=0x140a3ca50 symbol=ClientDetach_140A3CA50 status=cleaned name=ClientDetach subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientDetach_140A3CA50(Weapon* self)
{
    if (g_Active_1423312E8)
    {
        if (unsigned(self->Field<int>(0x1344)) - 5 <= 1 || GraceWindow_140A25F50(self) || self->Field<byte>(0x1661))
            FinishCharge_140A4C4F0(self, false, 0);
        Finish_140A46AE0(self);
    }
    if (self->Field<int>(0x166c) > 0 && self->Field<int>(0x1670) >= 1)
        Cleanup_140A3FA00(self);
    Reset_140A592B0(self);
    if (self->Field<byte>(0x1448))
        Stop_1409F5690(self);
    Clear_140A5DF00(self);
    SetState_140A43910(self, 0);
    if (self->Field<int>(0x1354) != -1)
        Notify_140A59870(self);
    if (!self->Field<byte*>(0x16b8)[0x26c])
    {
        Hide_1407D9F20(self);
        self->Field<byte>(0x438) = 0;
    }
    Detach_140A39620(self);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    _ReadWriteBarrier();
    if (player && unsigned(self->Field<int>(0x27e0)) - 1 > 4 &&
        (!*reinterpret_cast<int*>(g_Option_142346108 + 0x6c) || !CanKeep_14086E850(player, self->Field<int>(0x29c0))))
        Switch_1408700B0(player, self->Field<int>(0x29c0) + 1);
    ClientNotify_140A3CC30(self);
    self->Field<u64>(0xb30) = 0;
    self->Field<u64>(0xb38) = 0;
    self->Field<u64>(0xb40) = 0;
    self->Field<u64>(0xb48) = 0;
    self->Field<int>(0xb70) = 0;
    self->Field<s64>(0xb74) = -1;
    self->Field<int>(0xb7c) = -1;
    self->Field<float>(0xb80) = 0.f;
    if (byte* entity = Resolve(self->Field<unsigned>(0x6400)))
    {
        Release_1406207F0(entity);
        self->Field<unsigned>(0x6400) = ~0u;
    }
}
}
} // namespace src_m4

// --- Merged from zqwc_client_effect_scale.cpp ---
namespace src_m5 {
namespace ClientWeaponEffectScale
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" byte* g_ClientGlobals_14171F448;
extern "C" float Fraction_140A612E0(Weapon*);

static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


static FORCEINLINE __m128 CosSin(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(scaled, _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return value;
}

static FORCEINLINE float CosineEase(float f)
{
    return (1.0f - _mm_cvtss_f32(CosSin(f))) * 0.5f;
}

// @decomp va=0x140a60c70 symbol=EffectScale_140A60C70 status=cleaned name=WeaponEffectScale subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float EffectScale_140A60C70(Weapon* self)
{
    float elapsed = Time() - self->Field<float>(0x1408);
    float pulse = 0.0f;
    if (elapsed < 4.0f)
    {
        if (elapsed < 0.4f)
        {
            __m128 waves = CosSin(elapsed / 0.4f);
            pulse = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(waves), 0x55))) * 6.0f;
        }
        return CosineEase(1.0f - elapsed * 0.25f) * 1.5f + pulse;
    }
    if (!self->Field<bool>(0x134a) && self->Field<int>(0x13fc) <= 0)
        return (1.0f - CosineEase(Fraction_140A612E0(self))) * 1.5f;
    return 0.0f;
}
}
} // namespace src_m5

// --- Merged from zqwc_client_end.cpp ---
namespace src_m6 {
// Ends an active client weapon state, invoking its callback and playing the transition activity.

namespace ClientWeaponEnd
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
    void* callbacks[28];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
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
extern "C" byte* g_Option_142345E28;
extern "C" bool EndDefault_140A43B60(Weapon*, bool);
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" void Mark_140A360C0(Weapon*, bool);
extern "C" bool Play_140A58440(Weapon*, int);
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

static FORCEINLINE bool Enabled()
{
    return *reinterpret_cast<int*>(g_Option_142345E28 + 0x6c) != 0;
}

static FORCEINLINE Weapon* ActivityTarget(Weapon* self)
{
    return reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
}

// @decomp va=0x140a44520 symbol=ClientEnd_140A44520 status=cleaned name=ClientEnd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientEnd_140A44520(Weapon* self, bool early, bool alternate)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return false;
    if (!self->Field<byte>(0x13ab) || self->Field<byte>(0x13ac))
        return EndDefault_140A43B60(self, false);
    self->Field<byte>(0x1350) = 0;
    SetState_140A43910(self, 3);
    if (self->callbacks[19])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_14172406C, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[19], &arg, 1, nullptr, nullptr);
    }
    self->Field<byte>(0x1640) = 1;
    Mark_140A360C0(self, true);
    bool played = false;
    float duration = 0.f;
    if (alternate && Play_140A58440(self, 457))
    {
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        float& next = *reinterpret_cast<float*>(owner + 0x168c);
        next = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(duration + Time())));
        played = true;
    }
    else
    {
        Weapon* target;
        if (early)
        {
            if (!Enabled())
                goto fallback;
            if (Play_140A58440(self, 456))
                goto success;
            if (!Enabled())
            {
                target = ActivityTarget(self);
                goto play;
            }
        }
        target = ActivityTarget(self);
        if (self->Field<int>(0x1328) == 541)
            goto play;
        if (!Play_140A58440(target, 455))
            goto fallback;
success:
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        played = true;
        goto done;
fallback:
        target = ActivityTarget(self);
play:
        Play_140A58440(target, 468);
    }
done:
    float end = duration + Time();
    self->Field<float>(0x1340) = end;
    float limit = self->Field<float>(0xb80);
    if (limit != 0.f)
        end = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(end), _mm_set_ss(limit)));
    if (!early || !self->Field<byte>(0x19f7))
        self->Field<float>(0x1308) = end;
    return played;
}
}
} // namespace src_m6

// --- Merged from zqwc_client_events.cpp ---
namespace src_m7 {
namespace ClientWeaponEvents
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


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


struct SavedTags
{
    int count;
    byte* state;
};
struct Event { byte data[52]; };
struct TimedEvent
{
    double start;
    Event event;
};
extern "C" double Now_140466C00();
extern "C" void Clear_140A5DF00(Weapon*);
extern "C" void SaveTags_14086FEA0(byte*, SavedTags*, Weapon*);
extern "C" void Trigger_1406814B0(byte*, int, int);
extern "C" void PlayEvent_140A3FC40(Weapon*, Event*);

// @decomp va=0x140a5e110 symbol=ClientEvents_140A5E110 status=cleaned name=ClientEvents subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientEvents_140A5E110(Weapon* self)
{
    if (self->Field<byte>(0x3204) && Now_140466C00() > self->Field<double>(0x3208) + double(0.1f))
    {
        Clear_140A5DF00(self);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = bool (*)(byte*);
        if (owner && (*reinterpret_cast<Player**>(owner))[0x4b8 / 8](owner))
        {
            SavedTags saved;
            SaveTags_14086FEA0(owner, &saved, self);
            Trigger_1406814B0(owner, self->Field<int>(0x29c0) ? 3 : 2, (self->Field<unsigned>(0x3210) >> 14) & 1023);
            if (saved.state)
                *reinterpret_cast<int*>(saved.state + 0x12c) = saved.count;
            if (self->Field<byte>(0xff0))
            {
                int index = self->Field<int>(0x24e4);
                int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
                int selected = Activity_140A57DC0(self, activity);
                if (selected == 468 || !Play_140A35C70(self, selected))
                    Play_140A35C70(self, 468);
                selected = Activity_140A57DC0(self, 499);
                if (selected == 499 || !Play_140A35C70(self, selected))
                    Play_140A35C70(self, 499);
            }
        }
        self->Field<byte>(0x3204) = 0;
        return;
    }
    if (self->Field<int>(0x2abc))
    {
        auto& record = (&self->Field<TimedEvent>(0x2ac0))[self->Field<int>(0x2ab8)];
        double start = record.start;
        double baseline = self->Field<float>(0x29fc);
        double delay = (*reinterpret_cast<u16*>(record.event.data + 0x1e) & 8191) * 0.0001f;
        if (Now_140466C00() >= start && delay + baseline < Now_140466C00())
        {
            int next = (self->Field<int>(0x2ab8) + 1) % 16;
            --self->Field<int>(0x2abc);
            self->Field<int>(0x2ab8) = next;
            if (&record.event)
                PlayEvent_140A3FC40(self, &record.event);
        }
    }
    for (int i = 0; i < self->Field<int>(0x2ec0); ++i)
        PlayEvent_140A3FC40(self, &self->Field<Event>(0x2ec4) + i);
    self->Field<int>(0x2ec0) = 0;
}
}
} // namespace src_m7
