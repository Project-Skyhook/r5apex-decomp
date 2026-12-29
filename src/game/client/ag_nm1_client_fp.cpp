// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Client entity health fraction helper.
#include "tier0/platform.h"

namespace AgNm1ClientFp
{
struct HealthEnt
{
    u8 m_pad00[0x3E0];
    s32 m_iHealth;    // +0x3E0
    u8 m_pad3E4[0x12C];
    s32 m_iMaxHealth; // +0x510
};
} // namespace AgNm1ClientFp

extern "C" void Warning_1408DDB70(const char* fmt, ...);

// @decomp va=0x1408cb500 symbol=Ent_GetHealthFrac_1408CB500 status=cleaned name=sub_1408cb500 subsys=client_entities
extern "C" DECOMP_NOINLINE float Ent_GetHealthFrac_1408CB500(const AgNm1ClientFp::HealthEnt* ent)
{
    if (!ent)
    {
        Warning_1408DDB70("GetHealthFrac: invalid ent\n");
        return 0.0f;
    }
    float maxHp = static_cast<float>(ent->m_iMaxHealth);
    if (0.0f >= maxHp)
        return 1.0f;
    return static_cast<float>(ent->m_iHealth) / maxHp;
}
