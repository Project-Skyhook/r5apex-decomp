// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CPlayerProximityProxy::vfunc_1 (PlayerProximityProxy_Bind).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Player
{
    struct Methods
    {
        void* slots[78];
        const Vector* (*GetPosition)(Player*, Vector*);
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

extern "C" int g_LocalPlayer_14172E9CC;
extern "C" unsigned short g_LocalPlayerSerial_14172E9CE;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];

extern "C" void MaterialProxy_SetFloat_1406E7A50(Proxy*, float);

}

// @decomp va=0x14073a980 symbol=PlayerProximityProxy_Bind_14073A980 status=cleaned name=CPlayerProximityProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerProximityProxy_Bind_14073A980(Proxy* proxy, MaterialBind* binding)
{
    if (!binding)
        return;
    RenderEntity* renderEntity = binding->methods->GetRenderEntity(binding);
    Player* player = renderEntity->methods->GetPlayer(renderEntity);
    const int handle = g_LocalPlayer_14172E9CC;
    if (handle != -1)
    {
        const unsigned serial = g_LocalPlayerSerial_14172E9CE;
        const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (slot.serial == serial)
        {
            Player* local = slot.player;
            if (local)
            {
                Vector origins[2];
                const Vector& localOrigin = *local->methods->GetPosition(local, &origins[0]);
                const Vector& playerOrigin = *player->methods->GetPosition(player, &origins[1]);
                const float x = playerOrigin.x - localOrigin.x;
                const float y = playerOrigin.y - localOrigin.y;
                const float z = playerOrigin.z - localOrigin.z;
                const float distanceSquared = y * y + x * x + z * z;
                const float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distanceSquared)));
                MaterialProxy_SetFloat_1406E7A50(proxy, distance * proxy->scale);
            }
        }
    }
}
