// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstring>
#include <cmath>

// --- Merged from sr14_damped_spring_vec.cpp ---
namespace src_m0 {
struct CGlobalVarsBase
{
    u8 pad_00[0x30];
    float frametime;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" float sub_1412014F0(float x);
extern "C" void sub_140433BC0(float* pos, float* vel, float damping, float disc, float dt);

// @decomp va=0x140b8ae00 symbol=DampedSpringVector_140B8AE00 status=cleaned name=sub_140b8ae00 subsys=particles
extern "C" DECOMP_NOINLINE void DampedSpringVector_140B8AE00(Vector* pos, Vector* vel, const float* params)
{
    if (0.001f >= pos->x * pos->x + pos->y * pos->y + pos->z * pos->z &&
        0.001f >= vel->x * vel->x + vel->y * vel->y + vel->z * vel->z)
    {
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        vel->x = 0.0f;
        vel->y = 0.0f;
        vel->z = 0.0f;
        return;
    }

    float dt = gpGlobals_14D4EC368->frametime;
    {
        float k = params[0];
        float c = params[3];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->x;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->x) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->x = (bTerm + aTerm) * e;
            vel->x = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->x, &vel->x, c, disc, dt);
        }
        else
        {
            float p0 = pos->x;
            float c2 = c * 0.5f;
            float slope = c2 * p0 + vel->x;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->x = p * e;
            vel->x = (slope - p * c2) * e;
        }
    }
    {
        float k = params[1];
        float c = params[4];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->y;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->y) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->y = (bTerm + aTerm) * e;
            vel->y = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->y, &vel->y, c, disc, dt);
        }
        else
        {
            float c2 = c * 0.5f;
            float p0 = pos->y;
            float slope = p0 * c2 + vel->y;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->y = p * e;
            vel->y = (slope - p * c2) * e;
        }
    }
    {
        float k = params[2];
        float c = params[5];
        float disc = c * c - k * 4.0f;
        if (disc > 0.000001f)
        {
            float r = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(disc)));
            float p0 = pos->z;
            float b = ((c * 0.5f + r * 0.5f) * p0 + vel->z) / r;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float aTerm = sub_1412014F0((r * -0.5f) * dt) * (p0 - b);
            float bTerm = sub_1412014F0((r * 0.5f) * dt) * b;
            pos->z = (bTerm + aTerm) * e;
            vel->z = ((bTerm + aTerm) * c - (bTerm - aTerm) * r) * (e * -0.5f);
        }
        else if (disc < -0.000001f)
        {
            sub_140433BC0(&pos->z, &vel->z, c, disc, dt);
        }
        else
        {
            float c2 = c * 0.5f;
            float p0 = pos->z;
            float slope = p0 * c2 + vel->z;
            float e = sub_1412014F0((c * -0.5f) * dt);
            float p = slope * dt + p0;
            pos->z = p * e;
            vel->z = (slope - p * c2) * e;
        }
    }
}
} // namespace src_m0

// --- Merged from zq2p_restore_weapon_slot.cpp ---
namespace src_m1 {
namespace
{
struct Entity;
struct GlobalState
{
    byte pad[0x78];
    struct Registry
    {
        byte pad[0x40];
        short dirty[65536];
    }* registry;
};
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Entity
{
    struct Methods
    {
        void* reserved[0xb68 / 8];
        void (*Changed)(Entity*, void*);
    }* methods;
    unsigned handle;
    byte pad0c[0x4c];
    short index;
};
struct Handles
{
    struct Methods
    {
        void (*Changed)(Handles*, unsigned*);
    }* methods;
    byte pad[0x3c];
    unsigned values[8];
};
extern "C" GlobalState* g_Globals_14D4EC368;
extern "C" Slot g_Slots_14241F1A8[];
extern "C" void AssignSlot_140B524D0(Entity*, int, Entity*);
extern "C" void PrepareSlot_140B539D0(Entity*, int);
extern "C" void UpdateWeapon_140FFCAD0(Entity*);

template<class T>
static FORCEINLINE T& At(Entity* self, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        const auto& slot = g_Slots_14241F1A8[static_cast<u16>(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
static FORCEINLINE void MarkChanged(Entity* self, short mask)
{
    const short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_Globals_14D4EC368->registry->dirty[index], mask);
}
}

// The second argument's home slot holds the replicated handle. Its incoming value is unused.
// @decomp va=0x140bf4a30 symbol=RestoreWeaponSlot_140BF4A30 status=cleaned name=RestoreWeaponSlot subsys=particles
extern "C" DECOMP_NOINLINE void RestoreWeaponSlot_140BF4A30(Entity* self, volatile unsigned stored = 0)
{
    Entity* weapon = Resolve(At<unsigned>(self, 0x16cc));
    if (!weapon || static_cast<unsigned>(At<int>(weapon, 0x2750) - 1) > 4 || At<float>(weapon, 0x1ca4) == 0.0f)
        return;
    int slot = At<int>(weapon, 0x2754);
    if (!slot)
        return;

    volatile byte invalid = 0xff;
    auto& selected = At<byte>(self, 0x16ee);
    if (selected != 0xff)
    {
        self->methods->Changed(self, &selected);
        selected = 0xff;
        slot = At<int>(weapon, 0x2754);
    }
    AssignSlot_140B524D0(self, 0, nullptr);
    const short mask = 0x200;
    if (At<int>(weapon, 0x1220) != 2)
    {
        MarkChanged(weapon, mask);
        At<int>(weapon, 0x1220) = 2;
    }
    union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
    handle = weapon->handle;
    stored = handle;
    auto& field = At<unsigned>(self, 0x16cc + slot * sizeof(unsigned));
    if (field != handle)
    {
        auto& handles = At<Handles>(self, 0x1688);
        handles.methods->Changed(&handles, &field);
        field = handle;
    }
    At<int>(weapon, 0x2930) = At<int>(weapon, 0x2754);
    PrepareSlot_140B539D0(self, 0);
    const unsigned shift = At<byte>(weapon, 0x2754);
    const byte active = At<byte>(self, 0x170c);
    if (active & static_cast<byte>(1u << shift))
    {
        const byte cleared = active & ~(1u << shift);
        if (active != cleared)
        {
            MarkChanged(self, mask);
            At<byte>(self, 0x170c) = cleared;
        }
    }
    UpdateWeapon_140FFCAD0(weapon);
}
} // namespace src_m1

// --- Merged from zq2p_update_slot.cpp ---
namespace src_m2 {
namespace
{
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

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

using Check = bool (*)(byte*);
using Inventory = byte* (*)(byte*);
using Event = void (*)(byte*, byte*, int, float);
using Sequence = void (*)(byte*, byte*, int, float, float, bool);
extern "C" void PrepareSlot_140B539D0(byte*, int);
extern "C" byte* FindWeapon_140B53310(byte*, int);
extern "C" void AssignSlot_140B524D0(byte*, int, byte*);
extern "C" bool Fallback_141007AD0(byte*, bool);
extern "C" bool StartActivity_1410087B0(byte*, bool, bool);
extern "C" void SetSlot_140BFBF50(byte*, int);
extern "C" void Player_ResetNetVarsA_140BF2CD0(byte*);
}

// @decomp va=0x140b53d70 symbol=UpdateWeaponSlot_140B53D70 status=cleaned name=UpdateWeaponSlot subsys=particles
extern "C" DECOMP_NOINLINE void UpdateWeaponSlot_140B53D70(byte* owner, byte* weapon)
{
    if (owner[0x1718])
    {
        byte* settings = Field<byte*>(weapon, 0x15a8);
        if (Field<Check*>(owner, 0)[0x230 / 8](owner))
        {
            if (settings[0x275])
            {
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x317, 0.f);
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x31a, 0.f);
            }
            if (settings[0x276])
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x319, 0.f);
        }
        if (settings[0x275])
            Field<Sequence*>(owner, 0)[0xa68 / 8](owner, weapon, 0x318, -1.f, -1.f, true);
        else if (settings[0x274])
            Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x31a, Field<float>(weapon, 0x1dac));
    }
    int slot = Field<int>(weapon, 0x2930);
    PrepareSlot_140B539D0(owner, slot);
    byte* player = Field<Check*>(owner, 0)[0x2e8 / 8](owner) ? owner : nullptr;
    byte* selected = FindWeapon_140B53310(owner, slot);
    if (selected)
    {
        if (player)
        {
            AssignSlot_140B524D0(player, slot, selected);
            volatile byte invalidSlot = 0xff;
            if (player[0x16d8 + slot] != 0xff)
            {
                Changed(player);
                player[0x16d8 + slot] = 0xff;
            }
        }
        if (player && unsigned(Field<int>(weapon, 0x2750)) - 4 <= 1 && !Field<bool>(weapon, 0x1965))
            StartActivity_1410087B0(selected, false, true);
        else
            Fallback_141007AD0(selected, Field<bool>(weapon, 0x1965));
    }
    else
    {
        byte* inventory = Field<Inventory*>(owner, 0)[0xa58 / 8](owner);
        byte* alternate = Resolve(Field<unsigned>(inventory, 0x44 + size_t(slot) * 4));
        if (alternate && !Field<bool>(weapon, 0x1965))
        {
            if (player && unsigned(Field<int>(weapon, 0x2750)) - 4 <= 1)
                StartActivity_1410087B0(alternate, false, true);
            else if (weapon[0x1966])
                Fallback_141007AD0(alternate, false);
            else
                StartActivity_1410087B0(alternate, false, false);
        }
    }
    if (player)
    {
        unsigned mask = Field<unsigned>(player, 0x61f8);
        int next = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot)) + 1;
        unsigned bit = (next - 1) & 255;
        if (!(mask & (1u << bit)) &&
            (Field<float>(player, 0x61d8 + size_t(slot) * 4) <= 0.f))
            SetSlot_140BFBF50(player, next);
        if (player[0x6ecc])
            Player_ResetNetVarsA_140BF2CD0(player);
    }
}
} // namespace src_m2

// --- Merged from zqpt_anim.cpp ---
namespace src_m3 {
// Copies model scale, model index, cycle, effects, and sequence state between animating entities.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* entities;
};
struct Studio { void* data; void* header; };
struct Models
{
    struct Methods
    {
        void* reserved;
        void* (*Find)(Models*, int);
    }* methods;
};
struct Entity
{
    byte pad[0x58];
    short index;
    byte reserved5a[0x68 - 0x5a];
    u64 model;
    byte reserved70[0x10];
    int value;
    byte reserved84[0xc8 - 0x84];
    unsigned flags;
    byte reservedcc[0xde - 0xcc];
    short modelIndex;
    byte reservede0[0xb2c - 0xe0];
    int state;
    u16 style;
    u16 padb32;
    int skin;
    int body;
    byte padb3c[8];
    float scale;
    byte padb48[0xfd8 - 0xb48];
    Studio* studio;
    int sequence;
    float cycle;
    byte padfe8[0xff4 - 0xfe8];
    float rate;
    byte padff8[0x1250 - 0xff8];
    float endTime;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Models* g_Models_14D4EC360;
extern "C" void SetModelIndex_140B61940(Entity*, int);
extern "C" void Notify_140B5DFD0(Entity*, int);
extern "C" void QueueAnimating_140CCCCA0(Entity*);
extern "C" void SetEffects_140B59CD0(Entity*, unsigned);
extern "C" void ResetSequence_140B4E7C0(Entity*, int);
extern "C" void LockStudio_140B4F170(Entity*);
extern "C" void CopyState_140CC8D40(Entity*, const Entity*);
extern "C" void UpdateAnimation_140B4E700(Entity*);
extern "C" float Entity_SampleCurveParam_140CC5940(Entity*, Studio*, int);

static FORCEINLINE void MarkChanged(Entity* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->entities + 0x40) + index, 0x200);
}

static FORCEINLINE void ClearEffect(Entity* self, unsigned bit)
{
    unsigned flags = self->flags;
    unsigned mask = 1u << bit;
    if ((_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) && (flags & mask))
    {
        unsigned updated = flags & ~mask;
        if (flags != updated)
        {
            MarkChanged(self);
            self->flags = updated;
        }
    }
}
}

// @decomp va=0x140bdcd70 symbol=CopyAnimation_140BDCD70 status=cleaned name=CopyAnimation subsys=particles
extern "C" DECOMP_NOINLINE void CopyAnimation_140BDCD70(Entity* self, const Entity* source)
{
    float scale = source->scale;
    if (self->scale != scale)
    {
        MarkChanged(self);
        self->scale = scale;
    }
    self->model = source->model;
    SetModelIndex_140B61940(self, source->modelIndex);
    if (self->cycle != source->cycle)
    {
        self->cycle = source->cycle;
        Notify_140B5DFD0(self, 8);
        QueueAnimating_140CCCCA0(self);
    }
    SetEffects_140B59CD0(self, source->flags | 8);
    ResetSequence_140B4E7C0(self, source->sequence);
    self->value = source->value;
    self->skin = source->skin;
    self->state = source->state;
    self->style = source->style;
    self->body = source->body;
    LockStudio_140B4F170(self);
    ClearEffect(self, 3);
    ClearEffect(self, 4);
    CopyState_140CC8D40(self, source);
    float rate = source->rate;
    if (self->rate != rate)
    {
        MarkChanged(self);
        self->rate = rate;
    }
    QueueAnimating_140CCCCA0(self);
    UpdateAnimation_140B4E700(self);
    float cycle = self->cycle;
    int sequence = self->sequence;
    if (!self->studio && g_Models_14D4EC360->methods->Find(g_Models_14D4EC360, self->modelIndex))
        LockStudio_140B4F170(self);
    Studio* studio = self->studio;
    if (!studio || !studio->header)
        studio = nullptr;
    float duration = Entity_SampleCurveParam_140CC5940(self, studio, sequence);
    self->endTime = float((1.0 - cycle) * duration / self->rate + g_Globals_14D4EC368->time);
}
} // namespace src_m3

// --- Merged from zqpt_axes.cpp ---
namespace src_m4 {
// Debug overlay: draws a 3D cross marker at an origin.

namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[5];
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

// @decomp va=0x140b76e70 symbol=Cross3D_140B76E70 status=cleaned name=NDebugOverlay_Client::Cross3D subsys=particles
extern "C" DECOMP_NOINLINE void Cross3D_140B76E70(const Vector& origin, float size,
    int r, int g, int b, bool noDepthTest, float duration)
{
    Vector x[2] = {{origin.x - size, origin.y - 0.0f, origin.z - 0.0f},
                   {origin.x + size, origin.y + 0.0f, origin.z + 0.0f}};
    Line(x[1], x[0], r, g, b, noDepthTest, duration);
    Vector y[2] = {{origin.x - 0.0f, origin.y - size, origin.z - 0.0f},
                   {origin.x + 0.0f, origin.y + size, origin.z + 0.0f}};
    Line(y[1], y[0], r, g, b, noDepthTest, duration);
    Vector z[2] = {{origin.x - 0.0f, origin.y - 0.0f, origin.z - size},
                   {origin.x + 0.0f, origin.y + 0.0f, origin.z + size}};
    Line(z[1], z[0], r, g, b, noDepthTest, duration);
}
} // namespace src_m4

// --- Merged from zqpt_circle.cpp ---
namespace src_m5 {
// Draws a 16-segment debug overlay circle in client world space.

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 half = _mm_set_ss(kHalfPi);

    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, half);

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}


namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[4];
        void (*Triangle)(DebugOverlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

// @decomp va=0x140b78690 symbol=Circle_140B78690 status=cleaned name=NDebugOverlay_Client::Circle subsys=particles
extern "C" DECOMP_NOINLINE void Circle_140B78690(const Vector& origin, const Vector& axisX, const Vector& axisY,
    float radius, int r, int g, int b, int alpha, bool noDepthTest, float duration)
{
    Vector first = {origin.x + axisX.x * radius, origin.y + axisX.y * radius, origin.z + axisX.z * radius};
    Vector previous;
    Vector next = first;
    for (unsigned i = 1; i <= 16; ++i)
    {
        previous.x = next.x;
        previous.y = next.y;
        previous.z = next.z;
        __m128 sc = FastSinCos(float(i) * 0.3926990817f);
        float cosine = _mm_cvtss_f32(sc);
        float sine = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
        float pxx = cosine * axisX.x;
        float pxy = cosine * axisX.y;
        float pxz = cosine * axisX.z;
        float pyx = sine * axisY.x;
        float pyy = sine * axisY.y;
        float pyz = sine * axisY.z;
        float x = origin.x + pxx * radius + pyx * radius;
        float y = origin.y + pxy * radius + pyy * radius;
        float z = origin.z + pxz * radius + pyz * radius;
        next = {x, y, z};
        Line(previous, next, r, g, b, noDepthTest, duration);
        if (alpha && i > 1)
            g_Overlay_14D4ECC50->methods->Triangle(g_Overlay_14D4ECC50, first, previous, next, r, g, b, alpha, noDepthTest, duration);
    }
}
} // namespace src_m5

// --- Merged from zqpt_dispatch.cpp ---
namespace src_m6 {
// Server temporary-entity recipient filter and particle dispatch.

namespace ParticleRecipients
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ParticleRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_141544DD0[];


inline ParticleRecipients::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
        field = value;
}

static FORCEINLINE Vector& SetPoint(u8* self, int offset, const Vector& v)
{
    Vector& point = *reinterpret_cast<Vector*>(self + offset);
    if (v.x != point.x || v.y != point.y || v.z != point.z)
    {
        point.x = v.x;
        point.y = v.y;
        point.z = v.z;
    }
    return point;
}

struct Effects
{
    struct Methods
    {
        void* reserved;
        bool (*Blocked)(Effects*, Filter*);
    }* methods;
};

extern "C" Effects g_effects_1427B2890;

extern "C" void Dispatch_140D0C790(u8*, Filter*);
extern "C" void Warn_1408DDB70(const char*, ...);
struct ParticleTable
{
    struct Methods
    {
        void* pad[4];
        int (*Count)(ParticleTable*);
    }* methods;
};
extern "C" ParticleTable* g_ParticleTable_14D4EC378;
extern "C" u8 g_ParticleEvent_14236F3A0[];

// @decomp va=0x140b80e30 symbol=DispatchParticle_140B80E30 status=cleaned name=DispatchParticle subsys=particles
extern "C" DECOMP_NOINLINE void DispatchParticle_140B80E30(int index, const Vector& origin, const Vector& angles)
{
    if (index < 0 || index > g_ParticleTable_14D4EC378->methods->Count(g_ParticleTable_14D4EC378))
    {
        Warn_1408DDB70("Invalid particle system index %d", index);
        return;
    }

    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        Set(g_ParticleEvent_14236F3A0, 0x18, index);
        SetPoint(g_ParticleEvent_14236F3A0, 0x1c, origin);
        SetPoint(g_ParticleEvent_14236F3A0, 0x28, Vector{angles.x, angles.y, angles.z});
        SetPoint(g_ParticleEvent_14236F3A0, 0x34, Vector{0.0f, 0.0f, 0.0f});
        Dispatch_140D0C790(g_ParticleEvent_14236F3A0, &filter);
    }
}

// @decomp va=0x140b81190 symbol=DispatchParticleAtPoint_140B81190 status=cleaned name=DispatchParticleAtPoint subsys=particles
extern "C" DECOMP_NOINLINE void DispatchParticleAtPoint_140B81190(int index, const Vector& origin, const Vector& angles, const Vector& point)
{
    if (index < 0 || index > g_ParticleTable_14D4EC378->methods->Count(g_ParticleTable_14D4EC378))
    {
        Warn_1408DDB70("Invalid particle system index %d", index);
        return;
    }

    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        Set(g_ParticleEvent_14236F3A0, 0x18, index);
        SetPoint(g_ParticleEvent_14236F3A0, 0x1c, origin);
        SetPoint(g_ParticleEvent_14236F3A0, 0x28, Vector{angles.x, angles.y, angles.z});
        SetPoint(g_ParticleEvent_14236F3A0, 0x34, point);
        Dispatch_140D0C790(g_ParticleEvent_14236F3A0, &filter);
    }
}
} // namespace src_m6

// --- Merged from zqpt_ground_trace.cpp ---
namespace src_m7 {
// Particles/world: performs a downward ground trace.

namespace ServerGroundTest
{
struct Vector { float x,y,z; };
struct Trace
{
    byte start[16];
    Vector end;
    float w;
    Vector normal;
    float distance;
    float fraction;
    byte pad[5];
    bool startSolid;
    byte reserved[0x146];
};
struct Query
{
    void* player;
    Vector up;
    byte data[0x44];
};
extern "C" void TracePlayerHull_140BB20C0(Query*, Vector*, Vector*, Trace*);

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

// @decomp va=0x140bb0450 symbol=TraceGround_140BB0450 status=cleaned name=TraceGround subsys=particles
extern "C" DECOMP_NOINLINE bool TraceGround_140BB0450(Query* query, Trace* tr, const Vector& origin, float length)
{
    Vector start = origin;
    Vector end = {
        origin.x - length * query->up.x,
        origin.y - length * query->up.y,
        origin.z - length * query->up.z
    };
    TracePlayerHull_140BB20C0(query, &start, &end, tr);
    if (tr->startSolid)
    {
        start.x += query->up.x;
        start.y += query->up.y;
        start.z += query->up.z;
        TracePlayerHull_140BB20C0(query, &start, &end, tr);
        if (tr->startSolid)
            return false;
    }
    if (!(tr->fraction <= 0.f))
    {
        if (tr->fraction >= 1.f || Dot(query->up, tr->normal) < .7f)
            return false;

        _ReadBarrier();
        float x = origin.x, y = origin.y, z = origin.z;
        Vector delta = {tr->end.x - x, tr->end.y - y, tr->end.z - z};
        if (float(fabs(double(Dot(delta, query->up)))) <= .015625f)
        {
            tr->end.x = x;
            tr->end.y = y;
            tr->end.z = z;
            tr->w = 0.f;
        }
    }
    return true;
}
}
} // namespace src_m7

// --- Merged from zqpt_mask.cpp ---
namespace src_m8 {
// Server temporary-entity recipient filter and particle dispatch.

namespace ParticleRecipients
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ParticleRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_141544DD0[];


inline ParticleRecipients::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
        field = value;
}

static FORCEINLINE Vector& SetPoint(u8* self, int offset, const Vector& v)
{
    Vector& point = *reinterpret_cast<Vector*>(self + offset);
    if (v.x != point.x || v.y != point.y || v.z != point.z)
    {
        point.x = v.x;
        point.y = v.y;
        point.z = v.z;
    }
    return point;
}

struct Effects
{
    struct Methods
    {
        void* reserved;
        bool (*Blocked)(Effects*, Filter*);
    }* methods;
};

extern "C" Effects g_effects_1427B2890;

extern "C" void Dispatch_140D0C790(u8*, Filter*);

struct EntitySlot
{
    u8* entity;
    unsigned serial;
    u8 data[36];
};
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" u8 CClientMgr_CheckAndSend(void*, int, int, int);
extern "C" u8 g_Event_14234BF00[];

static FORCEINLINE u8* Lookup(const unsigned& handle)
{
    if (handle != ~0u)
    {
        EntitySlot& slot = g_Slots_14241F1A8[u16(handle)];
        if (slot.serial == reinterpret_cast<const volatile u16*>(&handle)[1])
            return slot.entity;
    }
    return nullptr;
}

// @decomp va=0x140b821a0 symbol=DispatchAttached_140B821A0 status=cleaned name=DispatchAttached subsys=particles
extern "C" DECOMP_NOINLINE void DispatchAttached_140B821A0(u8* self, int index, int type, int attachment,
    const Vector& origin, const Vector& angles, int mode, int option)
{
    if (!CClientMgr_CheckAndSend(self, index, type, attachment))
        return;
    u64 mask = *reinterpret_cast<u64*>(self + 0xae8);
    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            if (*reinterpret_cast<u64*>(player + 0xae8) & mask)
                AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        u8* event = g_Event_14234BF00;
        Set(event, 0x18, index);
        _ReadWriteBarrier();
        unsigned& handle = *reinterpret_cast<unsigned*>(event + 0x1c);
        if (Lookup(handle) != self)
            handle = *reinterpret_cast<unsigned*>(self + 8);
        Set(event, 0x20, type);
        Set(event, 0x24, attachment);
        SetPoint(event, 0x30, origin);
        SetPoint(event, 0x3c, Vector{angles.x, angles.y, angles.z});
        Set(event, 0x28, mode);
        Set(event, 0x2c, option);
        Dispatch_140D0C790(event, &filter);
    }
}
} // namespace src_m8

// --- Merged from zqpt_maskshort.cpp ---
namespace src_m9 {
// Server temporary-entity recipient filter and particle dispatch.

namespace ParticleRecipients
{
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace ParticleRecipients;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_141544DD0[];

inline ParticleRecipients::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
        field = value;
}

struct Effects
{
    struct Methods
    {
        void* reserved;
        bool (*Blocked)(Effects*, Filter*);
    }* methods;
};

extern "C" Effects g_effects_1427B2890;

extern "C" void Dispatch_140D0C790(u8*, Filter*);

struct EntitySlot
{
    u8* entity;
    unsigned serial;
    u8 data[36];
};
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" u8 CClientMgr_CheckAndSend(void*, int, int, int);
extern "C" u8 g_Event_14234B6D0[];

static FORCEINLINE u8* Lookup(const unsigned& handle)
{
    if (handle != ~0u)
    {
        const u16 index = u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)));
        const size_t slotIndex = size_t(_mm_cvtsi128_si64(_mm_cvtsi64_si128(index)));
        EntitySlot& slot = g_Slots_14241F1A8[slotIndex];
        _ReadWriteBarrier();
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

// @decomp va=0x140b81ac0 symbol=DispatchAttachment_140B81AC0 status=cleaned name=DispatchAttachment subsys=particles
extern "C" DECOMP_NOINLINE void DispatchAttachment_140B81AC0(u8* self, int index, int type, int attachment,
    int mode, int option)
{
    if (!CClientMgr_CheckAndSend(self, index, type, attachment))
        return;
    u64 mask = *reinterpret_cast<u64*>(self + 0xae8);
    Filter filter;
    filter.methods = g_methods_141544DD0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            if (*reinterpret_cast<u64*>(player + 0xae8) & mask)
                AddRecipient(&filter, player);
    }

    if (!g_effects_1427B2890.methods->Blocked(&g_effects_1427B2890, &filter))
    {
        u8* event = g_Event_14234B6D0;
        Set(event, 0x18, index);
        _ReadWriteBarrier();
        unsigned& handle = *reinterpret_cast<unsigned*>(event + 0x1c);
        if (Lookup(handle) != self)
            handle = *reinterpret_cast<unsigned*>(self + 8);
        Set(event, 0x20, type);
        Set(event, 0x24, attachment);
        Set(event, 0x28, mode);
        Set(event, 0x2c, option);
        Dispatch_140D0C790(event, &filter);
    }
}
} // namespace src_m9

// --- Merged from zqpt_math.cpp ---
namespace src_m10 {
// @decomp va=0x140f450a0 symbol=GetCachedDistance status=cleaned name=sub_140f450a0 subsys=particles
extern "C" DECOMP_NOINLINE float GetCachedDistance(const float* cache, const float* start, const float* end, const u8* info)
{
    u8 index = info[12];
    if (index == 255)
    {
        float x = end[0] - start[0];
        float y = end[1] - start[1];
        float z = end[2] - start[2];
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    }
    return cache[index & 31];
}
} // namespace src_m10

// --- Merged from zqpt_network.cpp ---
namespace src_m11 {
extern u8* g_pNetGlobals_14d4ec368;

static __forceinline void MarkDirty(u8* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + index, 0x200);
    }
}

template<typename T>
static __forceinline void SetField(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        MarkDirty(self);
        field = value;
    }
}

extern "C" void Warning_1408ddb70(const char*, ...);
extern "C" void Update_140b99b60(u8*);
extern "C" void RefreshEntityCollision_140CFA810(u8*);
extern "C" void SetCollisionMode_140b72690(u8*, int);
extern "C" void RefreshState_140d649b0(u8*);
extern "C" void SetCollisionFlags_140b72a90(u8*, int);

// @decomp va=0x140b5a1e0 symbol=EnableHighlighting status=cleaned name=sub_140b5a1e0 subsys=particles
extern "C" DECOMP_NOINLINE bool EnableHighlighting(u8* self)
{
    u32 flags = *reinterpret_cast<u32*>(self + 0xd8);
    if (!(static_cast<u8>(flags >> 15) & 1))
    {
        if (*reinterpret_cast<int*>(self + 0x88) != *reinterpret_cast<int*>(g_pNetGlobals_14d4ec368 + 0x40))
        {
            Warning_1408ddb70("Highlight: at least one highlight setter should be called at creation time to enable later usage of highlightings.\n");
            return false;
        }
        SetField(self, 0xd8, flags | 0x8000);
    }
    return true;
}

// @decomp va=0x140b99c10 symbol=UpdateOwnerTimestamp status=cleaned name=sub_140b99c10 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateOwnerTimestamp(u8* self)
{
    Update_140b99b60(self);
    u8* globals = g_pNetGlobals_14d4ec368;
    const float& time = *reinterpret_cast<float*>(globals + 0x10);
    u8* owner = *reinterpret_cast<u8**>(self + 8);
    float& field = *reinterpret_cast<float*>(owner + 0x66f8);
    if (field != time)
    {
        MarkDirty(owner);
        field = time;
    }
}

// @decomp va=0x140b55aa0 symbol=SetEntityInterval status=cleaned name=sub_140b55aa0 subsys=particles
extern "C" DECOMP_NOINLINE void SetEntityInterval(u8* __restrict self, float delay, float duration)
{
    float start = *reinterpret_cast<float*>(g_pNetGlobals_14d4ec368 + 0x28) + delay;
    SetField(self, 0x15b4, start);
    SetField(self, 0x15b8, *reinterpret_cast<float*>(self + 0x15b4) + duration);
}

// @decomp va=0x140b6cd20 symbol=RefreshCollisionFlags status=cleaned name=sub_140b6cd20 subsys=particles
extern "C" DECOMP_NOINLINE void RefreshCollisionFlags(u8* self)
{
    RefreshEntityCollision_140CFA810(self);
    SetCollisionMode_140b72690(self + 0x328, 0);
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    if (static_cast<u8>(flags >> 1) & 1)
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + *reinterpret_cast<short*>(self + 0x58), 4);
        RefreshState_140d649b0(self);
    }
    else if (!(flags & 1))
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + *reinterpret_cast<short*>(self + 0x58), 8);
        RefreshState_140d649b0(self);
    }
    SetCollisionFlags_140b72a90(self + 0x328, *reinterpret_cast<int*>(self + 0x350) | 0x1000);
}
} // namespace src_m11

// --- Merged from zqpt_oriented_bounds.cpp ---
namespace src_m12 {
// Particles: computes the world-space axis-aligned bounds of an oriented box.

// Three (direction.xyz, half-extent) rows followed by the box center.
// Corner index bits select the positive side of each local axis.
static DECOMP_NOINLINE void OrientedBox_GetCorners(const float box[15], float corners[8][3])
{
    corners[0][0] = box[12] - box[0] * box[3] - box[4] * box[7] - box[8] * box[11];
    corners[0][1] = box[13] - box[1] * box[3] - box[5] * box[7] - box[9] * box[11];
    corners[0][2] = box[14] - box[2] * box[3] - box[6] * box[7] - box[10] * box[11];

    corners[1][0] = box[12] + box[0] * box[3] - box[4] * box[7] - box[8] * box[11];
    corners[1][1] = box[13] + box[1] * box[3] - box[5] * box[7] - box[9] * box[11];
    corners[1][2] = box[14] + box[2] * box[3] - box[6] * box[7] - box[10] * box[11];

    corners[2][0] = box[12] - box[0] * box[3] + box[4] * box[7] - box[8] * box[11];
    corners[2][1] = box[13] - box[1] * box[3] + box[5] * box[7] - box[9] * box[11];
    corners[2][2] = box[14] - box[2] * box[3] + box[6] * box[7] - box[10] * box[11];

    corners[3][0] = box[12] + box[0] * box[3] + box[4] * box[7] - box[8] * box[11];
    corners[3][1] = box[13] + box[1] * box[3] + box[5] * box[7] - box[9] * box[11];
    corners[3][2] = box[14] + box[2] * box[3] + box[6] * box[7] - box[10] * box[11];

    corners[4][0] = box[12] - box[0] * box[3] - box[4] * box[7] + box[8] * box[11];
    corners[4][1] = box[13] - box[1] * box[3] - box[5] * box[7] + box[9] * box[11];
    corners[4][2] = box[14] - box[2] * box[3] - box[6] * box[7] + box[10] * box[11];

    corners[5][0] = box[12] + box[0] * box[3] - box[4] * box[7] + box[8] * box[11];
    corners[5][1] = box[13] + box[1] * box[3] - box[5] * box[7] + box[9] * box[11];
    corners[5][2] = box[14] + box[2] * box[3] - box[6] * box[7] + box[10] * box[11];

    corners[6][0] = box[12] - box[0] * box[3] + box[4] * box[7] + box[8] * box[11];
    corners[6][1] = box[13] - box[1] * box[3] + box[5] * box[7] + box[9] * box[11];
    corners[6][2] = box[14] - box[2] * box[3] + box[6] * box[7] + box[10] * box[11];

    corners[7][0] = box[12] + box[0] * box[3] + box[4] * box[7] + box[8] * box[11];
    corners[7][1] = box[13] + box[1] * box[3] + box[5] * box[7] + box[9] * box[11];
    corners[7][2] = box[14] + box[2] * box[3] + box[6] * box[7] + box[10] * box[11];
}

static DECOMP_NOINLINE void AddPointToBoundsLB2(float* bounds, const float* pt)
{
    if (bounds[0] > pt[0]) bounds[0] = pt[0];
    if (pt[0] > bounds[3]) bounds[3] = pt[0];
    if (bounds[1] > pt[1]) bounds[1] = pt[1];
    if (pt[1] > bounds[4]) bounds[4] = pt[1];
    if (bounds[2] > pt[2]) bounds[2] = pt[2];
    if (pt[2] > bounds[5]) bounds[5] = pt[2];
}
 
// @decomp va=0x140f592f0 symbol=OrientedBox_GetBounds_140F592F0 status=cleaned name=OrientedBox_GetBounds subsys=particles
extern "C" DECOMP_NOINLINE void OrientedBox_GetBounds_140F592F0(const float box[15], float bounds[6])
{
    bounds[0] = bounds[1] = bounds[2] = 1.e37f;
    bounds[3] = bounds[4] = bounds[5] = -1.e37f;
    float corners[8][3];
    OrientedBox_GetCorners(box, corners);
    AddPointToBoundsLB2(bounds, corners[0]);
    AddPointToBoundsLB2(bounds, corners[1]);
    AddPointToBoundsLB2(bounds, corners[2]);
    AddPointToBoundsLB2(bounds, corners[3]);
    AddPointToBoundsLB2(bounds, corners[4]);
    AddPointToBoundsLB2(bounds, corners[5]);
    AddPointToBoundsLB2(bounds, corners[6]);
    AddPointToBoundsLB2(bounds, corners[7]);
    static_cast<volatile float&>(bounds[0]) -= 0.05f;
    static_cast<volatile float&>(bounds[1]) -= 0.05f;
    static_cast<volatile float&>(bounds[2]) -= 0.05f;
    static_cast<volatile float&>(bounds[3]) += 0.05f;
    static_cast<volatile float&>(bounds[4]) += 0.05f;
    static_cast<volatile float&>(bounds[5]) += 0.05f;
}
} // namespace src_m12

// --- Merged from zqpt_overlay.cpp ---
namespace src_m13 {
// Initializes a BaseAnimatingOverlay entity vtable, layer indices, and collision flags.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* entities;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Layer { byte data[0x30]; };
struct Entity
{
    void* methods;
    byte pad08[0x50];
    short index;
    byte pad5A[0xe0 - 0x5a];
    byte color[4];
    byte padE4[0x328 - 0xe4];
    Collision collision;
    byte pad354[0x11f0 - 0x354];
    int count;
    int reserved;
    Layer layers[9];
    byte pad13A8[0x15b0 - 0x13a8];
    int first;
    byte active, enabled;
    int last;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void* g_Methods_1414DB6E8[];
extern "C" Entity* BaseAnimatingOverlay_Constructor_140CCDB60(Entity*);
extern "C" void InitLayer_140B424B0(Layer*, int, Entity*);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void Flush_140B75090(Collision*);
extern "C" void Release_140B74D70(Collision*);

static FORCEINLINE void MarkChanged(Entity* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->entities + 0x40) + index, 0x200);
}

static FORCEINLINE void Set(Entity* self, byte& dest, byte value)
{
    if (dest != value)
    {
        MarkChanged(self);
        dest = value;
    }
}
}

// @decomp va=0x140b69700 symbol=InitOverlay_140B69700 status=cleaned name=InitOverlay subsys=particles
extern "C" DECOMP_NOINLINE Entity* InitOverlay_140B69700(Entity* self)
{
    BaseAnimatingOverlay_Constructor_140CCDB60(self);
    self->methods = g_Methods_1414DB6E8;
    static_cast<volatile Entity*>(self)->first = -1;
    static_cast<volatile Entity*>(self)->last = -1;
    Set(self, self->active, 0);
    Set(self, self->enabled, 0);
    for (int i = 0; i < self->count; ++i)
    {
        Layer* layers = self->layers;
        int slot = i != -1 ? i : 0;
        MarkChanged(reinterpret_cast<Entity*>(reinterpret_cast<byte*>(layers) - 0x11f8));
        InitLayer_140B424B0(&layers[slot], i, self);
    }
    self->count = 2;
    Set(self, self->color[0], 255);
    Set(self, self->color[1], 255);
    Set(self, self->color[2], 255);
    Set(self, self->color[3], 255);
    SetCollisionFlags_140B72A90(&self->collision, self->collision.flags | 0x4000);
    Flush_140B75090(&self->collision);
    Release_140B74D70(&self->collision);
    return self;
}
} // namespace src_m13

// --- Merged from zqpt_physics.cpp ---
namespace src_m14 {
struct VecZQ { float x, y, z; };

extern "C" void RecomputeTransform_140d00790(u8* self);
extern "C" void RecomputeVelocity_140d00f10(u8* self);
extern "C" void AdjustVelocity_140bf7bf0(u8*, VecZQ*, bool);
extern "C" void SetVelocity_140d01d90(u8*, VecZQ*);
extern "C" float DistanceSquared_140b73a80(u8*, const VecZQ*);
struct ITriggerCheckStub;
extern "C" ITriggerCheckStub* CreatePhysics_140f64230(u8*, const VecZQ*, const VecZQ*);
extern "C" void CBaseEntity_SetTriggerCallback(u8*, ITriggerCheckStub*);
extern "C" void EntBf0_Forward(u8*, void*, void*, void*, float);
extern VecZQ g_ZeroVector_167215060;
extern u8* g_pNetGlobals_14d4ec368;

static __forceinline VecZQ* TransformVector(u8* self, int offset)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<VecZQ*>(self + offset);
}

static __forceinline VecZQ* VelocityVector(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        RecomputeVelocity_140d00f10(self);
    return reinterpret_cast<VecZQ*>(self + 0x3dc);
}

static __forceinline void CopyVector(VecZQ* dst, const VecZQ* src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// @decomp va=0x140b59b30 symbol=CopyAbsAngles status=cleaned name=sub_140b59b30 subsys=particles
extern "C" DECOMP_NOINLINE VecZQ* CopyAbsAngles(u8* self, VecZQ* out)
{
    VecZQ temp = *TransformVector(self, 0x45c);
    *out = temp;
    return out;
}

// @decomp va=0x140b72cd0 symbol=OwnerAbsOrigin status=cleaned name=sub_140b72cd0 subsys=particles
extern "C" DECOMP_NOINLINE VecZQ* OwnerAbsOrigin(u8* self)
{
    return TransformVector(*reinterpret_cast<u8**>(self + 8), 0x450);
}

// @decomp va=0x140bf7f30 symbol=UpdateAbsVelocity status=cleaned name=sub_140bf7f30 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateAbsVelocity(u8* self)
{
    VecZQ velocity = *VelocityVector(self);
    AdjustVelocity_140bf7bf0(self, &velocity, true);
    SetVelocity_140d01d90(self, &velocity);
}

// @decomp va=0x140f7fe10 symbol=CopyOwnerVelocity status=cleaned name=sub_140f7fe10 subsys=particles
extern "C" DECOMP_NOINLINE void CopyOwnerVelocity(u8* self, VecZQ* out)
{
    CopyVector(out, VelocityVector(*reinterpret_cast<u8**>(self + 0x1c0)));
}

// @decomp va=0x140b68cc0 symbol=ReadPhysicsVelocity status=cleaned name=sub_140b68cc0 subsys=particles
extern "C" DECOMP_NOINLINE void ReadPhysicsVelocity(u8* self, VecZQ* linear, VecZQ* angular)
{
    void* physics = *reinterpret_cast<void**>(self + 0x3b8);
    if (physics)
    {
        typedef void (*ReadFn)(void*, VecZQ*, VecZQ*);
        return (*reinterpret_cast<ReadFn**>(physics))[0x148 / 8](physics, linear, angular);
    }
    if (linear)
        CopyVector(linear, VelocityVector(self));
    if (angular)
        angular->z = angular->y = angular->x = 0.0f;
}

// @decomp va=0x140be4d00 symbol=WithinEntityRange status=cleaned name=sub_140be4d00 subsys=particles
extern "C" DECOMP_NOINLINE bool WithinEntityRange(u8* self, u8* other, float distance, const VecZQ* point)
{
    float limit = distance * distance;
    if (DistanceSquared_140b73a80(other + 0x328, point) > limit &&
        DistanceSquared_140b73a80(other + 0x328, TransformVector(self, 0x450)) > limit)
        return false;
    return true;
}

// @decomp va=0x140b5db50 symbol=CreateEntityPhysics status=cleaned name=sub_140b5db50 subsys=particles
extern "C" DECOMP_NOINLINE void* CreateEntityPhysics(u8* self)
{
    if (*reinterpret_cast<short*>(self + 0x58) != -1 && !(self[0x230] & 1))
    {
        typedef void (*InitFn)(u8*);
        (*reinterpret_cast<InitFn**>(self))[0x570 / 8](self);
        ITriggerCheckStub* physics = CreatePhysics_140f64230(self, TransformVector(self, 0x450), TransformVector(self, 0x45c));
        if (physics)
            CBaseEntity_SetTriggerCallback(self, physics);
    }
    return *reinterpret_cast<void**>(self + 0x3b8);
}

// @decomp va=0x140bf09d0 symbol=ForwardEntityMotion status=cleaned name=sub_140bf09d0 subsys=particles
extern "C" DECOMP_NOINLINE void ForwardEntityMotion(u8* self)
{
    EntBf0_Forward(self, TransformVector(self, 0x450), VelocityVector(self), &g_ZeroVector_167215060,
                   *reinterpret_cast<float*>(g_pNetGlobals_14d4ec368 + 0x30));
}

// @decomp va=0x140b4a6f0 symbol=ResetEntityHeight status=cleaned name=sub_140b4a6f0 subsys=particles
extern "C" DECOMP_NOINLINE void ResetEntityHeight(u8* self)
{
    u32 flags = *reinterpret_cast<u32*>(self + 0x230);
    float* delta = reinterpret_cast<float*>(self + 0xcd0);
    delta[2] = delta[1] = delta[0] = 0.0f;
    if (static_cast<u8>(flags >> 11) & 1)
        RecomputeTransform_140d00790(self);
    delta[3] = *reinterpret_cast<float*>(self + 0x458);
    if (*reinterpret_cast<volatile float*>(self + 0xce0) != 0.0f)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
        {
            u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
            _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + index, 0x200);
        }
        delta[4] = 0.0f;
    }
}
} // namespace src_m14

// --- Merged from zqpt_timedkey.cpp ---
namespace src_m15 {
// Particles: updates the key on a timed particle object.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 8;
    u32 crc = ~u32(0);
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return ~crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return ~crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}


namespace
{
struct TimedObject
{
    void (**methods)(TimedObject*, u8*);
    int reserved;
    u8 active;
    byte pad[3];
    float delay;
    byte pad14[12];
    u64 key;
};
}

// @decomp va=0x140bf9060 symbol=SetTimedKey_140BF9060 status=cleaned name=SetTimedKey subsys=particles
extern "C" DECOMP_NOINLINE void SetTimedKey_140BF9060(TimedObject* self, u64 key)
{
    self->key = key;
    self = reinterpret_cast<TimedObject*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if (self->active)
    {
        self->methods[0](self, &self->active);
        self->active = 0;
    }
    self->delay = float((HashKey(&key) % 60) * 0.2 / 60.0);
}
} // namespace src_m15

// --- Merged from zqsparticles_decoy_think.cpp ---
namespace src_m16 {
namespace
{
struct Model { void* reserved; void* data; };
struct Entity
{
    byte pad00[0x40];
    byte base[0x18];
    short index;
    byte pad5A[0xde - 0x5a];
    short modelIndex;
    byte padE0[0x620 - 0xe0];
    unsigned owner;
    byte pad624[0xfd8 - 0x624];
    Model* model;
    byte padFE0[0x11f0 - 0xfe0];
    int state;
    unsigned flags;
    float lastUpdate;
    byte pad11FC[0x18];
    float dissolveTime, endTime, nextPosition;
    int player;
    byte pad1224[0x1c];
    float nextEffect, interval;
    byte pad1248[0x10];
    float rate, nextUpdate;
};
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* data;
};
struct Vector { float x, y, z; Vector() : x(0), y(0), z(0) {} };
struct Slot { Entity* entity; unsigned serial; byte reserved[36]; };
struct Callback { unsigned tag; };
struct ScriptArg
{
    union { void* object; int value; };
    int length;
    union { int type; struct { short flags; short kind; }; };
};
struct VM
{
    byte reserved[0x60];
    byte* shared;
};
struct ScriptVM { void* methods; VM* vm; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Slot g_Slots_14241F1A8[];
extern "C" ScriptVM* g_VM_14D4EA680;
extern "C" Callback* FindCallback_141055900(ScriptVM*, const char*, const char*, int);
extern "C" void* ScriptHandle_140B5EB70(Entity*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, Callback*, ScriptArg*, int, ScriptArg*, void*);
extern "C" void Unlink_140B34440(void*, Callback*);
extern "C" void Free_14117FCF0(void*, int);
struct ModelInfo { Model* (**methods)(ModelInfo*, int); };
struct Stream { float (**methods)(Stream*, float, float); };
struct Player { byte pad[24]; Vector position; byte end[4]; };
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" Stream g_Random_14241D000;
extern "C" Player* g_Players_14D4ECC58;
extern "C" void LoadModel_140B4F170(Entity*);
extern "C" void DissolveDecoy_140BD9F10(Entity*);
extern "C" void Remove_140E37010(void*);
extern "C" void Advance_140CC8F20(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, void*);
extern "C" const Vector& GetOrigin_140B38600(Entity*);
extern "C" void UpdateMovement_140BDC030(Entity*);
extern "C" void UpdatePlayback_140BDA970(Entity*);
extern "C" void BeginEffect_140D09B10(Entity*, float, float, float);
extern "C" void EndEffect_140D09FB0(Entity*, float, float);
extern "C" void Update_140B5E900(Entity*, int);

#pragma float_control(precise, off, push)
static FORCEINLINE float Scale(Entity* self)
{
    return g_Random_14241D000.methods[2](&g_Random_14241D000, 0.25f, 1.0f) * (1.0f / self->rate);
}
#pragma float_control(pop)

static FORCEINLINE void MarkChanged(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->data + 0x40) + self->index, 0x200);
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    Slot& slot = g_Slots_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE void Notify(Entity* self, const char* name, int state)
{
    Callback* callback = FindCallback_141055900(g_VM_14D4EA680, name, "void functionref( entity, int )", 0);
    if (callback)
    {
        ScriptArg result;
        result.flags = 0;
        result.kind = 0;
        result.object = nullptr;
        ScriptArg args[2];
        args[0].object = ScriptHandle_140B5EB70(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = nullptr;
        args[1].flags = 0;
        args[1].kind = 5;
        args[1].value = state;
        InvokeCallback_141055BF0(g_VM_14D4EA680, callback, args, 2, &result, nullptr);
        if (callback->tag & 0x8000000)
            Unlink_140B34440(g_VM_14D4EA680->vm->shared + 0x4050, callback);
        Free_14117FCF0(callback, 16);
    }
}
}

// @decomp va=0x140bda560 symbol=DecoyThink_140BDA560 status=cleaned name=DecoyThink subsys=particles
extern "C" DECOMP_NOINLINE void DecoyThink_140BDA560(Entity* self)
{
    int index = self->modelIndex;
    if (!self->model && g_Models_14D4EC360->methods[1](g_Models_14D4EC360, index))
        LoadModel_140B4F170(self);
    if (!self->model || !self->model->data)
        return;
    if (self->owner == ~0u || !Resolve(self->owner))
        DissolveDecoy_140BD9F10(self);
    if (self->dissolveTime > 0 && g_Globals_14D4EC368->time > self->dissolveTime)
        DissolveDecoy_140BD9F10(self);
    if (self->endTime > 0 && g_Globals_14D4EC368->time > self->endTime)
    {
        Notify(self, "CodeCallback_PlayerDecoyRemove", self->state);
        Remove_140E37010(self->base);
        return;
    }
    if (self->state == 5)
    {
        Advance_140CC8F20(self);
        SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
        return;
    }
    Globals* globals = g_Globals_14D4EC368;
    if (self->rate > 0 && globals->time >= self->nextUpdate)
    {
        float delta = Scale(self);
        globals = g_Globals_14D4EC368;
        const float& now = globals->time;
        if (self->lastUpdate != now)
        {
            MarkChanged(self);
            globals = g_Globals_14D4EC368;
            self->lastUpdate = now;
        }
        self->nextUpdate = self->lastUpdate + delta;
    }
    if (self->player > 0 && globals->time > self->nextPosition)
    {
        // The executable uses the low lane of this shared timing constant.
        static const float interval = 0.2f;
        float next = _mm_cvtss_f32(_mm_add_ss(_mm_set1_ps(globals->time), _mm_set_ps(0.23f, 0.2171875f, 0.215f, interval)));
        _WriteBarrier();
        Player* players = g_Players_14D4ECC58;
        self->nextPosition = next;
        Player* player = !players ? nullptr : &players[size_t(self->player) + 71];
        const Vector& pos = GetOrigin_140B38600(self);
        player->position.x = pos.x;
        player->position.y = pos.y;
        player->position.z = pos.z;
    }
    if ((byte(self->flags >> 10) & 1))
        UpdateMovement_140BDC030(self);
    else
        UpdatePlayback_140BDA970(self);

    if (self->nextEffect > 0 && g_Globals_14D4EC368->time >= self->nextEffect && self->state != 14)
    {
        float offset = g_Random_14241D000.methods[2](&g_Random_14241D000, 0.0f, 0.5f);
        BeginEffect_140D09B10(self, 0.1f, 0.25f, 0.1f);
        EndEffect_140D09FB0(self, offset, 0.35f);
        self->nextEffect = g_Globals_14D4EC368->time + (1.0f - offset) * self->interval;
    }
    Update_140B5E900(self, 0);
    Advance_140CC8F20(self);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
}
} // namespace src_m16

// --- Merged from zqsparticles_evaluate_breakpoint.cpp ---
namespace src_m17 {
namespace
{
struct Debugger;
struct Reference
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Reference*);
    }* methods;
    unsigned count;
};
struct Value
{
    int type;
    unsigned reserved;
    union
    {
        Reference* ref;
        float decimal;
        int integer;
    };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
    byte pad68[0x10];
    unsigned top;
    byte pad7c[0xc];
    Value* stack;
    byte pad90[0x50];
    Value root;
};
extern "C" const char g_Evaluate_1414D5C58[];
extern "C" const char g_Signature_1414D5C70[];
extern "C" void Begin_140B25360(Debugger*, VM*, Value*);
extern "C" void End_140B25430(Debugger*, VM*, Value*);
extern "C" bool Find_140B24F50(Debugger*, const char*, Value*, const char*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void RemoveRef_140B34440(byte*, Value*);
extern "C" int Call_141065280(VM*, int, int, int);

static FORCEINLINE void Release(Reference* ref)
{
    if (--ref->count == 0)
        ref->methods->Release(ref);
}

static FORCEINLINE void Push(VM* vm, const Value& value)
{
    unsigned top = vm->top;
    unsigned index;
    _addcarry_u32(0, top, 0, &index);
    Value& slot = vm->stack[index];
    vm->top = top + 1;
    if (value.type & 0x8000000)
        ++value.ref->count;
    if (slot.type & 0x8000000)
    {
        auto* ref = slot.ref;
        slot = value;
        Release(ref);
    }
    else
        slot = value;
}

static FORCEINLINE void PushClosure(VM* vm, const Value& value, int referenced, Reference* oldRef)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    unsigned index;
    _addcarry_u32(0, top, 0, &index);
    Value& slot = vm->stack[index];
    if (referenced)
        ++oldRef->count;
    if (slot.type & 0x8000000)
    {
        auto* ref = slot.ref;
        slot = value;
        Release(ref);
    }
    else
        slot = value;
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(top)))];
    int type = slot.type;
    slot.type = 0x1000001;
    slot.reserved = 0;
    type &= 0x8000000;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
    {
        auto* ref = slot.ref;
        slot.ref = nullptr;
        Release(ref);
    }
    else
        slot.ref = nullptr;
}
}

// @decomp va=0x140b259d0 symbol=EvaluateBreakpointCondition_140B259D0 status=cleaned name=SQDbgServer::EvaluateBreakpointCondition subsys=particles
extern "C" DECOMP_NOINLINE bool EvaluateBreakpointCondition_140B259D0(Debugger* debugger, VM* vm, const char* condition)
{
    Value previous;
    Begin_140B25360(debugger, vm, &previous);
    Value closure;
    if (!Find_140B24F50(debugger, g_Evaluate_1414D5C58, &closure, g_Signature_1414D5C70))
    {
        End_140B25430(debugger, vm, &previous);
        return false;
    }

    Push(vm, vm->root);
    int referenced = closure.type & 0x8000000;
    Reference* ref = closure.ref;
    if (referenced)
        ++ref->count;
    PushClosure(vm, closure, referenced, ref);
    if (referenced)
        Release(ref);
    Push(vm, vm->root);
    PushString_141061A50(vm, condition, -1);
    if (referenced)
        RemoveRef_140B34440(vm->shared + 0x4050, &closure);
    if (Call_141065280(vm, 2, 1, 1) >= 0)
    {
        closure = vm->stack[vm->top - 1];
        for (size_t remaining = 3; remaining; --remaining)
            Pop(vm);
        End_140B25430(debugger, vm, &previous);
        switch (closure.type)
        {
        case 0x1000001:
            return false;
        case 0x1000008:
        case 0x5000002:
            return closure.integer != 0;
        case 0x5000004:
            return closure.decimal != 0.0f;
        default:
            return true;
        }
    }
    End_140B25430(debugger, vm, &previous);
    Pop(vm);
    return false;
}
} // namespace src_m17
