// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ClientGlobals
{
    uint8_t pad_0000[0x10];
    int32_t tickcount; // 0x10
    uint8_t pad_0014[0x14];
    float curtime;     // 0x28
};

struct Weapon
{
    uint8_t pad_0000[0xf2c];
    int32_t m_iF2C;       // 0xf2c
    uint8_t pad_0f30[0x3d8];
    float m_f1308;        // 0x1308
    uint8_t pad_130c[0x34];
    float m_f1340;        // 0x1340
    int32_t m_state1344;  // 0x1344
    uint8_t pad_1348[0x5e];
    uint8_t m_b13a6;      // 0x13a6
    uint8_t m_b13a7;      // 0x13a7
    uint8_t pad_13a8[0x54];
    int32_t m_i13fc;      // 0x13fc
    int32_t m_i1400;      // 0x1400
    uint8_t pad_1404[0x23d];
    uint8_t m_b1641;      // 0x1641
    uint8_t pad_1642[0x3af];
    uint8_t m_b19f1;      // 0x19f1
    uint8_t pad_19f2[0x32];
    float m_f1a24;        // 0x1a24
    uint8_t pad_1a28[0x2f4];
    uint8_t m_b1d1c;      // 0x1d1c
    uint8_t pad_1d1d[0xca3];
    int32_t m_mode29c0;   // 0x29c0
};

struct WeaponOwner
{
    uint8_t pad_0000[0x25e4];
    uint32_t m_flags25e4; // 0x25e4
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" bool Sub_140A56270(void* wep, void* owner, int32_t a, bool b, bool c);
extern "C" float Sub_140865D90(void* owner);
extern "C" void Sub_140A58440(void* wep, int32_t act);
extern "C" float Sub_140A4C820(void* wep, int32_t id);
extern "C" void Sub_140A43910(void* wep, int32_t state);

static DECOMP_NOINLINE float EffectiveTime_140A3E670(const u8* weapon)
{
    ClientGlobals* globals = g_ClientGlobals_14171F448;
    if ((*reinterpret_cast<const int*>(weapon + 0x18a4) > 0 ||
         (!*reinterpret_cast<const int*>(weapon + 0x27e0) && !weapon[0x19f1])) &&
        *reinterpret_cast<const int*>(weapon + 0x2a4c) > 0)
        return *reinterpret_cast<const float*>(weapon + 0x1310);
    return globals->curtime;
}
}

// @decomp va=0x140a3e2b0 size=288 symbol=TryStartReload_140A3E2B0 status=cleaned name=TryStartReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryStartReload_140A3E2B0(Weapon* self, WeaponOwner* owner)
{
    if (!self->m_b19f1)
        return false;
    int32_t st = self->m_state1344;
    if (st == 0xd)
        return false;
    if (st == 0xa)
    {
        float now = g_ClientGlobals_14171F448->curtime;
        if (!(now >= self->m_f1308))
            return false;
    }
    if (self->m_i13fc > 0)
        return false;
    if (!self->m_b13a6)
        return false;
    bool flag = self->m_b1641 && self->m_mode29c0 == 0;
    if (!Sub_140A56270(self, owner, 0, flag, false))
    {
        if (self->m_b13a7)
            return false;
        if (self->m_b1d1c)
        {
            if (Sub_140865D90(owner) > self->m_f1a24)
                return true;
            uint32_t mask = (self->m_mode29c0 == 1) ? 0x30000u : 1u;
            if (owner->m_flags25e4 & mask)
                return true;
        }
        Sub_140A58440(self, self->m_i1400 + 0x219);
        float t = Sub_140A4C820(self, self->m_iF2C) + EffectiveTime_140A3E670(reinterpret_cast<const u8*>(self));
        self->m_f1308 = t;
        self->m_f1340 = t;
        Sub_140A43910(self, 0xd);
    }
    return true;
}
