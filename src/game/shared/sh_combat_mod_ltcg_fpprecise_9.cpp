// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zqwc_client_trace_origin.cpp ---
namespace src_m0 {
namespace ClientTrace
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Vec { float x, y, z; };
struct alignas(16) Ray
{
    Vec start;
    int pad;
    Vec delta;
    int zeros[9];
    __m128 axis;
    void* transform;
    int flags;
    bool line;
    bool swept;
    short unused;
    void* user;
};
struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};
struct Trace
{
    byte unused[16];
    Vec end;
    byte rest[0x164];
};
struct Engine
{
    void (**table)(Engine*, Ray*, int, Filter*, Trace*);
};

extern "C" Engine* g_Trace_14D413E80;
extern "C" void* g_Filter_141478F30;
extern "C" byte* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, const Vec*);

// @decomp va=0x140a51ab0 symbol=TraceOrigin_140A51AB0 status=cleaned name=TraceOrigin subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec* TraceOrigin_140A51AB0(Weapon* self, Vec* result, byte* owner, const Vec* end)
{
    if (self->Field<byte*>(0x16b8)[0x281])
    {
        Vec temp = *end;
        *result = temp;
        return result;
    }
    using Origin = void (*)(byte*, Vec*);
    Vec start;
    (*reinterpret_cast<Origin**>(owner))[0x638 / 8](owner, &start);
    float x = start.x - end->x;
    float y = start.y - end->y;
    float z = start.z - end->z;
    float distance = y * y + x * x + z * z;
    if (float(fabs(double(distance))) <= 0.0009765625f)
    {
        Vec temp = *end;
        _ReadWriteBarrier();
        *result = temp;
        return result;
    }
    Filter filter;
    filter.table = &g_Filter_141478F30;
    filter.ignore = owner;
    filter.second = nullptr;
    filter.flags = 15;
    Ray ray;
    ray.delta = {end->x - start.x, end->y - start.y, end->z - start.z};
    ray.swept = ray.delta.y * ray.delta.y + ray.delta.x * ray.delta.x + ray.delta.z * ray.delta.z != 0.f;
    *reinterpret_cast<u64*>(&ray.zeros[6]) = 0;
    *reinterpret_cast<u64*>(&ray.zeros[4]) = 0;
    ray.zeros[8] = 0;

    ray.transform = nullptr;
    ray.flags = 0;
    ray.user = nullptr;
    *reinterpret_cast<u64*>(&ray.zeros[2]) = 0;
    *reinterpret_cast<u64*>(&ray.zeros[0]) = 0;
    ray.pad = 0;
    filter.group = 0;
    Engine* engine = g_Trace_14D413E80;
    auto* table = engine->table;
    ray.axis = _mm_setr_ps(0,0,1,0);
    ray.line = true;
    ray.start.x = start.x;
    ray.start.y = start.y;
    ray.start.z = start.z;

    Trace trace;
    table[3](engine, &ray, 0x200420b, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
        DrawTrace_1405A9CA0(&trace, end);
    Vec temp = trace.end;
    *result = temp;
    return result;
}
}
} // namespace src_m0

// --- Merged from zqwc_client_trigger.cpp ---
namespace src_m1 {
namespace ClientWeaponTrigger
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
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


static FORCEINLINE byte* Other(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" bool CanSwitch_140A3DE40(Weapon*, Weapon*);
extern "C" void SwitchSlot_1407CFD80(Weapon*, unsigned);
extern "C" void Select_1407CFFD0(Weapon*, Weapon*);
extern "C" bool Ready_140A5AC80(Weapon*);
extern "C" bool ChargeInput_140A44A70(Weapon*, bool, bool);
extern "C" bool Alternate_140A45100(Weapon*);
extern "C" bool Fire_140A45380(Weapon*);
extern "C" void Release_140A44FB0(Weapon*);
extern "C" void Idle_140A439B0(Weapon*);
extern "C" void ClientSelect_140A440A0(Weapon*, bool);

static FORCEINLINE bool TryFire(Weapon* self, bool forced)
{
    if (self->Field<float>(0x1d34) != 0.f && !self->Field<byte>(0x1d4c))
        return ChargeInput_140A44A70(self, forced, true);
    if (self->Field<byte*>(0x16b8)[0x277] &&
        (self->Field<int>(0x27e0) != 3 || !self->Field<byte>(0x13a8)))
        return Alternate_140A45100(self);
    return Fire_140A45380(self);
}

// @decomp va=0x140a42730 symbol=ClientTrigger_140A42730 status=cleaned name=ClientTrigger subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientTrigger_140A42730(Weapon* self, bool forced)
{
    using Get = Weapon* (*)(Weapon*);
    Weapon* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    Weapon* player = owner ? owner->Field<Get*>(0)[0x550 / 8](owner) : nullptr;
    signed char slot = (&player->Field<signed char>(0x1716))[self->Field<unsigned>(0x29c0)];
    Weapon* other = nullptr;
    if (slot != -1)
    {
        Weapon* inventory = (Weapon*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)player->Field<Get*>(0)[0x850 / 8](player)));
        if (byte(slot) < 6)
            other = reinterpret_cast<Weapon*>(Other((&inventory->Field<volatile unsigned>(0x2c))[slot]));
    }
    if (other != self && CanSwitch_140A3DE40(self, other))
    {
        if (other)
            SwitchSlot_1407CFD80(player, self->Field<unsigned>(0x29c0));
        else
            Select_1407CFFD0(player, self);
        return;
    }
    bool held = !forced && (!self->Field<byte>(0x1b08) || (player->Field<byte>(0x25dc) & 1));
    if (self->Field<float>(0x1d34) != 0.f || held || self->Field<byte>(0x1350) == 1)
    {
        if (self->Field<byte>(0x1350) == 1)
            self->Field<byte>(0x1350) = 2;
        if ((self->Field<byte>(0x1a0d) || Ready_140A5AC80(self)) && TryFire(self, forced))
            return;
    }
    if (!held && self->Field<float>(0x1d34) == 0.f && self->Field<byte>(0x1350) != 2)
    {
        if (self->Field<byte*>(0x16b8)[0x277])
            Release_140A44FB0(self);
        else if (self->Field<byte>(0x1b00) && (self->Field<byte>(0x1a0d) || Ready_140A5AC80(self)))
            TryFire(self, forced);
        else
            Idle_140A439B0(self);
        return;
    }
    if (self->Field<int>(0x1354) == -1 && (self->Field<byte>(0x1b09) || !Ready_140A5AC80(self)))
        ClientSelect_140A440A0(self, false);
}
}
} // namespace src_m1

// --- Merged from zqwc_client_view_model.cpp ---
namespace src_m2 {
namespace ClientWeaponViewModel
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
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



extern "C" void BaseUpdate_1405F81D0(Weapon*, int);
extern "C" byte* g_Clients_16570C5C0;
extern "C" bool InFirst_1407D48A0(Weapon*);
extern "C" int g_Allocating_14D4138EC;
extern "C" void* Alloc_14061E330(int);
extern "C" Weapon* Construct_14062C860(void*, Weapon*);
extern "C" void Release_1405FA430(byte*);
extern "C" void SetModel_1407DBE00(Weapon*, int);
extern "C" void Create_140A3D190(Weapon*);
extern "C" bool g_Release_14D41277E;
extern "C" bool Check_140A5BF30(Weapon*);
extern "C" void Refresh_140620230(Weapon*);

static FORCEINLINE bool HasOwner(const unsigned& handle)
{
    if (handle == ~0u)
        return 0;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) && entry.entity;
}

// @decomp va=0x140a3a3e0 symbol=ViewModelUpdate_140A3A3E0 status=cleaned name=ViewModelUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ViewModelUpdate_140A3A3E0(Weapon* view, int update)
{
    BaseUpdate_1405F81D0(view, update);
    auto* owner = reinterpret_cast<Weapon*>(Resolve(view->Field<unsigned>(0x12e8)));
    bool needed = false;
    using Check = bool (*)(Weapon*);
    if (owner && owner->Field<Check*>(0)[0x598 / 8](owner))
    {
        Weapon* player = owner->Field<Check*>(0)[0x598 / 8](owner) ? owner : nullptr;
        if (g_Clients_16570C5C0[s64(player->Field<int>(0x1a34)) * 0x1ac8 + 0x95c] &&
            (!view->Field<Weapon*>(0x16a0)->Field<int>(0x264) ||
             InFirst_1407D48A0(reinterpret_cast<Weapon*>(reinterpret_cast<byte*>(view) - 0x18))))
            needed = true;
    }
    Weapon* self = reinterpret_cast<Weapon*>(reinterpret_cast<byte*>(view) - 0x18);
    int model;
    if (!HasOwner(view->Field<unsigned>(0x12e8)) && view->Field<int>(0x1308))
        model = view->Field<int>(0x12fc) > 0 ? view->Field<int>(0x12fc) : view->Field<int>(0x1308);
    else
        model = view->Field<int>(0x12fc) > 0 ? view->Field<int>(0x12fc) : view->Field<int>(0x1300);
    Weapon*& child = view->Field<Weapon*>(0x2a68);
    int index = view->Field<int>(0x141c);
    if ((view->Field<short>(0x90) != model || needed) &&
        ((index >= 0 && view->Field<byte*>(0x16a0)[s64(index) * 256 + 0x581d8]) || view->Field<u16>(0x27ee)))
    {
        if (!child)
        {
            ++g_Allocating_14D4138EC;
            void* memory = Alloc_14061E330(0x13c0);
            Weapon* created = memory ? Construct_14062C860(memory, self) : nullptr;
            --g_Allocating_14D4138EC;
            view->Field<Weapon* volatile>(0x2a68) = created;
            if (view->Field<byte>(0xfd8))
                created->Field<byte>(0xff0) = 1;
        }
    }
    else if (child)
    {
        Release_1405FA430(&child->Field<byte>(0x18));
        child = nullptr;
    }
    int id = view->Field<int>(0x1420);
    Weapon*& secondary = view->Field<Weapon*>(0x63d8);
    if (id >= 0)
    {
        if (secondary)
        {
            if (secondary->Field<short>(0xa8) != id)
                SetModel_1407DBE00(secondary, id);
        }
        else
            Create_140A3D190(self);
    }
    else if (secondary)
    {
        using Release = void (*)(byte*);
        if (g_Release_14D41277E)
            secondary->Field<Release*>(0x18)[2](&secondary->Field<byte>(0x18));
        secondary = nullptr;
    }
    if (update == 1 || !owner || !owner->Field<byte>(0x98e))
        view->Field<byte>(0x976) = 1;
    if (child)
        child->Field<byte>(0x1300) = 1;
    view->Field<int>(0x2a64) = view->Field<int>(0x1318);
    if (view->Field<byte>(0x7e4) && !Check_140A5BF30(self))
        Refresh_140620230(self);
}
}
} // namespace src_m2

// --- Merged from zqwc_client_visible.cpp ---
namespace src_m3 {
namespace ClientWeaponVisible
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
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



union Handle
{
    unsigned value;
    struct { u16 index, serial; };
};
extern "C" volatile Handle g_Player_14172E9CC;
using Check = bool (*)(Weapon*);
using Get = Weapon* (*)(Weapon*);
using Query = bool (*)(void*, int);
extern "C" Query* g_View_1422D0710;
extern "C" bool IsActive_1407CF1D0(Weapon*, Weapon*);
extern "C" Weapon* Slot_1407CFAB0(Weapon*, int);
extern "C" bool Visible_140A3ACA0(Weapon*);

static FORCEINLINE Weapon* InSlot(Weapon* inventory, unsigned slot, int offset = 0x44)
{
    const unsigned& handle = (&inventory->Field<unsigned>(offset))[slot];
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Weapon*>(entry.entity) : nullptr;
}

// @decomp va=0x140a3af50 symbol=ClientVisible_140A3AF50 status=cleaned name=ClientVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientVisible_140A3AF50(Weapon* self)
{
    int model;
    if (!Resolve(self->Field<unsigned>(0x1300)) && self->Field<int>(0x1320))
        model = self->Field<int>(0x1314) > 0 ? self->Field<int>(0x1314) : self->Field<int>(0x1320);
    else
        model = self->Field<int>(0x1314) > 0 ? self->Field<int>(0x1314) : self->Field<int>(0x1318);
    if (!model)
        return false;
    auto* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    if (owner)
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owner->Field<unsigned>(0x394) >> 13)) & 1)
            return false;
        unsigned local = g_Player_14172E9CC.value;
        if (local != ~0u)
        {
            const Entry& entry = g_ClientEntries_141F33F58[int(local & 65535)];
            if (entry.serial == g_Player_14172E9CC.serial && entry.entity &&
                !(*reinterpret_cast<s64*>(entry.entity + 0x9e8) & owner->Field<s64>(0x9e8)))
                return false;
        }
        if (owner->Field<Check*>(0)[0x598 / 8](owner) &&
            IsActive_1407CF1D0(owner->Field<Get*>(0)[0x848 / 8](owner), self))
            return true;
        unsigned slot = self->Field<unsigned>(0x29c0);
        if (slot < 2)
        {
            auto* other = InSlot(owner->Field<Get*>(0)[0x848 / 8](owner), slot);
            if (other && unsigned(other->Field<int>(0x27e0)) - 1 <= 4 &&
                Slot_1407CFAB0(owner, self->Field<int>(0x29c0)) == self)
            {
                byte* data = other->Field<byte*>(0x16b8);
                return data[0x689] || data[0x68a];
            }
        }
    }
    if ((!owner || owner->Field<int>(0x1724) == 1) && (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->Field<unsigned>(0x3ec) >> 5)) & 1))
        return false;
    if (!owner)
        return true;
    if (owner->Field<byte>(0x198) || (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owner->Field<unsigned>(0x3ec) >> 2)) & 1))
        return false;
    if (Visible_140A3ACA0(self))
        return true;
    Weapon* player = owner->Field<Get*>(0)[0x550 / 8](owner);
    if (player && player->Field<byte>(0x3a92) && !g_View_1422D0710[0x110 / 8](&g_View_1422D0710, 0))
    {
        if (self->Field<int>(0x1330) == 2)
            return true;
    }
    else if (self->Field<unsigned>(0x29c0) < 2)
    {
        auto* inventory = owner->Field<Get*>(0)[0x848 / 8](owner);
        unsigned slot = self->Field<unsigned>(0x29c0);
        auto* selected = InSlot(owner, slot, 0xc8);
        if (selected)
            return selected == self;
        if (InSlot(inventory, slot) == self)
            return (&owner->Field<bool>(0xd0))[slot];
    }
    return *reinterpret_cast<bool*>(self->Field<byte*>(0x16b8) + 0x26c);
}
}
} // namespace src_m3

// --- Merged from zqwc_client_weapon_pair.cpp ---
namespace src_m4 {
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
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


using Check = bool(*)(byte*);
using Get = byte*(*)(byte*);
extern "C" byte* Active_140867C00(byte*, int);

static FORCEINLINE bool IsPlayer(byte* entity)
{
    return Field<Check*>(entity, 0)[0x4b8/8](entity);
}

static FORCEINLINE bool Special(byte* weapon)
{
    int mode = Field<int>(weapon, 0x27e0);
    return mode >= 1 && mode <= 5;
}

static FORCEINLINE bool Equipped(byte* player, byte** item)
{
    signed char index = Field<signed char>(player, 0x1700);
    if (index != -3 && index != -1)
    {
        byte* slots = Field<Get*>(player, 0)[0x850/8](player);
        if ((byte)index < 9)
        {
            byte* weapon = Resolve(reinterpret_cast<unsigned*>(slots + 8)[index]);
            _ReadWriteBarrier();
            if (weapon && !Special(weapon))
                { *item = weapon; return true; }
        }
    }
    byte* weapon = Resolve(Field<unsigned>(player, 0x16f4));
    if (weapon)
    {
        bool standard = !Special(weapon) && Field<int>(Field<byte*>(weapon, 0x16b8), 0x264) == 2;
        int mode = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<int>(weapon, 0x27e0)));
        bool alternate = mode >= 1 && mode <= 5 && weapon[0x1b0e];
        if (standard || alternate)
            { *item = weapon; return true; }
    }
    return false;
}

// @decomp va=0x140a61020 symbol=WeaponPair_140A61020 status=cleaned name=WeaponPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponPair_140A61020(byte* self, byte* volatile* weapon, byte* volatile* owner)
{
    if (Field<Check*>(self, 0)[0x5f0/8](self))
    {
        byte* entity = Resolve(Field<unsigned>(self, 0x1300));
        *weapon = self;
        *owner = entity;
        return;
    }
    if (IsPlayer(self))
    {
        byte* player = IsPlayer(self) ? self : nullptr;
        byte* item;
        if (Equipped(player, &item))
        {
            *weapon = item;
            *owner = player;
            return;
        }
        item = Active_140867C00(player, 0);
        if (item)
        {
            *weapon = item;
            *owner = player;
            return;
        }
    }
    if (IsPlayer(self) || Field<Check*>(self, 0)[0x598/8](self))
    {
        byte* data = Field<Get*>(self, 0)[0x848/8](self);
        byte* item = Resolve(Field<unsigned>(data, 0x44));
        if (item)
        {
            *weapon = item;
            *owner = self;
            return;
        }
    }
    *weapon = nullptr;
    *owner = nullptr;
}
} // namespace src_m4

// --- Merged from zqwc_client_weapon_update.cpp ---
namespace src_m5 {
namespace ClientWeaponUpdate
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


extern "C" void Base_1407C8F70(Weapon*);
extern "C" bool Update_140A41450(Weapon*, Weapon*);
extern "C" void Finalize_14085AA60(Weapon*, Weapon*);
extern "C" bool Active_140A50FE0(Weapon*);
extern "C" void SetActive_140A50ED0(Weapon*, bool);
extern "C" bool Advance_140A3DEB0(Weapon*, Weapon*);
extern "C" bool Adjust_140A3E410(Weapon*, Weapon*);
extern "C" bool Complete_140A3DA70(Weapon*, Weapon*);
extern "C" bool CanPlay_140A393D0(Weapon*);
extern "C" int Lookup_140A582A0(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);

static FORCEINLINE float EffectiveTime(Weapon* self)
{
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    return time;
}

static FORCEINLINE void Decay(Weapon* self, int offset)
{
    float& value = self->Field<float>(offset);
    if (value > 0.f)
    {
        float amount = self->Field<float>(0x2028) * *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x30);
        value = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value - amount), _mm_set_ss(0.f)));
    }
}

// @decomp va=0x140a3dfb0 symbol=WeaponUpdate_140A3DFB0 status=cleaned name=WeaponUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponUpdate_140A3DFB0(Weapon* self)
{
    using Get = Weapon* (*)(Weapon*);
    Weapon* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    Weapon* player = owner ? owner->Field<Get*>(0)[0x550 / 8](owner) : nullptr;
    if (EffectiveTime(self) >= self->Field<float>(0x202c) + self->Field<float>(0x1388))
    {
        Decay(self, 0x1380);
        Decay(self, 0x1384);
    }
    Base_1407C8F70(self);
    if (Update_140A41450(self, player))
        return;
    if (self->Field<byte>(0x1349))
        goto finalize;
    if (self->Field<int>(0x1344) == 11)
    {
        if (Time() >= self->Field<float>(0x1308))
        {
finalize:
            self->Field<byte>(0x1349) = 1;
            Finalize_14085AA60(player, self);
        }
        return;
    }
    unsigned slot = self->Field<unsigned>(0x29c0);
    bool busy = (player->Field<byte>(0x1751) & byte(1 << byte(slot))) || player->Field<int>(0x1724);
    if (!busy)
    {
        Weapon* inventory = player->Field<Get*>(0)[0x850 / 8](player);
        auto* other = reinterpret_cast<Weapon*>(Resolve((&inventory->Field<unsigned>(0x44))[slot]));
        busy = other && other->Field<int>(0x1354) != -1 && (other->Field<byte>(0x1364) & 4);
    }
    if (busy && !self->Field<byte>(0x1349))
    {
        int state = self->Field<int>(0x1344);
        if ((state == 2 || state == 4 || state == 11) && player->Field<int>(0x2c90) != 4 && self->Field<float>(0x1340) > Time())
            return;
        if (self->Field<int>(0x1328) != 541 && Active_140A50FE0(self))
            SetActive_140A50ED0(self, false);
        return;
    }
    if (Advance_140A3DEB0(player, self) || Adjust_140A3E410(self, player))
        return;
    if (self->Field<int>(0x1344) == 21 && !(Time() >= self->Field<float>(0x1308)))
        return;
    if (Complete_140A3DA70(player, self))
        return;
    if (self->Field<int>(0x132c) == 6 &&
        (self->Field<int>(0x1328) != 6 || self->Field<int>(0xf2c) != self->Field<int>(0x1324)) && CanPlay_140A393D0(self))
    {
        int activity = self->Field<int>(0x1328);
        int selected = Lookup_140A582A0(self, activity);
        if (selected == activity || !Play_140A35C70(self, selected))
            Play_140A35C70(self, activity);
    }
}
}
} // namespace src_m5

// --- Merged from zqwc_end_action.cpp ---
namespace src_m6 {
// Finishes the current weapon action, invoking completion callbacks and updating animation state.

extern "C" byte* g_WeaponGlobals_14D4EC368;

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
} // namespace src_m6

// --- Merged from zqwc_end_activity.cpp ---
namespace src_m7 {
// Ends an active weapon activity or grace window and refreshes weapon model visibility and slots.

extern "C" byte* g_WeaponGlobals_14D4EC368;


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
extern "C" void EndAction_14100F060(byte*, bool, bool);
extern "C" void FinishActivity_14100B7C0(byte*);
extern "C" void Update_141004970(byte*);
extern "C" void Prepare_14101C2A0(byte*);
extern "C" void Disable_140FB8610(byte*);
extern "C" bool CanHide_140FFD790(byte*);
extern "C" byte* g_Hide_1427D1958;
extern "C" void Clear_14101C950(byte*);
extern "C" void PrepareFlags_140B75090(byte*);
extern "C" void SetFlags_140B72A90(byte*, unsigned);
extern "C" void UpdateModel_140FFCC80(byte*);
extern "C" byte* g_Check_1427D40A8;
extern "C" bool HasSlot_140BFA270(byte*, int);
extern "C" void SetSlot_140BFBF50(byte*, int);
extern "C" void Notify_141001750(byte*);
extern "C" void Finish_140B4D550(byte*);

// @decomp va=0x141001550 symbol=EndActivity_141001550 status=cleaned name=EndActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EndActivity_141001550(byte* self)
{
    int state = Field<int>(self, 0x1234);
    if (unsigned(state) - 5 <= 1 || GraceWindow_140FEAB90(self) || self[0x1551])
    {
        EndAction_14100F060(self, false, false);
        state = Field<int>(self, 0x1234);
    }
    if (state == 7 && Field<float>(self, 0x1568) > Field<float>(g_WeaponGlobals_14D4EC368, 0x28))
        FinishActivity_14100B7C0(self);
    if (Field<int>(self, 0x155c) > 0 && Field<int>(self, 0x1560) >= 1)
        Update_141004970(self);
    Prepare_14101C2A0(self);
    if (self[0x1338])
        Disable_140FB8610(self);
    bool hide = CanHide_140FFD790(self) && Field<int>(g_Hide_1427D1958, 0x6c);
    if (self[0xda0] != hide)
    {
        Changed(self);
        self[0xda0] = hide;
    }
    self[0xda1] = hide;
    SetState_141007750(self, 0);
    if (Field<int>(self, 0x1244) != -1)
        Clear_14101C950(self);
    if (!Field<byte*>(self, 0x15a8)[0x26c])
    {
        if (!(_mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<unsigned>(self, 0x350) >> 14)) & 1))
        {
            PrepareFlags_140B75090(self + 0x328);
            SetFlags_140B72A90(self + 0x328, Field<unsigned>(self, 0x350) | 0x4000);
        }
        self[0x31c] = 0;
    }
    UpdateModel_140FFCC80(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using CanAct = bool (*)(byte*);
    if (!owner || !Field<CanAct*>(owner, 0)[0x2e8 / 8](owner))
        owner = nullptr;
    owner = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)owner));
    if (owner && unsigned(Field<int>(self, 0x2750)) - 1 > 4 &&
        (!Field<int>(g_Check_1427D40A8, 0x6c) || !HasSlot_140BFA270(owner, Field<int>(self, 0x2930))))
        SetSlot_140BFBF50(owner, Field<int>(self, 0x2930) + 1);
    Notify_141001750(self);
    Finish_140B4D550(self);
}
} // namespace src_m7
