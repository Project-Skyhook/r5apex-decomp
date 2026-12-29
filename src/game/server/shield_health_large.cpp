// Server CBaseEntity shield health setter.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, const T& value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}

extern "C" u8* g_World_14D4ECEF8;
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x140d0c0c0 symbol=BaseEntity_SetShieldHealth_140D0C0C0 status=cleaned name=BaseEntity_SetShieldHealth subsys=server_and_world
extern "C" DECOMP_NOINLINE void BaseEntity_SetShieldHealth_140D0C0C0(u8* self, int health)
{
    const int& limit = *reinterpret_cast<int*>(self + 0xabc);
    if (health > limit)
    {
        _ReadBarrier();
        Warning_1408DDB70("Maximum shield health allowed is %d; trying to set shield health %d", limit, health);
        Set(self, 0xab8, limit);
    }
    else if (health < 0)
        Warning_1408DDB70("Negative shield health (%d) is not allowed", health);
    else if (self == g_World_14D4ECEF8)
        Warning_1408DDB70("Can't set the shield health of the world.");
    else
        Set(self, 0xab8, health);
}
