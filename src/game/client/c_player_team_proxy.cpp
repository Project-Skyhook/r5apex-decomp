// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Player
{
    struct Methods
    {
        void* slots[88];
        int (*GetTeam)(Player*);
    }* methods;
};

struct RenderEntity
{
    struct Methods
    {
        void* slots[6];
        Player* (*GetPlayer)(RenderEntity*);
    }* methods;
};

struct MaterialBind
{
    struct Methods
    {
        void* reserved;
        RenderEntity* (*GetRenderEntity)(MaterialBind*);
    }* methods;
};

struct EntitySlot
{
    Player* player;
    unsigned serial;
    byte reserved[20];
};

struct Proxy
{
    byte reserved[0x20];
    float scale;
};

union LocalPlayerHandle
{
    int raw;
    struct { u16 index, serial; };
};
extern "C" LocalPlayerHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];

extern "C" void MaterialProxy_SetFloat_1406E7A50(Proxy*, float);

}

// @decomp va=0x14073aad0 symbol=PlayerTeamProxy_Bind_14073AAD0 status=cleaned name=CPlayerTeamMatchProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerTeamProxy_Bind_14073AAD0(Proxy* proxy, MaterialBind* binding)
{
    if (!binding)
        return;
    RenderEntity* renderEntity = binding->methods->GetRenderEntity(binding);
    Player* player = renderEntity->methods->GetPlayer(renderEntity);
    const int handle = static_cast<volatile int&>(g_LocalPlayer_14172E9CC.raw);
    if (handle != -1)
    {
        const unsigned serial = g_LocalPlayer_14172E9CC.serial;
        const EntitySlot* slots = g_ClientEntitySlots_141F33F58;
        u32 raw;
        _addcarry_u32(0, handle, 0, &raw);
        const u16 idx = static_cast<u16>(raw);
        const EntitySlot& slot = slots[idx];
        if (slot.serial == serial)
        {
            Player* local = slot.player;
            if (local)
            {
                const int team = local->methods->GetTeam(local);
                const int playerTeam = player->methods->GetTeam(player);
                const double amount = playerTeam == team ? 1.0 : 0.0;
                MaterialProxy_SetFloat_1406E7A50(proxy, float(amount));
            }
        }
    }
}
