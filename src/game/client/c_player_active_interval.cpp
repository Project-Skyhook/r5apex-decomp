// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{
struct Player
{
    byte reserved[0x730];
    bool inactive;
    byte gap[0x1790 - 0x731];
    float start, end;
};
struct Slot
{
    Player* player;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_Slots_141F33F58[];
extern "C" u32 g_PlayerHandle_14172E9CC;
extern "C" u16 g_PlayerSerial_14172E9CE;
struct Globals { byte reserved[0x28]; float time; };
struct Interface
{
    struct Methods
    {
        void* reserved[15];
        bool (*IsActive)(Interface*, int);
    }* methods;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" Interface* g_Interface_14D412780;
}

// @decomp va=0x140766a60 symbol=IsPlayerInInterval_140766A60 status=cleaned name=IsPlayerInInterval subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsPlayerInInterval_140766A60()
{
    const u32 handle = g_PlayerHandle_14172E9CC;
    if (handle == ~0u)
        return false;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    if (slot.serial != g_PlayerSerial_14172E9CE)
        return false;
    Player* player = slot.player;
    if (!player || player->inactive)
        return false;
    const float time = g_Globals_14171F448->time;
    if (!(time >= player->start && time <= player->end))
        return false;
    return !g_Interface_14D412780->methods->IsActive(g_Interface_14D412780, 0);
}
