// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CPlayerSpeedProxy::vfunc_1, CPlayerPositionProxy::vfunc_1.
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
    byte padding[0x414];
    Vector velocity;
};

struct EntitySlot
{
    Player* player;
    unsigned serial;
    byte reserved[20];
};

union PlayerHandle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

struct Material
{
    struct Methods
    {
        void* slots[122];
        void (*SetVector)(Material*, unsigned short, const Vector*);
    }* methods;
};

struct Proxy
{
    void* methods;
    Material* material;
    unsigned short variable;
    byte reserved[14];
    float scale;
};

extern "C" volatile PlayerHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void MaterialProxy_SetFloat_1406E7A50(Proxy*, float);

static FORCEINLINE Player* GetLocalPlayer()
{
    const int handle = g_LocalPlayer_14172E9CC.value;
    if (handle != -1)
    {
        const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (slot.serial == g_LocalPlayer_14172E9CC.parts.serial)
            return slot.player;
    }
    return nullptr;
}
}

// @decomp va=0x14073ae70 symbol=PlayerSpeedProxy_Bind_14073AE70 status=cleaned name=CPlayerSpeedProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerSpeedProxy_Bind_14073AE70(Proxy* proxy)
{
    Player* player = GetLocalPlayer();
    if (player)
    {
        const Vector& velocity = player->velocity;
        float y = velocity.y;
        float x = velocity.x;
        float z = velocity.z;
        y = y * y;
        x = x * x;
        z = z * z;
        const float sum = x + y + z;
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
        MaterialProxy_SetFloat_1406E7A50(proxy, speed * proxy->scale);
    }
}

// @decomp va=0x14073afa0 symbol=PlayerPositionProxy_Bind_14073AFA0 status=cleaned name=CPlayerPositionProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerPositionProxy_Bind_14073AFA0(Proxy* proxy)
{
    Player* player = GetLocalPlayer();
    if (player)
    {
        Vector position;
        const float scale = proxy->scale;
        const Vector& origin = *player->methods->GetPosition(player, &position);
        Vector result = {scale * origin.x, scale * origin.y, scale * origin.z};
        proxy->material->methods->SetVector(proxy->material, proxy->variable, &result);
    }
}

