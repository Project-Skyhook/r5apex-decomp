// Server CServerGameDLL update triplet handler.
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
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}

extern "C" int g_Count_165C56478;
extern "C" u8** g_Entities_165C56460;

// @decomp va=0x140d575e0 symbol=ServerGameDLL_UpdateTriplet_140D575E0 status=cleaned name=CServerGameDLL::UpdateTriplet subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerGameDLL_UpdateTriplet_140D575E0(void*, int index, int x, int y, int z)
{
    if (index < 0 || index >= g_Count_165C56478)
        return;
    u8* entity = g_Entities_165C56460[index];
    if (!entity)
        return;
    Set(entity, 0xc78, x);
    Set(entity, 0xc7c, y);
    Set(entity, 0xc80, z);
}
