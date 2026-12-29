// Server AI weapon LOS condition.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <string.h>
#include <intrin.h>

namespace
{
static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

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

struct Vector { float x, y, z; };
struct Surface { void* name; int props, flags; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad2[12];
    Surface surface;
    int contents;
    byte pad3[0x180 - 0x54];
};
struct Weapon
{
    byte pad[0x2eb * 12];
    Vector spread[8];
};
struct NPC
{
    struct Methods
    {
        void* slots[94];
        bool (*IsTitan)(NPC*);
        void* pad[127 - 95];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[466 - 128];
        bool (*PlayerInSpread)(NPC*, Vector*, Vector*, float, float, bool);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x594 - 0x45c];
    int team;
    byte pad4[0x1674 - 0x598];
    int proficiency;
    byte pad5[0x5a38 - 0x1678];
    unsigned conditions;
    byte pad6[0x5bf8 - 0x5a3c];
    unsigned capabilities;
    byte pad7[0x5dd0 - 0x5bfc];
    void* squad;
};
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" NPC** g_NPCs_1657894A8;
extern "C" int g_Count_1657894C0;
extern "C" Weapon* GetActiveWeapon_140B54880(NPC*);
extern "C" bool WeaponLOS_140FFF370(Weapon*, Vector*, Vector*, bool, bool, Trace*, Vector*);
extern "C" float GetSpreadScale_140EA2B60(NPC*);
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" bool EntityInSpread_140E87730(NPC*, NPC*, Vector*, Vector*, Vector*, float, float);
extern "C" bool SquadInSpread_140EDD390(NPC*, Vector*, Vector*, float, float);
}

// @decomp va=0x140e93a70 symbol=WeaponLOSCondition_140E93A70 status=cleaned name=WeaponLOSCondition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool WeaponLOSCondition_140E93A70(NPC* npc, Vector* start, Vector* target, bool trace, bool setConditions, Trace* result)
{
    memset(result, 0, sizeof(*result));
    result->surface = g_DefaultSurface_14131BA60;
    result->fraction = 1.0f;
    result->contents = 0;
    Vector shoot = *start;
    Weapon* weapon = GetActiveWeapon_140B54880(npc);
    bool clear = weapon ? WeaponLOS_140FFF370(weapon, start, target, trace, setConditions, result, &shoot) : false;
    if (npc->capabilities & 0x180000)
    {
        float cone = 0.9063078165f;
        if (weapon)
        {
            float base = weapon->spread[npc->proficiency].x;
            float spread = GetSpreadScale_140EA2B60(npc) * base;
            if (spread > 15.0f)
                cone = _mm_cvtss_f32(FastSinCos((spread * 0.5f) * 0.017453292519943295f));
            else
                cone = 0.9659258127f;
        }
        if ((npc->capabilities & 0x80000) && npc->methods->PlayerInSpread(npc, &shoot, target, cone, 96, true))
        {
            if (setConditions)
                npc->conditions |= 0x4000;
            clear = false;
        }
        else if (clear && (npc->capabilities & 0x100000))
        {
            bool blocked = false;
            if (npc->methods->IsTitan(npc))
            {
                int count = g_Count_1657894C0;
                NPC** list = count > 0 ? g_NPCs_1657894A8 : nullptr;
                int team = npc->team;
                for (int i = 0; i < count; ++i)
                {
                    NPC* other = list[i];
                    if (team != other->team || other == npc || !other->methods->IsTitan(other))
                        continue;
                    if (static_cast<byte>(other->flags >> 11) & 1)
                        CalcAbsolutePosition_140D00790(other);
                    if (EntityInSpread_140E87730(npc, other, &shoot, target, &other->origin, cone, 36))
                    {
                        blocked = true;
                        break;
                    }
                }
            }
            else if (npc->squad && npc->methods->GetEnemy(npc) && npc->squad &&
                     SquadInSpread_140EDD390(npc, &shoot, target, cone, 36))
                blocked = true;
            if (blocked)
            {
                npc->conditions |= 0x2000;
                clear = false;
            }
        }
    }
    return clear;
}
