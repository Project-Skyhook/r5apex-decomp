// @decomp-ltcg
// Particle entity distance check helper.
#include "tier0/platform.h"

namespace AgW4mPartDist
{
struct Vec3
{
    f32 x, y, z;
};

struct EngineVtbl
{
    u8 pad00[0x3d0];
    bool (*IsPlayingDemo)(void* self);
};

struct Engine
{
    EngineVtbl* vtbl;
};

struct Ent
{
    u8 pad00[0x308];
    u8 m_b308;
    u8 pad309[0x14f3];
    s32 m_n17fc;
    u8 pad1800[0x4708];
    u8* m_p5f08;
    u8 pad5f10[0x8a8];
    u8 m_b67b8;
};

extern "C" Engine* g_pEngine_14D4EC388;
extern "C" u32 g_nOffset_1423880E0;
extern "C" bool Ent_Check_140BF5530(Ent* self);
extern "C" void Ent_GetVecA_140BE1970(Ent* self, Vec3* out, bool flag);
extern "C" void Ent_GetVecB_140BE0A20(Ent* self, Vec3* out);

static DECOMP_NOINLINE s32 Ent_CheckDist_140BE6870(Ent* self, const Vec3* a, const Vec3* b, f32 dist, bool)
{
    volatile u64 sink = reinterpret_cast<u64>(self) ^ reinterpret_cast<u64>(a) ^ reinterpret_cast<u64>(b) ^ static_cast<u32>(dist);
    return static_cast<s32>(sink);
}
} // namespace AgW4mPartDist

using namespace AgW4mPartDist;

// @decomp va=0x140be79d0 symbol=ParticleEnt_CheckDist_140BE79D0 status=cleaned name=sub_140be79d0 subsys=particles
extern "C" DECOMP_NOINLINE s32 ParticleEnt_CheckDist_140BE79D0(Ent* self)
{
    if (g_pEngine_14D4EC388->vtbl->IsPlayingDemo(g_pEngine_14D4EC388))
        return 0;
    if (self->m_b308 == 12)
        return 0;
    if (self->m_n17fc && !Ent_Check_140BF5530(self))
        return 0;
    if (self->m_b67b8)
        return 0;
    s32 st = *reinterpret_cast<s32*>(self->m_p5f08 + g_nOffset_1423880E0);
    f32 dist = 0.0f;
    if (st == 0 || st == 2 || st == 4)
        dist = 210.0f;
    else if (st == 1 || st == 3)
        dist = 450.0f;
    if (dist == 0.0f)
        return 0;
    Vec3 a, b;
    Ent_GetVecA_140BE1970(self, &a, true);
    Ent_GetVecB_140BE0A20(self, &b);
    return Ent_CheckDist_140BE6870(self, &a, &b, dist, false);
}
