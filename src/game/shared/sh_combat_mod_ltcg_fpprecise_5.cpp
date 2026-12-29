// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include <immintrin.h>

// --- Merged from zqwc_client_glove_sequence.cpp ---
namespace src_m0 {
namespace ClientGloveSequence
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

extern "C" void Prepare_140866E00(Weapon*);
extern "C" void Reset_14061AE90(Weapon*, int, int, int);
extern "C" int Transition_1405F9D40(Weapon*, int, int);
// NotifyFlag ignores its first argument. Forward the XMM0 register in that unused ABI slot.
extern "C" float Play_1407C3650(Weapon*, int, float, bool);
extern "C" void NotifyFlag_1405C8440(float, u16, bool);
extern "C" void Refresh_1409CAA00(Weapon*);
extern "C" void LoadModel_1407CA870(Weapon*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" int FindBodygroup_140B41B10(void*, const char*);
extern "C" void SetBodygroup_1407CAC60(Weapon*, int, int);

// @decomp va=0x1409d5290 symbol=GloveSequence_1409D5290 status=cleaned name=GloveSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GloveSequence_1409D5290(Weapon* self, int sequence, int next)
{
    Prepare_140866E00(self);
    Weapon* model = Resolve(self->Field<unsigned>(0x313c));
    Reset_14061AE90(model, 0, 0, 0);
    int play = Transition_1405F9D40(model, model->Field<int>(0xf2c), sequence);
    int pending;
    if (play == sequence || play == -1)
    {
        pending = -1;
        play = sequence;
    }
    else
        pending = sequence;
    float unused = Play_1407C3650(model, play, 0.f, true);
    self->Field<int>(0x2a54) = pending;
    model->Field<int>(0xf30) = (model->Field<int>(0xf30) + 1) & 15;
    model->Field<bool>(0x440) = true;
    if (model->Field<bool>(0x741))
        NotifyFlag_1405C8440(unused, model->Field<u16>(0x742), true);
    Refresh_1409CAA00(model);
    using GetModel = void* (*)(byte*);
    if (!model->Field<void*>(0x10e0) && model->Field<GetModel*>(0x10)[11](&model->Field<byte>(0x10)))
        LoadModel_1407CA870(model);
    void* header = model->Field<void*>(0x10e0);
    if (!header)
        Warn_1408DDB70("FindBodygroupByName %s on entity with no model\n", "glove_default");
    else
    {
        int standard = FindBodygroup_140B41B10(header, "glove_default");
        if (standard >= 0)
        {
            int animated = FindBodygroup_140B41B10(header, "glove_animated");
            if (animated >= 0)
            {
                SetBodygroup_1407CAC60(model, standard, 0);
                SetBodygroup_1407CAC60(model, animated, 1);
            }
        }
    }
    self->Field<unsigned>(0x2860) = model->Field<unsigned>(8);
    _ReadWriteBarrier();
    self->Field<float>(0x2868) = 0.3f;
    self->Field<bool>(0x286c) = false;
    self->Field<float>(0x2864) = 0.f;
    self->Field<int>(0x2a4c) = 5;
    self->Field<bool>(0x2a50) = false;
    if (self->Field<int>(0x2a54) == -1)
    {
        self->Field<int>(0x2a54) = next;
        self->Field<int>(0x2a58) = -1;
    }
    else
        self->Field<int>(0x2a58) = next;
}
}
} // namespace src_m0

// --- Merged from zqwc_client_idle.cpp ---
namespace src_m1 {
// Selects and plays the idle or alternate idle sequence for a client weapon.

namespace ClientWeaponIdle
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

extern "C" int Sequence_1405FA240(Weapon*, int);
extern "C" bool Alternate_14086B040(byte*);
extern "C" bool TryPlay_140A58440(Weapon*, int);

// @decomp va=0x140a439b0 symbol=ClientIdle_140A439B0 status=cleaned name=ClientIdle subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientIdle_140A439B0(Weapon* self)
{
    if (!self->Field<byte>(0x1e4c))
    {
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if (player && player[0x2604] && (!self->Field<byte>(0x19f7) || self->Field<int>(0x1344) != 9) && Sequence_1405FA240(self, 478) != -1)
        {
            SetState_140A43910(self, 8);
            bool change = Alternate_14086B040(player) ? self->Field<int>(0x132c) != 592 : self->Field<int>(0x132c) != 478;
            if (change)
            {
                TryPlay_140A58440(self, 478);
                self->Field<float>(0x1340) = Time();
            }
            return;
        }
    }
    if (Time() >= self->Field<float>(0x1340))
    {
        int state = self->Field<int>(0x1344);
        if (state)
        {
            if (state == 13)
            {
                self->Field<byte>(0x13a6) = 0;
                self->Field<int>(0x1400) = 0;
            }
            SetState_140A43910(self, 0);
        }
        if (self->Field<byte>(0x16ac) || self->Field<int>(0x132c) == 557)
        {
            int index = self->Field<int>(0x24e4);
            int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
            int selected = Activity_140A57DC0(self, activity);
            if (selected == 468 || !Play_140A35C70(self, selected))
                Play_140A35C70(self, 468);
        }
    }
}
}
} // namespace src_m1

// --- Merged from zqwc_client_ignite.cpp ---
namespace src_m2 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
struct Collision { byte pad[0x28]; int flags; };
struct Parameters { void (*callback)(byte*); void* target; int index; };
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void NotifyFlags_1407F12F0(Collision*);
extern "C" void Forward_14042C150(Vec3*, Vec3*);
extern "C" void Velocity_14061EF30(byte*, Vec3*);
extern "C" void Apply_1407D7180(Parameters*, byte*, Parameters, float, void*);
extern "C" void Schedule_1407D7290(byte*, float, void*);
extern "C" void ProjectileEffect_140A050C0(byte*);
extern "C" int Find_140A58480(const char*, const char*);
extern "C" void Fly_140A05F10(byte*);

static FORCEINLINE void SetSpeed(byte* self, float speed)
{
    Field<float>(self, 0x2570) = speed;
    Vec3 forward, velocity;
    Forward_14042C150(&Field<Vec3>(self, 0x164), &forward);
    velocity.x = forward.x * speed;
    velocity.y = forward.y * speed;
    velocity.z = forward.z * speed;
    Velocity_14061EF30(self, &velocity);
}

static FORCEINLINE void Install(byte* self, void (*callback)(byte*))
{
    Parameters params;
    params.callback = callback;
    params.target = nullptr;
    params.index = 0;
    Apply_1407D7180(&params, self, params, 0.f, nullptr);
}

// @decomp va=0x140a05310 symbol=MissileIgnite_140A05310 status=cleaned name=MissileIgnite subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileIgnite_140A05310(byte* self)
{
    self[0x452] = 4;
    self[0x453] = Field<int>(self, 0x200c) ? 3 : 0;
    Collision& collision = Field<Collision>(self, 0x458);
    int after = collision.flags & ~4;
    if (after != collision.flags)
    {
        int changed = collision.flags ^ after;
        collision.flags = after;
        if (changed & 0x80)
            NotifyFlags_1407F12F0(&collision);
    }
    float speed = Field<float>(self, 0x2258);
    speed = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(speed), _mm_set_ss(FLT_MIN)));
    Field<float>(self, 0x28ec) = Field<float>(g_ClientGlobals_14171F448, 0x10);
    float ignite;
    if (self[0x2490] && (ignite = Field<float>(self, 0x2254) / speed + Field<float>(self, 0x1324))
        > Field<float>(g_ClientGlobals_14171F448, 0x10))
    {
        SetSpeed(self, speed);
        float now = Field<float>(g_ClientGlobals_14171F448, 0x10);
        Install(self, MissileIgnite_140A05310);
        Schedule_1407D7290(self, ignite - now + Field<float>(g_ClientGlobals_14171F448, 0x10), nullptr);
        const char* name = Field<const char*>(self, 0x22f8);
        if (*name)
            Field<int>(self, 0x131c) = Find_140A58480("C_Missile::IgniteThink", name);
    }
    else
    {
        SetSpeed(self, Field<float>(self, 0x2884));
        Install(self, Fly_140A05F10);
        Schedule_1407D7290(self, Field<float>(g_ClientGlobals_14171F448, 0x10), nullptr);
        ProjectileEffect_140A050C0(self);
        if (self[0x2490] && *Field<const char*>(self, 0x22f8))
            Field<int>(self, 0x131c) = Find_140A58480("C_Missile::IgniteThink", Field<const char*>(self, 0x22e0));
    }
}
} // namespace src_m2

// --- Merged from zqwc_client_impact.cpp ---
namespace src_m3 {
namespace ClientWeaponImpact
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


struct Vector { float x, y, z; };
struct alignas(16) Effect
{
    Vector origin, start, normal;
    float padding[3];
    unsigned flags;
    int reserved;
    u64 secondary;
    int secondaryIndex;
    int spacer;
    u64 secondaryFlags;
    unsigned entity, source;
    float scale;
    int value[2];
    int color[2];
    byte attachment;
    int params[2];
    int count;
    int extra[2];
    int effect;
    byte enabled;
    int index;
    byte unused[12];
    byte custom;
    byte tail[12];
};
struct Trace
{
    Vector start;
    float pad;
    Vector end;
    float pad2;
    Vector normal;
    byte reserved[28];
    byte surface;
    byte spare[11];
    int kind;
    byte extra[8];
    Weapon* target;
    int part;
};
extern "C" void DispatchTempEffect_1406D1C20(const char*, const Effect*);
extern "C" bool IsSpecial_1409C8040(Weapon*, Weapon*, int, int, int);

// @decomp va=0x140a54400 symbol=MissileImpact_140A54400 status=cleaned name=MissileImpact subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileImpact_140A54400(const Trace& trace, const Vector& offset, int effect, Weapon* source, unsigned flags)
{
    Effect data;
    data.scale = 1.f;
    data.padding[0] = 0;
    data.padding[1] = 0;
    data.padding[2] = 0;
    data.flags = 0;
    data.secondary = 0;
    data.secondaryIndex = 0;
    data.secondaryFlags = 0;
    data.entity = data.source = ~0u;
    data.color[0] = data.color[1] = 0;
    data.attachment = 0;
    data.value[0] = data.value[1] = 0;
    data.params[0] = data.params[1] = 0;
    data.extra[0] = data.extra[1] = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.index = -1;
    data.origin.x = trace.end.x;
    data.origin.y = trace.end.y;
    data.origin.z = trace.end.z;
    if (trace.end.x == trace.start.x && trace.end.y == trace.start.y && trace.end.z == trace.start.z)
    {
        data.start.x = trace.end.x - offset.x;
        data.start.y = trace.end.y - offset.y;
        data.start.z = trace.end.z - offset.z;
    }
    else
    {
        data.start.x = trace.start.x;
        data.start.y = trace.start.y;
        data.start.z = trace.start.z;
    }
    data.normal.x = trace.normal.x;
    data.normal.y = trace.normal.y;
    data.normal.z = trace.normal.z;
    data.effect = effect;
    data.attachment = trace.surface;
    Weapon* hit = trace.target;
    data.entity = hit ? hit->Field<unsigned>(8) : ~0u;
    data.source = source ? source->Field<unsigned>(8) : ~0u;
    using Check = bool (*)(Weapon*);
    using Get = Weapon* (*)(Weapon*);
    u64 bits = 0;
    if (hit)
    {
        Weapon* target = hit;
        if (hit->Field<byte>(0x75c))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x118)));
            target = !other ? hit : other;
        }
        else if (!hit->Field<Check*>(0)[0x4b8 / 8](hit))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x118)));
            if (other && other->Field<Check*>(0)[0x4b8 / 8](other))
                target = other;
        }
        Weapon* parent = target->Field<Get*>(0)[0x3b0 / 8](target);
        bits = (!parent ? target->Field<int>(0x170) : parent->Field<int>(0x170)) > 0;
        if (target->Field<Check*>(0)[0x500 / 8](target))
            bits |= 2;
        if (target->Field<Check*>(0)[0x4b8 / 8](target))
        {
            Weapon* player = target->Field<Get*>(0)[0x550 / 8](target);
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->Field<unsigned>(0x2cac) >> 15)) & 1)
                bits |= 4;
        }
        if (IsSpecial_1409C8040(source, hit, trace.part, 10, 32))
            bits |= 8;
        if (trace.kind == 1)
            bits |= hit->Field<Check*>(0)[0x420 / 8](hit) ? 32 : 16;
    }
    data.flags = unsigned(bits) | flags;
    DispatchTempEffect_1406D1C20("MissileImpact", &data);
}
}
} // namespace src_m3

// --- Merged from zqwc_client_indexed.cpp ---
namespace src_m4 {
namespace ClientWeaponIndexed
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x78];
    unsigned top;
    byte space[12];
    ScriptArg* stack;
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
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_141723EA4[];

// @decomp va=0x140a3b9c0 symbol=ClientIndexed_140A3B9C0 status=cleaned name=ClientIndexed subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientIndexed_140A3B9C0(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723EA4[index].id, 0);
        table[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4D9700->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? ScriptHandle_1407D9330(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, args, 2, result, nullptr);
        return true;
    }
    else
    {
        union
        {
            ScriptArg arg;
            __declspec(align(16)) ScriptArg value;
        };
        if (extra)
        {
            value = *extra;

            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            args[0].type = 0x230000;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, arguments, count, result, nullptr);
        return true;
    }
}
}
} // namespace src_m4

// --- Merged from zqwc_client_kick.cpp ---
namespace src_m5 {
// Applies randomized pitch and yaw impulses to the client player.


namespace
{
struct Vector { float x, y, z; };
struct Random
{
    virtual void Seed(int);
    virtual void Reserved();
    virtual float Uniform(float, float);
    virtual int Integer(int, int);
};
struct Axis { float base, high, low; };
struct Settings { Axis pitch, yaw; float angleScale, velocityScale, zoomScale; };
}
extern "C" byte* GetPlayer_140A56400(byte*);
extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" float Zoom_140865D90(byte*);

static FORCEINLINE float Kick(const Axis& axis, int flipKey, int amountKey)
{
    Random* random = g_Random_14D415020;
    random->Seed(MakeSeed_140C40FC0(g_Seed_14171FB20, flipKey, 0));
    int flip = random->Integer(0, 1);
    random = g_Random_14D415020;
    random->Seed(MakeSeed_140C40FC0(g_Seed_14171FB20, amountKey, 0));
    float fraction = random->Uniform(0.f, 1.f);
    float min = axis.low * 0.5f;
    float max = axis.high * 0.5f;
    float offset = (max - min) * fraction + min;
    if (flip)
        offset *= -1.f;
    return offset + axis.base;
}

// @decomp va=0x140a56da0 symbol=ApplyWeaponKick_140A56DA0 status=cleaned name=ApplyWeaponKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ApplyWeaponKick_140A56DA0(byte* weapon, float amount)
{
    byte* player = GetPlayer_140A56400(weapon);
    if (player)
    {
        const Settings& data = *reinterpret_cast<Settings*>(weapon + 0x1f5c);
        float pitch = Kick(data.pitch, 0x434b5846, 0x77434b58);
        float yaw = Kick(data.yaw, 0x434b5946, 0x77434b59);
        float zoom = Zoom_140865D90(player);
        float strength = ((data.zoomScale - 1.f) * zoom + 1.f) * amount;
        float a = strength * data.angleScale;
        float v = strength * data.velocityScale;
        Vector angles = {a * pitch, a * yaw, 0.f};
        Vector velocity = {v * pitch, v * yaw, 0.f};
        auto& punch = *reinterpret_cast<Vector*>(player + 0x20bc);
        auto& rotation = *reinterpret_cast<Vector*>(player + 0x20c8);
        rotation.x += angles.x * 20.f;
        rotation.y += angles.y * 20.f;
        rotation.z += angles.z * 20.f;
        punch.x += velocity.x;
        punch.y += velocity.y;
        punch.z += velocity.z;
    }
}
} // namespace src_m5

// --- Merged from zqwc_client_launch.cpp ---
namespace src_m6 {
namespace ClientWeaponLaunch
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};


struct Vec { float x, y, z; };
struct Motion
{
    byte header[8];
    Vec point;
    byte pad[12];
    Vec velocity;
    byte other[52];
    float fraction[4];
    byte tail[16];
};
struct Details
{
    Vec origin;
    float pad;
    Vec direction;
    byte other[52];
};
extern "C" Weapon* GetOwner_1407DBCC0(Weapon*);
extern "C" bool Build_140A4F8C0(Weapon*, Motion*, Details*);
extern "C" void VectorAngles_14042C5D0(Vec*, Vec*);
extern "C" void Angles_14061ECA0(Weapon*, Vec*);
extern "C" void Launch_140A1A480(Weapon*, Weapon*);

extern "C" float g_MinLength_163FEA524;

static FORCEINLINE float Abs(float x)
{
    return float(fabs((double)x));
}

static FORCEINLINE float Max(float x, float y)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y)));
}

static FORCEINLINE void Copy(Vec& dest, const Vec& source)
{
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}

// @decomp va=0x140a52ed0 symbol=ClientLaunch_140A52ED0 status=cleaned name=ClientLaunch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientLaunch_140A52ED0(Weapon* self, Weapon* weapon)
{
    Weapon* owner = GetOwner_1407DBCC0(weapon);
    if (!owner)
        return;
    owner->Field<volatile unsigned>(0x2a38) = self ? self->Field<unsigned>(8) : ~0u;
    owner->Field<unsigned>(0x2a3c) = ~0u;
    owner->Field<volatile int>(0x2a40) = 0;
    Motion motion;
    Details details;
    if (Build_140A4F8C0(weapon, &motion, &details) && motion.fraction[0] >= 0.f)
    {
        self->Field<int>(0x285c) = weapon->Field<int>(0x2a18);
        self->Field<int>(0x2860) = weapon->Field<int>(0x2a1c);
        self->Field<int>(0x2864) = weapon->Field<int>(0x2a20);
        self->Field<int>(0x2868) = weapon->Field<int>(0x2a24);
        self->Field<int>(0x286c) = weapon->Field<int>(0x2a28);
        self->Field<volatile int>(0x2870) = weapon->Field<int>(0x2a2c);
        self->Field<volatile float>(0x2874) = motion.fraction[0];
        self->Field<float>(0x2878) = motion.fraction[1];
        self->Field<float>(0x287c) = motion.fraction[2];
        self->Field<float>(0x2880) = motion.fraction[3];
        self->Field<int>(0x2884) = weapon->Field<int>(0x2a40);
        self->Field<int>(0x2888) = weapon->Field<int>(0x2a44);
        self->Field<int>(0x288c) = weapon->Field<int>(0x2a48);
        self->Field<int>(0x2854) = 1;
    }
    self->Field<unsigned>(0x394) |= 0x40000;
    Copy(self->Field<Vec>(0x283c), motion.point);
    Copy(self->Field<Vec>(0x2848), details.origin);
    Copy(self->Field<Vec>(0x2890), details.direction);
    self->Field<byte>(0x452) = 11;
    self->Field<byte>(0x453) = 0;
    float y = motion.velocity.y;
    float x = motion.velocity.x;
    float xy = Max(Abs(x), Abs(y));
    if (!(Max(xy, Abs(motion.velocity.z)) <= .01f) &&
        !(Max(xy, Abs(0.f)) <= .01f))
    {
        __m128 length = _mm_sqrt_ss(_mm_set_ss(x*x + y*y + 0.f));
        float scale = _mm_cvtss_f32(_mm_set_ss(1.f)) / _mm_cvtss_f32(_mm_max_ss(_mm_move_ss(_mm_setzero_ps(), length), _mm_load_ss(&g_MinLength_163FEA524)));
        Vec direction = {scale * x, scale * y, scale * 0.f};
        Vec angles;
        VectorAngles_14042C5D0(&direction, &angles);
        Angles_14061ECA0((Weapon*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), &angles);
    }
    Launch_140A1A480(owner, self);
}
}
} // namespace src_m6

// --- Merged from zqwc_client_missile_position.cpp ---
namespace src_m7 {
// Source Engine game/shared: Client missile position scheduling.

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
    byte reserved[24];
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

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream* g_Random_14D415020;

namespace
{
extern "C" const __m128 g_Sign_141312B70;
extern "C" const __m128 g_Quarter_141312C50;
extern "C" const __m128 g_Eighth_1415BD340;
extern "C" const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
extern "C" const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}

struct Vector { float x, y, z; };

static FORCEINLINE float Degrees(float y, float x)
{
    float xy[4] = {y, y, x, x};
    float turns = _mm_cvtss_f32(Atan2Turns_1402FE780(xy));
    float result = turns * 6.28318548f * 180.f / 3.14159274f;
    return result < 0.f ? result + 360.f : result;
}

static DECOMP_NOINLINE void VectorAngles_14042C5D0(const Vector* v, Vector* a)
{
    float pitch, yaw;
    if (v->y == 0.f && v->x == 0.f)
    {
        yaw = 0.f;
        pitch = v->z > 0.f ? 270.f : 90.f;
    }
    else
    {
        yaw = Degrees(v->y, v->x);
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x*v->x + v->y*v->y)));
        pitch = Degrees(-v->z, length);
    }
    a->x = pitch;
    a->y = yaw;
    a->z = 0.f;
}



namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE void SinCos(__m128 x, __m128& sine, __m128& cosine)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    __m128 signC = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, _mm_add_epi32(quadrant, LowBit_1415BCD60)), 30));
    cosine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(c, even), _mm_andnot_ps(even, s)), signC);
    sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}


static DECOMP_NOINLINE void AngleVectors_14042C3A0(const Vector* a, Vector* forward, Vector* right, Vector* up)
{
    __m128 s, c;
    SinCos(_mm_mul_ps(_mm_set_ps(0.f, a->z, a->y, a->x), _mm_set1_ps(0.0174532925f)), s, c);
    float sp = s.m128_f32[0], sy = s.m128_f32[1], sr = s.m128_f32[2];
    float cp = c.m128_f32[0], cy = c.m128_f32[1], cr = c.m128_f32[2];
    if (forward)
        *forward = {cp*cy, cp*sy, -sp};
    if (right)
        *right = {cr*sy - sr*sp*cy, -cr*cy - sr*sp*sy, -sr*cp};
    if (up)
        *up = {cr*sp*cy + sr*sy, cr*sp*sy - sr*cy, cr*cp};
}

extern "C" void MissilePositionThink_140A06790(byte*);

// @decomp va=0x140a07c30 symbol=ScheduleMissilePosition_140A07C30 status=cleaned name=ScheduleMissilePosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScheduleMissilePosition_140A07C30(byte* self, const Vector* pos, const Vector* dir, int mode, bool flag, bool fixed)
{
    Field<bool>(self, 0x288e) = true;
    Field<bool>(self, 0x24d6) = true;
    Field<float>(self, 0x2494) = pos->x;
    Field<float>(self, 0x2498) = pos->y;
    Field<float>(self, 0x249c) = pos->z;
    Field<float>(self, 0x2858) = dir->x;
    Field<float>(self, 0x285c) = dir->y;
    Field<float>(self, 0x2860) = dir->z;
    Vector angles, forward, right, up;
    VectorAngles_14042C5D0(dir, &angles);
    AngleVectors_14042C3A0(&angles, &forward, &right, &up);
    Field<float>(self, 0x289c) = up.x;
    Field<float>(self, 0x28a0) = up.y;
    Field<float>(self, 0x28a4) = up.z;
    Field<float>(self, 0x28a8) = right.x;
    Field<float>(self, 0x28ac) = right.y;
    Field<volatile float>(self, 0x28b0) = right.z;
    Field<volatile bool>(self, 0x2898) = flag;
    Field<int>(self, 0x2894) = mode;
    Field<bool>(self, 0x2899) = fixed;
    Field<float>(self, 0x2890) = fixed ? 1.f : g_Random_14D415020->methods->RandomFloat(g_Random_14D415020, 0.9f, 1.f);
    Schedule(self, "MissilePositionThink", MissilePositionThink_140A06790);
}
} // namespace src_m7
