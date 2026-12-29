#include "tier0/platform.h"


// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct ClientEntity
{
    byte reserved[0x3e0];
    int health;
    byte reserved3E4[0x510 - 0x3e4];
    int maxHealth;
};
}

// @decomp va=0x140617b20 symbol=GetHealthFraction_140617B20 status=matched name=sub_140617b20 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetHealthFraction_140617B20(const ClientEntity* entity)
{
    if (!entity->maxHealth)
        return 1.0f;
    const float fraction = static_cast<float>(entity->health) / static_cast<float>(entity->maxHealth);
    if (fraction < 0.0f)
        return 0.0f;
    return 1.0f < fraction ? 1.0f : fraction;
}

