// @decomp-ltcg
// @decomp-flags /fp:precise
// Missile position evaluation virtuals (LTCG, IPRA rdx preservation).
#include "tier0/platform.h"

namespace AgNm1WeaponsLtcg
{
struct Vec3
{
    float x, y, z;
};

struct ClientMissile
{
    u8 pad0[0x24d0];
    float m_spawnTime; // +0x24d0
    u8 pad1[0x3ba];
    u8 m_bUseCustom;   // +0x288e
};

struct ServerMissile
{
    u8 pad0[0x23c8];
    float m_f23c8; // +0x23c8
    u8 pad1[0x126];
    u8 m_b24f2;    // +0x24f2
};
} // namespace AgNm1WeaponsLtcg

extern "C" void Missile_EvalDefaultPos_1409E5330(AgNm1WeaponsLtcg::ClientMissile* self, void* out, float t);
extern "C" void Missile_EvalDefaultPos_140FABBE0(AgNm1WeaponsLtcg::ServerMissile* self, AgNm1WeaponsLtcg::Vec3* out);

static volatile uintptr_t g_nm1_weapon_ipra_sink;

// Callee 0x140a07980 preserves rdx across the call under LTCG.
static DECOMP_NOINLINE void Missile_EvalCustomPos_140A07980(AgNm1WeaponsLtcg::ClientMissile* self, void* out, float t)
{
    g_nm1_weapon_ipra_sink = reinterpret_cast<uintptr_t>(self) ^ reinterpret_cast<uintptr_t>(out) ^ static_cast<uintptr_t>(t);
}

// Callee 0x140fcb4d0 preserves rdx across the call under LTCG.
static DECOMP_NOINLINE void Missile_EvalCustomPos_140FCB4D0(AgNm1WeaponsLtcg::ServerMissile* self, AgNm1WeaponsLtcg::Vec3* out, float t)
{
    g_nm1_weapon_ipra_sink = reinterpret_cast<uintptr_t>(self) ^ reinterpret_cast<uintptr_t>(out) ^ static_cast<uintptr_t>(t);
}

// @decomp va=0x140a05ed0 symbol=C_Missile_EvalPosition_140A05ED0 status=cleaned name=C_Missile::vfunc_266 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_EvalPosition_140A05ED0(
    AgNm1WeaponsLtcg::ClientMissile* self, void* outPos, float time)
{
    if (self->m_bUseCustom)
    {
        Missile_EvalCustomPos_140A07980(self, outPos, time - self->m_spawnTime);
        return outPos;
    }
    Missile_EvalDefaultPos_1409E5330(self, outPos, time);
    return outPos;
}

// @decomp va=0x140fc9ba0 symbol=CMissile_vfunc_311_140FC9BA0 status=cleaned name=CMissile::vfunc_311 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE AgNm1WeaponsLtcg::Vec3* CMissile_vfunc_311_140FC9BA0(
    AgNm1WeaponsLtcg::ServerMissile* self, AgNm1WeaponsLtcg::Vec3* out, float t)
{
    if (self->m_b24f2)
    {
        Missile_EvalCustomPos_140FCB4D0(self, out, t - self->m_f23c8);
        return out;
    }
    Missile_EvalDefaultPos_140FABBE0(self, out);
    return out;
}
