#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerView
{
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Player;
struct Methods
{
    void* data[6];
    Player* (*entity)(Player*);
    void* pad[(0x648 - 0x38)/8];
    Vector* (*angles)(Player*, Vector*);
};
struct Player
{
    Methods* methods;
    byte data[0x118-8];
    u32 parent;
    byte pad[0x134c-0x11c];
    float pitch, yaw;
    byte more[0x2188-0x1354];
    Vector view;
    byte rest[0x2628-0x2194];
    u32 observer;
};
struct Slot { Player* entity; u32 serial; byte pad[20]; };
struct EntityInfo { void* reserved; Player* entity; byte data[16]; };
struct Engine;
struct EngineMethods { void* data[0x130/8]; int (*localIndex)(Engine*, int); };
struct Engine { EngineMethods* methods; };
extern "C" Slot g_Slots_141F33F58[];
extern "C" EntityInfo g_List_141F33F50[];
extern "C" Vector g_ZeroAngles_167215070;
extern "C" Engine* g_Engine_14D415040;
extern "C" Vector* Transform_14086B530(Player*, Vector*, const Vector&);

template<bool Parent>
static FORCEINLINE Player* Resolve(u32 handle)
{
    u32 keyIndex = u16(handle);
    u32 keySerial = handle >> 16;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[Parent ? _mm_cvtsi128_si32(_mm_cvtsi32_si128(keyIndex)) : (handle & 0xffff)];
    return slot.serial == keySerial ? slot.entity : nullptr;
}

static FORCEINLINE Player* LocalPlayer()
{
    int index = g_Engine_14D415040->methods->localIndex(g_Engine_14D415040, 0);
    if (!index)
        return nullptr;
    s64 slot;
    if (index <= -2)
        slot = 0x3ffe - index;
    else if (index < 0)
        return nullptr;
    else
        slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));
    s64 scaled = slot * sizeof(EntityInfo);
    auto* table = g_List_141F33F50;
    Player* player = reinterpret_cast<EntityInfo*>(_mm_cvtsi128_si64(
        _mm_cvtsi64_si128(scaled + reinterpret_cast<u64>(table))))->entity;
    return player ? player->methods->entity(player) : nullptr;
}

// @decomp va=0x140856c10 symbol=PlayerViewAngles_140856C10 status=cleaned name=PlayerViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* PlayerViewAngles_140856C10(Player* player, Vector* __restrict result)
{
    *result = g_ZeroAngles_167215070;
    Player* parent = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(
        reinterpret_cast<u64>(Resolve<true>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->parent)))))));
    Player* observer = Resolve<false>(player->observer);
    Vector temp;
    if (parent && parent != observer)
    {
        result->Set(*Transform_14086B530(player, &temp, player->view));
        return result;
    }
    Player* local = LocalPlayer();
    if (local && local != player)
    {
        result->Set(*local->methods->angles(local, &temp));
        return result;
    }
    if (observer)
    {
        result->x = observer->pitch;
        result->y = observer->yaw;
        result->z = 0.f;
        return result;
    }
    Transform_14086B530(player, &temp, player->view);
    result->Set(temp);
    return result;
}
}
