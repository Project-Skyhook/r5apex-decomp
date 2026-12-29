// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <immintrin.h>

// --- Merged from wc3_can_continue_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: CanContinue implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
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
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}




extern "C" bool HasAmmo_14101DFA0(byte*);
extern "C" bool CanSwitch_141019100(byte*);
extern "C" byte* NextWeapon_140BF22E0(byte*, byte*, bool);
extern "C" bool SwitchTo_140BE39E0(byte*, int, byte*);
extern "C" bool Reload_14100DE00(byte*);

// @decomp va=0x1410191b0 symbol=CanContinue_1410191B0 status=cleaned name=CanContinue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanContinue_1410191B0(byte* self, byte* player, bool checkTime, bool alternate, bool partial)
{
    if (checkTime && !(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x11f8)))
        goto rejected;
    if (self[0x1c89])
    {
        byte* owner = Resolve(Field<u32>(self, 0x11f0));
        if (owner && (owner[0x234] & 8))
            goto rejected;
    }
    if (!HasAmmo_14101DFA0(self))
    {
        if (!alternate)
            goto rejected;
        if (self[0x1531])
        {
            Changed(self);
            self[0x1531] = 0;
        }
        if (!CanSwitch_141019100(self) || !NextWeapon_140BF22E0(player, self, false))
            goto rejected;
        if (!SwitchTo_140BE39E0(player, 0, NextWeapon_140BF22E0(player, self, true)))
            goto rejected;
        SetTime(self, 0x11f8, EffectiveTime_1410038B0(self) + .3f);
        if (self[0x1530])
        {
            Changed(self);
            self[0x1530] = 0;
        }
        return true;
    }
    else
    {
        if (!self[0x266c])
            goto rejected;
        int ammo = Field<int>(self, 0x1224);
        bool reload;
        if (self[0x1c8b] && ammo <= 0 && !(byte(Field<u32>(player, 0x6128) >> 10) & 1))
            reload = true;
        else
            reload = false;
        if (partial && ammo < Field<int>(self, 0x1adc))
            reload = true;
        if (Field<int>(self, 0x1ac8) <= 0 || !reload || !Reload_14100DE00(self))
            goto rejected;
    }
    if (self[0x1530])
    {
        Changed(self);
        self[0x1530] = 0;
    }
    return true;
rejected:
    return false;
}
} // namespace src_u0

// --- Merged from wc3_missile_position_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: ScheduleMissilePosition implementation.

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x98)[index].callback = callback;
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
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

extern "C" RandomStream g_Random_14241D000;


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

extern "C" void MissilePositionThink_140FCA5F0(byte*);

// @decomp va=0x140fcb780 symbol=ScheduleMissilePosition_140FCB780 status=cleaned name=ScheduleMissilePosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScheduleMissilePosition_140FCB780(byte* self, const Vector* pos, const Vector* dir, int mode, bool flag, bool fixed)
{
    Field<bool>(self, 0x24f2) = true;
    Field<bool>(self, 0x23ce) = true;
    Field<float>(self, 0x238c) = pos->x;
    Field<float>(self, 0x2390) = pos->y;
    Field<float>(self, 0x2394) = pos->z;
    Field<float>(self, 0x24bc) = dir->x;
    Field<float>(self, 0x24c0) = dir->y;
    Field<float>(self, 0x24c4) = dir->z;
    Vector angles, forward, right, up;
    VectorAngles_14042C5D0(dir, &angles);
    AngleVectors_14042C3A0(&angles, &forward, &right, &up);
    Field<float>(self, 0x2500) = up.x;
    Field<float>(self, 0x2504) = up.y;
    Field<float>(self, 0x2508) = up.z;
    Field<float>(self, 0x250c) = right.x;
    Field<float>(self, 0x2510) = right.y;
    Field<volatile float>(self, 0x2514) = right.z;
    Field<volatile bool>(self, 0x24fc) = flag;
    Field<int>(self, 0x24f8) = mode;
    Field<bool>(self, 0x24fd) = fixed;
    RandomStream* rng = &g_Random_14241D000;
    Field<float>(self, 0x24f4) = fixed ? 1.f : rng->methods->RandomFloat(rng, 0.9f, 1.f);
    Schedule(self, "MissilePositionThink", MissilePositionThink_140FCA5F0);
}
} // namespace src_u1

// --- Merged from wc3_pattern_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: GetWeaponPattern implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


namespace
{
struct Pattern
{
    byte header[32];
    float values[12];
};
struct Owner
{
    void* reserved[0x2e8/8];
    bool (*IsPlayer)(byte*);
};
}
extern "C" int g_PatternCount_14D4E6FBC;
extern "C" Pattern g_Patterns_14D4E7390[];
extern "C" float Zoom_140BEE700(byte*);

static FORCEINLINE Pattern* Lookup(int index)
{
    return index > 0 && index < g_PatternCount_14D4E6FBC ? g_Patterns_14D4E7390 + index : nullptr;
}

static DECOMP_NOINLINE float Blend_14101A5C0(byte* self)
{
    float duration = Field<float>(self, 0x1de8);
    float current = Field<float>(self, 0x128c);
    if (duration == 0.f)
        return current;
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    float start = Field<float>(self, 0x1288);
    if (start > time)
        return current;
    float value = current + (time - start) * float(1.0 / duration);
    return value < 0.f ? 0.f : value > 1.f ? 1.f : value;
}

// @decomp va=0x141019ec0 symbol=GetWeaponPattern_141019EC0 status=cleaned name=GetWeaponPattern subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool GetWeaponPattern_141019EC0(byte* self, float* out)
{
    byte* player = Resolve(Field<u32>(self, 0x11f0));
    if (!player || !Field<Owner*>(player, 0)->IsPlayer(player))
        player = nullptr;
    Pattern* source = Lookup(Field<int>(self, 0x1dd8));
    if (!source)
        return false;
    Pattern* target = Lookup(Field<int>(self, 0x1ddc));
    Pattern blended;
    if (target && source != target)
    {
        float t = Blend_14101A5C0(self);
        blended.values[0] = (target->values[0] - source->values[0]) * t + source->values[0];
        blended.values[1] = (target->values[1] - source->values[1]) * t + source->values[1];
        blended.values[2] = (target->values[2] - source->values[2]) * t + source->values[2];
        blended.values[3] = (target->values[3] - source->values[3]) * t + source->values[3];
        blended.values[4] = (target->values[4] - source->values[4]) * t + source->values[4];
        blended.values[5] = (target->values[5] - source->values[5]) * t + source->values[5];
        blended.values[7] = (target->values[7] - source->values[7]) * t + source->values[7];
        blended.values[6] = (target->values[6] - source->values[6]) * t + source->values[6];
        blended.values[8] = (target->values[8] - source->values[8]) * t + source->values[8];
        blended.values[10] = (target->values[10] - source->values[10]) * t + source->values[10];
        blended.values[9] = (target->values[9] - source->values[9]) * t + source->values[9];
        blended.values[11] = (target->values[11] - source->values[11]) * t + source->values[11];
        source = &blended;
    }
    float zoom = Zoom_140BEE700(player);
    out[0] = (source->values[6] - source->values[0]) * zoom + source->values[0];
    out[1] = (source->values[7] - source->values[1]) * zoom + source->values[1];
    out[2] = (source->values[8] - source->values[2]) * zoom + source->values[2];
    out[3] = (source->values[9] - source->values[3]) * zoom + source->values[3];
    out[4] = (source->values[10] - source->values[4]) * zoom + source->values[4];
    out[5] = (source->values[11] - source->values[5]) * zoom + source->values[5];
    return true;
}
} // namespace src_u2

// --- Merged from wc3_reset_action_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: ResetWeaponAction implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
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
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



extern "C" void Trigger_14100ABE0(byte*, int);
extern "C" bool Suppress_140FFD790(byte*);
extern "C" void Reset_141008170(byte*, bool);

// @decomp va=0x1410140a0 symbol=ResetWeaponAction_1410140A0 status=cleaned name=ResetWeaponAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponAction_1410140A0(byte* self)
{
    Trigger_14100ABE0(self, 5);
    if (Suppress_140FFD790(self))
        return;
    if (byte* owner = Resolve(Field<u32>(self, 0x11f0)))
    {
        float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        SetTime(owner, 0x15c0, time);
        if (Resolve(Field<u32>(owner, 0x15c4)) != self)
        {
            Changed(owner);
            Field<u32>(owner, 0x15c4) = Field<u32>(self, 8);
        }
    }
    if (unsigned(Field<int>(self, 0x2750) - 1) <= 4 && self[0x1a70])
    {
        SetTime(self, 0x11f4, EffectiveTime_1410038B0(self));
        if (self[0x1298])
        {
            using Notify = void(*)(byte*, byte*);
            Field<Notify*>(self, 0x1258)[0](self + 0x1258, self + 0x1298);
            self[0x1298] = 0;
        }
        Reset_141008170(self, true);
    }
}
} // namespace src_u3

// --- Merged from wc3_sentry_check_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: CNPC_SentryTurret::SentryCanTarget implementation.

struct Entity
{
    void* methods;
    u32 handle;
};

template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}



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



extern "C" float g_MinLength_163FEA524;
extern "C" void Muzzle_140E9B940(Entity*, Vector*);

extern "C" bool InArc_141039FC0(const Vector*, Entity*, float);
extern "C" bool SameTeam_140BB6A40(int, int);
extern "C" bool Hostile_140BB6920(int, int);

// @decomp va=0x14103a080 symbol=SentryCanTarget_14103A080 status=cleaned name=CNPC_SentryTurret::SentryCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SentryCanTarget_14103A080(Entity* self, Entity* target)
{
    float arc = Field<float>(self, 0x6720);
    if (arc >= 0.f && arc < 180.f)
    {
        struct Temp
        {
            Vector center;
            int pad;
            Vector muzzle;
            int pad2;
            Vector angles;
        } points;
        Vector& center = points.center;
        Vector& muzzle = points.muzzle;
        Vector& angles = points.angles;
        Muzzle_140E9B940(self, &muzzle);
        Call<void>(target, 0x4a8, &center);
        float x = center.x - muzzle.x;
        float y = center.y - muzzle.y;
        float z = center.z - muzzle.z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        float inv = 1.f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        muzzle.x = x*inv;
        muzzle.y = y*inv;
        muzzle.z = z*inv;
        VectorAngles_14042C5D0(&muzzle, &angles);
        if (!(Field<float>(self, 0x6720) < 0.f) && !InArc_141039FC0(&angles, self, Field<float>(self, 0x6720)))
            goto reject;
    }
    if (!Field<byte>(target, 0x638))
    {
    reject:
        return false;
    }
    Entity* npc = Call<bool>(target, 0x230) ? target : nullptr;
    if (Field<int>(self, 0x594) < 2 || Field<int>(target, 0x594) < 2)
        return false;
    if (SameTeam_140BB6A40(Field<int>(target, 0x594), Field<int>(self, 0x594)))
        return false;
    if (npc && !Call<bool>(npc, 0xd68, self))
        return false;
    if (Call<int>(target, 0x1e8) != 3 && Field<int>(target, 0x594) >= 2 &&
        !Hostile_140BB6920(Field<int>(self, 0x594), Field<int>(target, 0x594)))
        return false;
    return true;
}
} // namespace src_u4

// --- Merged from wc3_try_action_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: TryWeaponAction implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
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

extern "C" bool CanContinue_1410191B0(byte*, byte*, bool, bool, bool);
extern "C" float Zoom_140BEE700(byte*);
extern "C" void StartActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);
extern "C" void SetState_141007750(byte*, int);

// @decomp va=0x1410033c0 symbol=TryWeaponAction_1410033C0 status=cleaned name=TryWeaponAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryWeaponAction_1410033C0(byte* self, byte* player)
{
    if (!self[0x1961])
        return false;
    int state = Field<int>(self, 0x1234);
    if (state == 13)
        return false;
    if (state == 10 && !(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x11f8)))
        return false;
    if (Field<int>(self, 0x12ec) > 0)
        return false;
    if (!self[0x1296])
        return false;
    bool alternate;
    if (self[0x1531] && Field<int>(self, 0x2930) == 0)
        alternate = true;
    else
        alternate = false;
    if (CanContinue_1410191B0(self, player, false, alternate, false))
        return true;
    if (self[0x1297])
        return false;
    if (self[0x1c8c])
    {
        if (Zoom_140BEE700(player) > Field<float>(self, 0x1994))
            return true;
        int mask = Field<int>(self, 0x2930) == 1 ? 0x30000 : 1;
        if (Field<int>(player, 0x60dc) & mask)
            return true;
    }
    StartActivity_14101B220(self, Field<int>(self, 0x12f0) + 0x219);
    float duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    float time = EffectiveTime_1410038B0(self);
    duration += time;
    SetTime(self, 0x11f8, duration);
    SetTime(self, 0x1230, Field<float>(self, 0x11f8));
    SetState_141007750(self, 13);
    return true;
}
} // namespace src_u5

// --- Merged from wc3_update_charge_large.cpp ---
namespace src_u6 {
// Source Engine game/shared: UpdateCharge implementation.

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
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int UpdateAmmoRegen_14101D800(byte*);
extern "C" void FinishCharge_14100F060(byte*, bool, int);
extern "C" void NotifyCharge_140B53D70(byte*, byte*);
extern "C" void Consume_140B58F10(byte*, int);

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

// @decomp va=0x141005120 symbol=UpdateCharge_141005120 status=cleaned name=UpdateCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateCharge_141005120(byte* self)
{
    if (UpdateAmmoRegen_14101D800(self) == -1 && Field<float>(self, 0x1548) > -1.f)
        SetTime(self, 0x1548, -1.f);
    float duration = Field<float>(self, 0x1ca4);
    if (duration == 0.f)
        return;
    if (Field<int>(self, 0x1234) == 4 && self[0x1ccc] && duration > 0.f &&
        Field<float>(self, 0x153c) > Field<float>(self, 0x1540) && Field<float>(self, 0x153c) > 0.f &&
        Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - Field<float>(self, 0x153c) > duration)
    {
        SetTime(self, 0x1544, 1.f);
        FinishCharge_14100F060(self, true, 0);
        NotifyCharge_140B53D70(Resolve(Field<u32>(self, 0x11f0)), self);
    }
    int state = Field<int>(self, 0x1234);
    if ((unsigned(state - 5) <= 1 || GraceWindow_140FEAB90(self) || self[0x1551]) && Field<int>(self, 0x1b4c))
    {
        int ticks = int((Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - Field<float>(self, 0x153c)) / (1.f / 60.f));
        int previous = Field<int>(self, 0x1558);
        if (ticks != previous)
        {
            int count = ticks - previous;
            Changed(self);
            Field<int>(self, 0x1558) = ticks;
            _ReadWriteBarrier();
            int cost = count * Field<int>(self, 0x1b4c);
            if (cost > 0)
                Consume_140B58F10(Resolve(Field<u32>(self, 0x11f0)), cost);
        }
    }
}
} // namespace src_u6

// --- Merged from wc3_vortex_init_large.cpp ---
namespace src_u7 {
// Source Engine game/shared: InitVortexSphere implementation.

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void BaseInit_140CE3770(byte*, bool);
extern "C" void* g_VortexTable_1415A6B08[];
extern "C" byte* g_VortexHead_14D4EDC08;
extern "C" void VortexTouch_140FC1410(byte*, byte*);

template<class T>
static FORCEINLINE void ClearField(byte* self, int offset)
{
    if (Field<T>(self, offset) != T())
    {
        MarkChanged(self);
        Field<T>(self, offset) = T();
    }
}

static FORCEINLINE void ClearTarget(byte* self, int offset)
{
    if (Resolve(Field<u32>(self, offset)))
    {
        MarkChanged(self);
        Field<u32>(self, offset) = ~0u;
    }
}

// @decomp va=0x140fbf470 symbol=InitVortexSphere_140FBF470 status=cleaned name=InitVortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* InitVortexSphere_140FBF470(byte* self)
{
    BaseInit_140CE3770(self, false);
    Field<void**>(self, 0) = g_VortexTable_1415A6B08;
    Field<u64 volatile>(self, 0xb14) = 0;
    Field<int volatile>(self, 0xb1c) = 0;
    Field<u64 volatile>(self, 0xb28) = ~0ull;
    Field<u64 volatile>(self, 0xb34) = 0;
    Field<int volatile>(self, 0xb30) = 0;
    Field<decltype(&VortexTouch_140FC1410) volatile>(self, 0x490) = VortexTouch_140FC1410;

    byte* head = g_VortexHead_14D4EDC08;
    Field<byte* volatile>(self, 0xb48) = nullptr;
    Field<byte* volatile>(self, 0xb50) = head;
    if (head)
        Field<byte*>(head, 0xb48) = self;
    g_VortexHead_14D4EDC08 = self;

    ClearField<int>(self, 0xb20);
    ClearField<int>(self, 0xb24);
    ClearTarget(self, 0xb28);
    ClearTarget(self, 0xb2c);
    ClearField<void*>(self, 0xb40);
    ClearField<float>(self, 0xb14);
    ClearField<float>(self, 0xb18);
    Field<float>(self, 0xb5c) = -1.f;
    Field<float>(self, 0xb60) = -1.f;
    return self;
}
} // namespace src_u7
