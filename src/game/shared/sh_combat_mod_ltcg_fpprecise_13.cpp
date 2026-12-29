// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_server_projectile_visibility.cpp ---
namespace src_m0 {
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

extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" byte* g_Visibility_1423A81A8;
extern "C" byte* g_Radius_14241D4D8;
struct Vec3 { float x, y, z; };
extern "C" void Spawn_140CFA810(byte*);
extern "C" void SetSource_140B62290(byte*, void*);
extern "C" void EyePosition_140BE1970(byte*, Vec3*, bool);
extern "C" void Transform_140D00790(byte*);
extern "C" void Update_140D649B0(byte*);

static FORCEINLINE Vec3& Origin(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
    return Field<Vec3>(self, 0x450);
}

// @decomp va=0x140faa330 symbol=ProjectileVisibility_140FAA330 status=cleaned name=ProjectileVisibility subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileVisibility_140FAA330(byte* self)
{
    Spawn_140CFA810(self);
    byte* owner = Resolve(Field<unsigned>(self, 0x3a0));
    if (owner)
        SetSource_140B62290(self, Field<void*>(owner, 0xae8));
    if (Field<unsigned>(g_WeaponGlobals_14D4EC368, 0x3c) - 1 > 1 &&
        Field<int>(g_Visibility_1423A81A8, 0x6c) &&
        !Field<bool(**)(byte*)>(self, 0)[0x378 / 8](self))
    {
        bool visible = false;
        for (int i = 1; i <= Field<int>(g_WeaponGlobals_14D4EC368, 0x34); ++i)
        {
            if (i <= 0 || i > Field<int>(g_WeaponGlobals_14D4EC368, 0x34) || short(i) == -1)
                continue;
            byte* player = Field<byte*>(Field<byte*>(g_WeaponGlobals_14D4EC368, 0x78), 0x3c040 + 8 * size_t(short(i)));
            if (!player || Field<int>(player, 0x6300) == 2)
                continue;

            Vec3 eye;
            EyePosition_140BE1970(player, &eye, true);
            Vec3& pos = Origin(self);
            float x = pos.x - eye.x;
            float y = pos.y - eye.y;
            float z = pos.z - eye.z;
            float radius = Field<volatile float>(g_Radius_14241D4D8, 0x68);
            if (x*x + y*y < radius*radius)
            {
                visible = true;
                break;
            }
            Vec3& velocity = Field<Vec3>(self, 0x468);
            if (x * velocity.x + y * velocity.y + z * velocity.z < 0.f)
            {
                visible = true;
                break;
            }
        }
        if (visible)
        {
            if (Field<int>(self, 0xe8) != 4)
            {
                Field<int>(self, 0xe8) = 4;
                Update_140D649B0(self);
            }
        }
        else if (Field<int>(self, 0xe8) != 0)
        {
            Field<int>(self, 0xe8) = 0;
            Update_140D649B0(self);
        }
    }
    Vec3& pos = Origin(self);
    Vec3& previous = Field<Vec3>(self, 0x11f0);
    previous.x = pos.x;
    previous.y = pos.y;
    previous.z = pos.z;
}
} // namespace src_m0

// --- Merged from zqwc_server_trigger.cpp ---
namespace src_m1 {
namespace ServerWeaponTrigger
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


extern "C" Weapon* g_WeaponGlobals_14D4EC368;
extern "C" Weapon* GetSlot_140B53440(Weapon*, unsigned);

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(Weapon* self)
{
    float start = self->Field<float>(0x153c);
    bool active = start > self->Field<float>(0x1540) && start != 0.f;
    if (self->Field<byte>(0x1ccc))
    {
        float duration = self->Field<float>(0x1ca4);
        if ((g_WeaponGlobals_14D4EC368->Field<float>(0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
static DECOMP_NOINLINE bool CanSwitch_141002FD0(Weapon* self, Weapon* other)
{
    if (!other)
        return false;
    unsigned state = self->Field<unsigned>(0x2750);
    if (state-1 > 4 || state == 3 || state-4 <= 1)
        return true;
    if (self->Field<byte>(0x1a78) && self->Field<unsigned>(0x1234) == 17)
        return true;
    if (self->Field<unsigned>(0x1234)-5 > 1 && !GraceWindow_140FEAB90(self) && !self->Field<byte>(0x1551))
        return false;
    return self->Field<byte>(0x1cca) && other->Field<unsigned>(0x2750)-4 <= 1;
}
extern "C" void SwitchSlot_140B53AF0(Weapon*, unsigned);
extern "C" void Select_140B53D70(Weapon*, Weapon*);
extern "C" bool Ready_14101E070(Weapon*);
extern "C" bool ChargeInput_141008E50(Weapon*, bool, bool);
extern "C" bool Alternate_1410095E0(Weapon*);
extern "C" bool Fire_141009AB0(Weapon*);
extern "C" void Release_141009460(Weapon*);
extern "C" void Idle_1410078B0(Weapon*);
extern "C" void ServerSelect_141008170(Weapon*, bool);

static FORCEINLINE bool TryFire(Weapon* self, bool forced)
{
    if (self->Field<float>(0x1ca4) != 0.f && !self->Field<byte>(0x1cbc))
        return ChargeInput_141008E50(self, forced, true);
    if (self->Field<byte*>(0x15a8)[0x277] &&
        (self->Field<int>(0x2750) != 3 || !self->Field<byte>(0x1298)))
        return Alternate_1410095E0(self);
    return Fire_141009AB0(self);
}

// @decomp va=0x1410065b0 symbol=ServerTrigger_1410065B0 status=cleaned name=ServerTrigger subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerTrigger_1410065B0(Weapon* self, bool forced)
{
    using IsPlayer = bool (*)(Weapon*);
    Weapon* player = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x11f0)));
    if (!player || !player->Field<IsPlayer*>(0)[0x2e8 / 8](player))
        player = nullptr;
    Weapon* other = GetSlot_140B53440(player, self->Field<unsigned>(0x2930));
    if (other != self && CanSwitch_141002FD0(self, other))
    {
        if (other)
            SwitchSlot_140B53AF0(player, self->Field<unsigned>(0x2930));
        else
            Select_140B53D70(player, self);
        return;
    }
    bool held = !forced && (!self->Field<byte>(0x1a78) || (player->Field<byte>(0x60e0) & 1));
    if (self->Field<float>(0x1ca4) != 0.f || held || self->Field<byte>(0x1240) == 1)
    {
        if (self->Field<byte>(0x1240) == 1)
        {
            short slot = self->Field<short>(0x58);
            if (slot != -1)
                _InterlockedOr16(g_WeaponGlobals_14D4EC368->Field<short*>(0x78) + 32 + slot, 512);
            self->Field<byte>(0x1240) = 2;
        }
        if ((self->Field<byte>(0x197d) || Ready_14101E070(self)) && TryFire(self, forced))
            return;
    }
    if (!held && self->Field<float>(0x1ca4) == 0.f && self->Field<byte>(0x1240) != 2)
    {
        if (self->Field<byte*>(0x15a8)[0x277])
            Release_141009460(self);
        else if (self->Field<byte>(0x1a70) && (self->Field<byte>(0x197d) || Ready_14101E070(self)))
            TryFire(self, forced);
        else
            Idle_1410078B0(self);
        return;
    }
    if (self->Field<int>(0x1244) == -1 && (self->Field<byte>(0x1a79) || !Ready_14101E070(self)))
        ServerSelect_141008170(self, false);
}
}
} // namespace src_m1

// --- Merged from zqwc_server_zipline_children.cpp ---
namespace src_m2 {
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
    byte* obj = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry.serial)) == (handle >> 16) ? entry.entity : nullptr;
    return obj ? obj : nullptr;
}



namespace ServerZipline
{
extern "C" byte* GetOtherEnd_140FD89F0(byte*);
extern "C" byte* GetStart_140FD8910(byte*);
extern "C" void UpdateLine_140FD3700(byte*);
extern "C" void UpdateEntity_140C14A00(byte*);

static FORCEINLINE byte* GetEntity(byte* object)
{
    using Get = byte* (*)(byte*);
    return Field<Get*>(object, 0)[0x1a0/8](object);
}

static FORCEINLINE bool IsLine(byte* object)
{
    using Check = bool (*)(byte*);
    return Field<Check*>(object, 0)[0x310/8](object);
}

static FORCEINLINE bool IsEnd(byte* object)
{
    using Check = bool (*)(byte*);
    return Field<Check*>(object, 0)[0x318/8](object);
}

// @decomp va=0x140fdb740 symbol=ZiplineChildren_140FDB740 status=cleaned name=ZiplineChildren subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ZiplineChildren_140FDB740(byte* self)
{
    if (!Field<int>(self, 0x320))
        return;
    for (byte* child = Resolve(Field<unsigned>(self, 0x314)); child; child = Resolve(Field<unsigned>(child, 0x318)))
    {
        if (byte* entity = GetEntity(child))
        {
            UpdateEntity_140C14A00(entity);
            if (byte* other = Resolve(Field<unsigned>(entity, 0xc98)))
                if (byte* linked = GetEntity(other))
                    UpdateEntity_140C14A00(linked);
        }
        else if (IsLine(child))
        {
            byte* end = GetOtherEnd_140FD89F0(child);
            if (end && (IsLine(end) || IsEnd(end)))
                UpdateLine_140FD3700(child);
            byte* start = GetStart_140FD8910(child);
            if (start && (IsLine(start) || IsEnd(start)))
                UpdateLine_140FD3700(start);
        }
        else if (IsEnd(child))
        {
            byte* start = GetStart_140FD8910(child);
            if (start && IsLine(start))
                UpdateLine_140FD3700(start);
        }
        ZiplineChildren_140FDB740(child);
    }
}
}
} // namespace src_m2

// --- Merged from zqwc_start_action.cpp ---
namespace src_m3 {
// Invokes the start-action callback if present and starts timed weapon action playback.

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
} // namespace src_m3

// --- Merged from zqwc_switch_activity.cpp ---
namespace src_m4 {
// Switches a weapon between activity states while honoring grace windows and finish callbacks.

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
} // namespace src_m4

// --- Merged from zqwc_try_start.cpp ---
namespace src_m5 {
// Checks player eligibility and ammo stages before starting a weapon activity sequence.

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
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

using Change = void (*)(void*, byte*);
static FORCEINLINE void SetFlag(byte* self, int offset, byte value)
{
    if (self[offset] != value)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + offset);
        self[offset] = value;
    }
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

extern "C" bool CanStart_14100ABE0(byte*, int);
extern "C" void Stage_141010E30(byte*, int);
extern "C" void Angles_140BE0A20(byte*, float*);
extern "C" byte* g_Threshold_1427D4658;
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
extern "C" void Animate_140BFB820(byte*, byte*, int, float, float, bool);
extern "C" float Rate_14101BE50(byte*);

static FORCEINLINE bool Try(byte* self, int action)
{
    int sequence = SelectActivity_14101ABA0(self, action);
    if (sequence != action && TrySequence_140FF8F00(self, sequence))
        return true;
    return TrySequence_140FF8F00(self, action);
}

static FORCEINLINE float CurrentTime(byte* self)
{
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    return time;
}

// @decomp va=0x1410095e0 symbol=TryStart_1410095E0 status=cleaned name=TryStart subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryStart_1410095E0(byte* self)
{
    byte* player = Resolve(Field<unsigned>(self, 0x11f0));
    using IsPlayer = bool (*)(byte*);
    if (!player || !Field<IsPlayer*>(player, 0)[0x2e8 / 8](player))
        player = nullptr;
    if (!CanStart_14100ABE0(self, 23))
        return false;
    if (Field<byte*>(self, 0x15a8)[0x278])
    {
        int stage = 0;
        int count = Field<int>(self, 0x155c);
        if (count)
        {
            int index = Field<int>(self, 0x1560);
            if (!index)
                stage = 1;
            else
                stage = 2 + (index >= count - 1);
        }
        Stage_141010E30(self, stage);
    }
    if (self[0x1961])
        SetFlag(self, 0x1294, 1);
    SetValue<byte>(self, 0x1531, 1);
    SetValue<byte>(self, 0x1530, 1);
    SetState_141007750(self, 14);
    float angles[3];
    Angles_140BE0A20(player, angles);
    if (!(Field<float>(g_Threshold_1427D4658, 0x68) > angles[0]) || !Try(self, 0x21f))
        Try(self, 0x21e);
    Animate_140BFB820(player, self, 0x30d, 0.f, 0.2f, true);
    SetValue<byte>(self, 0x1240, 2);
    SetTime(self, 0x11f4, CurrentTime(self));
    float duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    float now = CurrentTime(self);
    float rate = Rate_14101BE50(self);
    float delay = rate != 0.f ? 1.f / rate : 0.f;
    SetTime(self, 0x11fc, delay + Field<float>(self, 0x180c) + now);
    SetTime(self, 0x11f8, duration + Field<float>(self, 0x11f4));
    SetTime(self, 0x1230, Field<float>(self, 0x11f8));
    return true;
}
} // namespace src_m5

// --- Merged from zqwc_update_discharge.cpp ---
namespace src_m6 {
// Steps a sustained weapon discharge interval, updating aim vectors and ending when inactive.

extern "C" byte* g_WeaponGlobals_14D4EC368;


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

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

namespace
{
struct ScriptArg
{
    union { void* object; bool value; int number; float real; };
    int pad;
    union { int type; struct { short flags; short kind; }; };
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


extern "C" int g_CallbackSeeds_14172C944[][6];

static DECOMP_NOINLINE bool CallWeaponMethod_140FFFD20(byte* self, int method, int, ScriptArg* result, ScriptArg* input, bool top)
{
    void** callbacks = reinterpret_cast<void**>(self + 0x1678);
    if (!callbacks[method])
        return false;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    void* context = nullptr;
    if (top)
    {
        byte* vm = Field<byte*>(static_cast<byte*>(g_ScriptVM_14D4EA680), 8);
        ScriptArg object = Field<ScriptArg*>(vm, 0x88)[Field<unsigned>(vm, 0x78) - 1];
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].object = handle;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else if (input)
    {
        alignas(16) ScriptArg arg = *input;
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].type = 0x230000;
        args[0].object = handle;
        args[1] = arg;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else
    {
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg arg;
        arg.type = 0x230000;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], &arg, 1, result, context);
    }
    return true;
}


struct Vector { float x, y, z; };
extern "C" bool Process_14100BD50(byte*);
extern "C" void Advance_14100D650(byte*);
extern "C" void Begin_140DD6E00(byte*);
extern "C" void End_140DD7210(byte*);
extern "C" void Eye_140FEAAA0(Vector*, byte*, byte*);
extern "C" void Angles_140BF4FC0(byte*, Vector*);
extern "C" void Forward_14042C150(Vector*, Vector*);
extern "C" void GetPosition_140E9B940(byte*, Vector*);
extern "C" void Aim_140EA36B0(byte*, void*, Vector*, byte*, Vector*);
extern "C" void Prepare_14100B0C0(Vector*, Vector*, bool, int, int);
extern "C" void FinishActivity_14100B7C0(byte*);
extern "C" void Release_141057590(void*, ScriptArg*);

// @decomp va=0x14100bb00 symbol=UpdateDischarge_14100BB00 status=cleaned name=UpdateDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateDischarge_14100BB00(byte* self)
{
    if (!(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x29c8)))
        return;
    byte enabled = self[0x1d67];
    bool active = true;
    if (enabled)
    {
        active = Process_14100BD50(self);
        enabled = self[0x1d67];
    }
    Field<float>(self, 0x29c8) += Field<float>(self, 0x1d60);
    if (enabled)
        Advance_14100D650(self);
    if (!active || !self[0x1d64])
        return;
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using Check = bool (*)(byte*);
    union Work
    {
        Vector vec;
        ScriptArg result;
    } work;
    byte* player;
    if (owner && Field<Check*>(owner, 0)[0x2e8 / 8](owner))
    {
        player = owner;
        Begin_140DD6E00(owner);
        Vector angles, forward;
        Vector& eye = work.vec;
        Eye_140FEAAA0(&eye, owner, self);
        Angles_140BF4FC0(owner, &angles);
        Forward_14042C150(&angles, &forward);
        Prepare_14100B0C0(&eye, &forward, true, 0, 0);
    }
    else
    {
        player = nullptr;
        if (Field<Check*>(owner, 0)[0x230 / 8](owner))
        {
            byte* entity = Field<Check*>(owner, 0)[0x230 / 8](owner) ? owner : nullptr;
            Vector origin;
            Vector& direction = work.vec;
            GetPosition_140E9B940(entity, &origin);
            using Target = void* (*)(byte*);
            Aim_140EA36B0(entity, Field<Target*>(entity, 0)[0x3f8 / 8](entity), &origin, self, &direction);
            Prepare_14100B0C0(&origin, &direction, true, 0, 0);
        }
    }
    work.result.flags = 0;
    ScriptArg& result = work.result;
    result.kind = 0;
    result.object = nullptr;
    if (CallWeaponMethod_140FFFD20(self, 15, 0, &result, nullptr, true))
    {
        bool keep = true;
        switch (result.kind)
        {
        case 0: keep = false; break;
        case 1: keep = result.real != 0.f; break;
        case 5: keep = result.number != 0; break;
        case 6: keep = result.value; break;
        }
        if (!keep)
            FinishActivity_14100B7C0(self);
    }
    Release_141057590(g_ScriptVM_14D4EA680, &result);
    if (player)
        End_140DD7210(player);
}

namespace Discharge
{
__declspec(dllexport) bool Dispatch(byte* self, int method, ScriptArg* result, ScriptArg* input, bool top)
{
    return CallWeaponMethod_140FFFD20(self, method, 0, result, input, top);
}
}
} // namespace src_m6
