// @decomp-flags /Ot
#include "tier0/pointer_bits.h"

namespace
{
struct ClientSlot
{
    struct Methods
    {
        void* pad00[5];
        int (*GetActiveSlot)(ClientSlot*);
        void* pad30[10];
        bool (*IsConnected)(ClientSlot*);
    }* methods;
    u8 pad08[0x174];
    int entity;
    u8 pad180[0x34a28 - 0x180];
};

struct PlayerView
{
    int entity;
    u8 pad04[0xac64];
    u8 disabled;
    u8 padAC69[0x40a30 - 0xac69];
};

static_assert(sizeof(ClientSlot) == 0x34a28, "Client slot stride");
static_assert(sizeof(PlayerView) == 0x40a30, "Player view stride");

extern "C" ClientSlot g_ClientSlots_14180A080[];
extern "C" u8 g_LocalViewFlags_14B383397[];
extern "C" PlayerView g_PlayerViews_16069FD40[2];

static FORCEINLINE int FindPlayerView(int entity)
{
    int index = 0;
    PlayerView* view = g_PlayerViews_16069FD40;
    while (reinterpret_cast<s64>(view) < reinterpret_cast<s64>(g_PlayerViews_16069FD40 + 2))
    {
        if (view->entity == entity)
            return index;
        ++index;
        ++view;
    }
    return -1;
}
}

struct EntityNumber { int value; };
// @decomp va=0x140202420 symbol=CEngineClient_GetViewFlag status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetViewFlag(void*, EntityNumber number, int flag)
{
    int entNum = number.value;
    auto* clients = g_ClientSlots_14180A080;
    if (!clients->methods->IsConnected(clients))
        return 0;
    int slot = clients->methods->GetActiveSlot(clients);
    if (entNum == g_ClientSlots_14180A080[slot].entity + 1)
        return g_LocalViewFlags_14B383397[flag];
    --entNum;
    int index = FindPlayerView(entNum);
    if (index == -1)
        return 0;
    PlayerView* view = &g_PlayerViews_16069FD40[index];
    if (view->entity < 0 || view->disabled)
        return 0;
    return 1;
}
