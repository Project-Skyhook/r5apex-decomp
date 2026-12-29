// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_client_projectile_callbacks.cpp ---
namespace src_m0 {
// Source Engine game/shared: Client projectile callbacks.

namespace
{
struct Callback
{
    void (*function)(byte*);
    u64 data;
    int flags;
};
struct ThinkSlot
{
    Callback callback;
    byte reserved[12];
    int tick;
    byte pad[8];
};
struct GlobalState
{
    byte pad[0x10];
    float time;
};
}

extern "C" GlobalState* g_ThinkGlobals_14171F448;
extern "C" int FindThink_1407D6F10(byte*, const char*);
extern "C" int RegisterThink_1407D6FA0(byte*, const char*);
extern "C" void UpdateThink_1407D7290(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_1407D6F10(self, name);
    if (index == -1)
        index = RegisterThink_1407D6FA0(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    Callback thunk = {callback, 0, 0};
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x788)[index].callback = thunk;
    UpdateThink_1407D7290(self, g_ThinkGlobals_14171F448->time, name);
}

extern "C" void ProjectileThink_1409E54A0(byte*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" const char* g_Velocity_14172C2F8;
extern "C" const char* g_Position_14172C310;

// @decomp va=0x1409e46d0 symbol=ProjectileCallbacks_1409E46D0 status=cleaned name=ProjectileCallbacks subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileCallbacks_1409E46D0(byte* self)
{
    byte*& def = Field<byte*>(self, 0x1330);
    if (def)
    {
        Field<void*>(self, 0x24a0) = Field<void*>(def, 0x230);
        Field<void*>(self, 0x24a8) = Field<void*>(def, 0x238);
        Field<void*>(self, 0x24b0) = Field<void*>(def, 0x240);
        Field<void* volatile>(self, 0x24b8) = Field<void*>(def, 0x248);
        Field<void*>(self, 0x24c0) = Field<void*>(def, 0x250);
        if (Field<void*>(self, 0x24b8) && Field<void*>(self, 0x24c0))
        {
            Warn_140464C60("Weapon %s has both %s and %s defined; pick one", def + 6, g_Velocity_14172C2F8, g_Position_14172C310);
            Field<void*>(self, 0x24b8) = nullptr;
        }
    }
    else
    {
        Field<void*>(self, 0x24a0) = nullptr;
        Field<void*>(self, 0x24a8) = nullptr;
        Field<void*>(self, 0x24b0) = nullptr;
        Field<void*>(self, 0x24b8) = nullptr;
        Field<void*>(self, 0x24c0) = nullptr;
    }
    using Query = bool (*)(byte*);
    if (!Field<Query*>(self, 0)[0x3c0/8](self))
        return;
    if (!Field<void*>(self, 0x24b8) && !Field<void*>(self, 0x24c0))
    {
        Callback thunk = {nullptr, 0, -1};
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x788)[index].callback = thunk;
        int& tick = Field<ThinkSlot*>(self, 0x788)[GetIndex(self, "PST")].tick;
        if (tick != -1)
            tick = -1;
        unsigned& flags = Field<unsigned>(self, 0x58);
        if (!(_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> 22)) & 1) && Field<int>(self, 0x50c) < 0)
        {
            for (int i = 0; i < Field<int>(self, 0x7a0); ++i)
                if (Field<ThinkSlot*>(self, 0x788)[i].tick >= 0)
                    return;
            flags |= 1 << 22;
        }
    }
    else
        Schedule(self, "PST", ProjectileThink_1409E54A0);
}
} // namespace src_m0

// --- Merged from zqwc_client_queue.cpp ---
namespace src_m1 {
namespace ClientQueue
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


struct PackedWeaponState
{
    u32 values[7];
    u32 index : 14;
    u32 mode : 2;
    u32 sequence : 13;
    u32 flagA : 1;
    u32 flagB : 1;
    u32 flagC : 1;
    u32 flagD : 1;
    u32 target : 14;
    u32 slot : 11;
    byte state;
    u32 tail[3];
};

static DECOMP_NOINLINE PackedWeaponState* CopyWeaponState_140A5E030(PackedWeaponState* dst, const PackedWeaponState* src)
{
    dst->values[0] = src->values[0];
    dst->values[1] = src->values[1];
    dst->values[2] = src->values[2];
    dst->values[3] = src->values[3];
    dst->values[4] = src->values[4];
    dst->values[5] = src->values[5];
    dst->values[6] = src->values[6];
    dst->index = src->index;
    dst->mode = src->mode;
    dst->sequence = src->sequence;
    dst->flagA = src->flagA;
    dst->flagB = src->flagB;
    dst->flagC = src->flagC;
    dst->flagD = src->flagD;
    dst->target = src->target;
    dst->slot = src->slot;
    dst->state = src->state;
    dst->tail[0] = src->tail[0];
    dst->tail[1] = src->tail[1];
    dst->tail[2] = src->tail[2];
    return dst;
}


struct TimedState
{
    double time;
    PackedWeaponState state;
};
extern "C" byte g_Pending_142342EF0[];
extern "C" byte* g_Delay_142342FF8;
extern "C" void Append_1404D4880(void*, int*);
extern "C" double Now_140466C00();
extern "C" bool Blocked_14066CE30(byte*);

static FORCEINLINE void Register(Weapon* self)
{
    if (self->Field<int>(0x2abc) <= 0 && self->Field<int>(0x2ec0) <= 0 && !self->Field<byte>(0x3204))
    {
        int id = self->Field<int>(8);
        Append_1404D4880(g_Pending_142342EF0, &id);
    }
}

// @decomp va=0x140a3fa80 symbol=QueueState_140A3FA80 status=cleaned name=QueueState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void QueueState_140A3FA80(Weapon* self, const PackedWeaponState* state)
{
    if (state->sequence)
    {
        if (self->Field<int>(0x2abc) >= 16)
            return;
        Register(self);
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Check = bool (*)(byte*);
        bool delayed = owner && (*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner) && owner[0x3a92] ? !Blocked_14066CE30(owner) : false;
        int& index = self->Field<int>(0x2ab4);
        auto* queue = &self->Field<TimedState>(0x2ac0);
        CopyWeaponState_140A5E030(&queue[index].state, state);
        float delay = delayed ? *reinterpret_cast<float*>(g_Delay_142342FF8 + 0x68) : 0.f;
        double now = Now_140466C00();
        reinterpret_cast<TimedState*>(self)[s64(index) + 0xab].time = delay + now;
        index = (index + 1) % 16;
        ++self->Field<int>(0x2abc);
    }
    else
    {
        int count = self->Field<int>(0x2ec0);
        if (count >= 16)
            return;
        if (self->Field<int>(0x2abc) <= 0 && count <= 0 && !self->Field<byte>(0x3204))
        {
            int id = self->Field<int>(8);
            Append_1404D4880(g_Pending_142342EF0, &id);
            count = self->Field<int>(0x2ec0);
        }
        self->Field<int>(0x2ec0) = count + 1;
        auto* queue = &self->Field<PackedWeaponState>(0x2ec4);
        CopyWeaponState_140A5E030(&queue[count], state);
    }
}
}
} // namespace src_m1

// --- Merged from zqwc_client_refresh.cpp ---
namespace src_m2 {
namespace ClientWeaponRefresh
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
extern "C" int g_CallbackSeeds_14172421C;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void Update_140A5E910(Weapon*, bool);
extern "C" void Activate_140A5FC90(Weapon*, byte);
extern "C" void Refresh_140A5FB10(Weapon*);
extern "C" void Adjust_140A5F810(Weapon*);
extern "C" void Apply_140A608B0(Weapon*, bool);
extern "C" int g_CallbackSeeds_141724234;
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void Finish_140A46E00(Weapon*);
extern "C" byte Mode_140A5C6F0(Weapon*);
extern "C" int Index_140A25F00(Weapon*);
extern "C" void Notify_140683480(byte*, void*, int, int);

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

// @decomp va=0x140a5e3a0 symbol=ClientRefresh_140A5E3A0 status=cleaned name=ClientRefresh subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientRefresh_140A5E3A0(Weapon* self)
{
    if (self->Field<int>(0x1344) == 7 && self->Field<float>(0x1678) >= *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28))
        Finish_140A46E00(self);
    self->Field<byte>(0x3930) = 0;
    Update_140A5E910(self, false);
    byte mode = Mode_140A5C6F0(self);
    if (mode != self->Field<byte>(0x2a78))
    {
        Activate_140A5FC90(self, 2);
        Activate_140A5FC90(self, 3);
        self->Field<byte>(0x2a78) = mode;
    }
    else
        Activate_140A5FC90(self, 0);
    Refresh_140A5FB10(self);
    Adjust_140A5F810(self);
    Apply_140A608B0(self, false);

    unsigned handle = g_Player_14172E9CC.value;
    if (handle != ~0u)
    {
        const Entry& slot = g_ClientEntries_141F33F58[int(handle & 65535)];
        byte* player = slot.serial == g_Player_14172E9CC.serial ? slot.entity : nullptr;
        if (player && player[0x3a92])
            Notify_140683480(player, self->Field<void*>(0x3910), self->Field<int>(0x3918), Index_140A25F00(self));
    }
    if (self->Field<byte>(0x1449) != self->Field<byte>(0x1448))
    {
        ScriptArg arg;
        if (self->Field<byte>(0x1448))
            Callback(self, 37, g_CallbackSeeds_14172421C, arg);
        else
            Callback(self, 38, g_CallbackSeeds_141724234, arg);
        self->Field<byte>(0x1449) = self->Field<byte>(0x1448);
    }
}
}
} // namespace src_m2

// --- Merged from zqwc_client_release.cpp ---
namespace src_m3 {
namespace ClientWeaponRelease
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


extern "C" bool g_Predict_1423312E8;
extern "C" bool g_First_1423312F8;
extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" void ReleaseEffects_140A4A080(Weapon*);
extern "C" void Clear_140A46B10(Weapon*);
extern "C" float Charge_140A50AA0(Weapon*);
extern "C" bool Fire_140A45380(Weapon*);
extern "C" float Delay_140A58FB0(Weapon*);
extern "C" void Studio_1407CA870(Weapon*);
extern "C" float SequenceTime_1401D6100(byte*, int, float*);
extern "C" bool IsActive_1407CF1D0(void*, Weapon*);
extern "C" void ClientSelect_140A440A0(Weapon*, bool);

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

// @decomp va=0x140a46bb0 symbol=ClientRelease_140A46BB0 status=cleaned name=ClientRelease subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientRelease_140A46BB0(Weapon* self)
{
    if (!g_Predict_1423312E8 || g_First_1423312F8)
    {
        if (!self->Field<byte>(0x3969))
            return;
        self->Field<byte>(0x3969) = 0;
        if (self->Field<byte>(0x1df7))
            ReleaseEffects_140A4A080(self);
    }
    if (g_Predict_1423312E8)
    {
        self->Field<float>(0x1340) = 0.f;
        ClientIdle_140A439B0(self);
    }
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Get = byte* (*)(byte*);
    if (owner)
    {
        byte* player = (*reinterpret_cast<Get**>(owner))[0x550 / 8](owner);
        if (!player)
        {
            const unsigned& handle = *reinterpret_cast<unsigned*>(owner + 0x124);
            if (handle == ~0u)
                goto resolved;
            const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
            player = entry.serial == (handle >> 16) ? entry.entity : nullptr;
            _ReadWriteBarrier();
            if (!player)
                goto resolved;
        }
        if (player[0x3a93])
            Clear_140A46B10(self);
    }
resolved:
    if (!g_Predict_1423312E8)
        return;
    if (self->Field<byte>(0x1df6) && Time() >= self->Field<float>(0x1678) &&
        (!self->Field<byte>(0x1d5f) || !(Charge_140A50AA0(self) < 1.f)))
    {
        self->Field<byte>(0x1680) = 1;
        Fire_140A45380(self);
        self->Field<byte>(0x1680) = 0;
    }
    float now = Time();
    float end = now + Delay_140A58FB0(self);
    float next = self->Field<float>(0x130c);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(self->Field<float>(0x1308))));
    float duration = Duration(self, self->Field<int>(0xf2c));
    self->Field<float>(0x1304) = now;
    self->Field<float>(0x1678) = now;
    self->Field<float>(0x1340) = now + duration;
    if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4 && owner &&
        IsActive_1407CF1D0((*reinterpret_cast<Get**>(owner))[0x848 / 8](owner), self))
        ClientSelect_140A440A0(self, true);
}
}
} // namespace src_m3

// --- Merged from zqwc_client_reload.cpp ---
namespace src_m4 {
namespace ClientWeaponReload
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


struct Tags
{
    byte pad[0xe2];
    short tags[37];
    unsigned count;
};
extern "C" int Sequence_1405FA240(Weapon*, int);
extern "C" size_t GetTags_140A25FB0(Weapon*, short*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" void Trigger_1406814B0(byte*, int, int);

// @decomp va=0x140a4bd40 symbol=ClientReload_140A4BD40 status=cleaned name=ClientReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientReload_140A4BD40(Weapon* self, bool notify)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    float duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    if (notify)
    {
        int length = _mm_cvttss_si32(_mm_set_ss(duration * 100.f));
        if (self->Field<byte>(0x1d18))
        {
            byte alternate = self->Field<byte>(0x13af);
            int loop = Sequence_1405FA240(self, 523);
            int end = Sequence_1405FA240(self, alternate ? 525 : 524);
            int maximum = self->Field<int>(0x1b58);
            unsigned capacity = maximum <= 0 ? 0 : maximum;
            unsigned ammo = self->Field<unsigned>(0x1334);
            unsigned missing = ammo > capacity ? 0 : capacity - ammo;
            int repeats = missing / self->Field<unsigned>(0x1b80);
            float total = Duration_140A4C820(self, loop) * repeats + duration;
            length = int((Duration_140A4C820(self, end) + total) * 100.f);
        }
        auto* tags = *reinterpret_cast<Tags**>(player + 0x3068);
        size_t previous;
        if (!tags)
        {
            previous = 0;
            tags = nullptr;
        }
        else
        {
            short extra[6] = { -1, -1, -1, -1, -1, -1 };
            size_t count = GetTags_140A25FB0(self, extra);
            previous = tags->count;
            Copy_14119E100(tags->tags + previous, extra, count * sizeof(short));
            tags->count += unsigned(count);
        }
        Trigger_1406814B0(player, self->Field<int>(0x29c0) ? 3 : 2, length);
        if (tags)
            tags->count = unsigned(previous);
    }
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
}
}
} // namespace src_m4

// --- Merged from zqwc_client_reset_slots.cpp ---
namespace src_m5 {
namespace ClientWeaponSlots
{
struct Weapon
{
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

// @decomp va=0x140a55430 symbol=ResetWeaponSlots_140A55430 status=cleaned name=ResetWeaponSlots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponSlots_140A55430(Weapon* self, bool tags, bool secondary)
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
            if (secondary)
            {
                if (self->secondary[i] != -1)
                    self->secondary[i] = -1;
                if (self->counts[i] != 0)
                    self->counts[i] = 0;
                if (self->starts[i] != 0.f)
                    self->starts[i] = -1.f;
            }
            if (tags && self->tags[i] != -1)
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
}
} // namespace src_m5

// --- Merged from zqwc_client_scale_effect.cpp ---
namespace src_m6 {
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientWeaponEffect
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
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


struct Vector
{
    float x,y,z;
    FORCEINLINE void Scale(float factor)
    {
        x = factor*x;
        y = factor*y;
        z = factor*z;
    }
};
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void Base_1405F0D90(Weapon*, Vector*);
extern "C" float Charge_140A50AA0(byte*);
extern "C" float EffectScale_140A60C70(byte*);
extern "C" float Fov_140861560(byte*);
extern "C" Weapon* Active_1407D0870(byte*);
extern "C" float ZoomFov_140A5B2C0(Weapon*);
extern "C" float Factor_140860F40();
extern "C" float Floor_141201848(float);

static FORCEINLINE byte* Local()
{
    unsigned handle = g_Player_14172E9CC.value;
    if (handle == ~0u)
        return nullptr;
    unsigned serial = g_Player_14172E9CC.serial;
    const auto& entry = *(Entry*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&g_ClientEntries_141F33F58[int(handle & 65535)]));
    return entry.serial == serial ? entry.entity : nullptr;
}

static FORCEINLINE float CosineEase(float fraction)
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
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}

// @decomp va=0x140a5e5e0 symbol=ScaleWeaponEffect_140A5E5E0 status=cleaned name=ScaleWeaponEffect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScaleWeaponEffect_140A5E5E0(Weapon* self, Vector* v)
{
    Base_1405F0D90(self,v);
    if (self->Field<Weapon*>(0x16a8)->Field<bool>(0x27f))
        v->Scale(CosineEase(Charge_140A50AA0(reinterpret_cast<byte*>(self)-16)));
    if (self->Field<Weapon*>(0x16a8)->Field<bool>(0x280))
        v->Scale(EffectScale_140A60C70(reinterpret_cast<byte*>(self)-16));
    if (self->Field<Weapon*>(0x16a8)->Field<float>(0x294) == 0.0f)
        return;

    using Check = bool(*)(byte*);
    using Get = byte*(*)(byte*);
    byte* owner = Resolve(self->Field<unsigned>(0x42c));
    if (!owner || !(*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner))
        return;
    byte* player = (*reinterpret_cast<Get**>(owner))[0x550 / 8](owner);
    if (Local() != player)
        return;
    float fov = Fov_140861560(player);
    Weapon* weapon = Active_1407D0870(player);
    float zoom = weapon && Resolve(weapon->Field<unsigned>(0x1300)) ? ZoomFov_140A5B2C0(weapon) : 40.0f;
    int rounded = int(Floor_141201848(Factor_140860F40()*zoom + 0.5f));
    float scale = float(fabs(double((fov - rounded) / self->Field<Weapon*>(0x16a8)->Field<float>(0x294))));
    v->Scale(_mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(scale),_mm_setzero_ps()),_mm_set_ss(1.0f))));
}
}
} // namespace src_m6

// --- Merged from zqwc_client_select.cpp ---
namespace src_m7 {
namespace ClientWeaponSelect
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

static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


struct Parameters
{
    void* source;
    void* target;
    int index;
};
extern "C" void Reset_140A592B0(Weapon*);
extern "C" void Stop_140A4C3A0(Weapon*);
extern "C" void Cancel_140A46BB0(Weapon*);
extern "C" void Prepare_140A42B40(Weapon*, bool);
extern "C" void Apply_1407D7180(Parameters*, Weapon*, Parameters, float, void*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" void ClientNotify_140A3CC30(Weapon*);
extern "C" void Clear_140A59870(Weapon*);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}

// @decomp va=0x140a440a0 symbol=ClientSelect_140A440A0 status=cleaned name=ClientSelect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientSelect_140A440A0(Weapon* self, bool alternate)
{
    if (!Owner(self->Field<unsigned>(0x1300)))
        return false;
    int state = self->Field<int>(0x1344);
    if (state == 11)
        return false;
    byte* globals;
    if (state == 2 || ((globals = g_ClientGlobals_14171F448), state == 4 &&
        self->Field<float>(0x1e2c) > self->Field<float>(0x1308) - *reinterpret_cast<float*>(globals + 0x28)) || self->Field<byte>(0x2a50))
        return true;

    self->Field<byte>(0x2a50) = 1;
    self->Field<byte>(0x13aa) = alternate;
    self->Field<byte>(0x1350) = 0;
    self->Field<int>(0x134c) = 0;
    if (self->Field<float>(0x165c) == -1.f && (!self->Field<byte>(0x1d5e) || self->Field<float>(0x1654) != 1.f))
        self->Field<float>(0x165c) = self->Field<float>(0x1e64) + *reinterpret_cast<float*>(globals + 0x28);

    Reset_140A592B0(self);
    Stop_140A4C3A0(self);
    if (self->Field<int>(0x1344) == 7 && self->Field<float>(0x1678) > Time())
        Cancel_140A46BB0(self);
    Prepare_140A42B40(self, true);
    self->Field<byte>(0x134a) = 0;
    Parameters params;
    params.source = nullptr;
    params.target = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    params.index = -1;
    Apply_1407D7180(&params, self, params, 0.f, nullptr);
    float duration = 0.f;
    if (self->Field<int>(0x1344) != 12 || !(self->Field<byte>(0x1364) & 2))
    {
        byte* owner = Owner(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if ((player && player[0x2604] && TryPlay_140A58440(self, 454)) || TryPlay_140A58440(self, 453))
            duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    }
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    SetState_140A43910(self, 2);
    ClientNotify_140A3CC30(self);
    if (self->Field<int>(0x1354) != -1)
        Clear_140A59870(self);
    self->Field<byte>(0x13a8) = 0;
    self->Field<byte>(0x2a50) = 0;
    return true;
}
}
} // namespace src_m7
