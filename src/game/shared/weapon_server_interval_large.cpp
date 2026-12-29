// @decomp-flags /fp:precise
// Source Engine: Checks whether a server weapon timing interval has elapsed.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace ServerWeaponTime
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x14];
    float curTime;
    u8 reserved4[0x14];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

extern "C" bool IsReady_140BF45D0(u8*);

static FORCEINLINE float& TimeAt(u8* object, size_t offset)
{
    return *reinterpret_cast<float*>(object + offset);
}
}
using namespace ServerWeaponTime;

// @decomp va=0x140fa4ad0 symbol=CheckServerWeaponInterval_140FA4AD0 status=cleaned name=CheckServerWeaponInterval subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckServerWeaponInterval_140FA4AD0(u8* self)
{
    if (!IsReady_140BF45D0(self))
        return false;
    if (!self[0x499] && g_entityList->curTime >= TimeAt(self, 0x15b4) && g_entityList->curTime <= TimeAt(self, 0x15b8))
        return false;
    float deadline = TimeAt(self, 0x6f34);
    if (deadline > 0.0f)
    {
        if (g_entityList->time > deadline)
            return false;
    }
    else if (self[0x6ecc] && g_entityList->time - TimeAt(self, 0x6f30) > TimeAt(self, 0x6f40))
        Set(self, 0x6f34, g_entityList->time + 0.1f);
    return true;
}
