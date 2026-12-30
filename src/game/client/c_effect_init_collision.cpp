// @decomp-flags /fp:precise
#include "tier0/memalloc.h"
#include "mathlib/vector.h"
#include <string.h>

namespace ClientEffectCollision
{
struct Collision { byte pad[0x28]; u32 flags; u8 type; };
extern "C" void UpdateCollision_1407F12F0(Collision*);

static FORCEINLINE void SetNotSolid(Collision& collision)
{
    unsigned prior = collision.flags;
    unsigned next = prior | 4;
    if (next != prior)
    {
        unsigned delta = next ^ collision.flags;
        collision.flags = next;
        if (delta & 0x80)
            UpdateCollision_1407F12F0(&collision);
    }
}
}

namespace ClientColorEffect
{
using ClientEffectCollision::Collision;
using ClientEffectCollision::UpdateCollision_1407F12F0;
struct Entity;
struct Methods
{
    void* pad[93];
    bool (*Init)(Entity*, int, int);
    void* pad2[7];
    void (*Update)(Entity*);
    void* pad3[14];
    void (*SetTime)(Entity*, float);
};
struct Entity
{
    Methods* methods;
    byte pad[0x50 - 8];
    u8 color[3];
    byte colorPad[0x98 - 0x53];
    volatile u32 flags;
    byte pad2[0x458 - 0x9c];
    Collision collision;
    byte pad3[0x4d8 - 0x458 - sizeof(Collision)];
    int group;
    byte pad4[0x754 - 0x4dc];
    bool hidden;
    byte pad5[0xa04 - 0x755];
    float scale;
};
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Time_14171F448;
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector&);
extern "C" void SetAngles_14061ECA0(Entity*, const QAngle&);
}

// @decomp va=0x140630710 symbol=InitClientColorEffect_140630710 status=cleaned name=InitClientColorEffect subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitClientColorEffect_140630710(ClientColorEffect::Entity* entity, const Vector& origin, const QAngle& angles, const Vector& color, float scale)
{
    using namespace ClientColorEffect;
    if (!entity->methods->Init(entity, 0, 0))
        return false;
    SetOrigin_14061E9A0(entity, origin);
    QAngle rotation = {angles.x, angles.y, angles.z};
    SetAngles_14061ECA0(entity, rotation);
    if (entity->group != 0)
        entity->group = 0;
    int x = int(color.x * 255.0f);
    int z = int(color.z * 255.0f);
    int y = int(color.y * 255.0f);
    entity->color[0] = u8(x);
    entity->color[1] = u8(y);
    entity->color[2] = u8(z);
    entity->scale = scale;
    Collision& collision = entity->collision;
    if (collision.type != 0)
    {
        UpdateCollision_1407F12F0(&collision);
        collision.type = 0;
    }
    ClientEffectCollision::SetNotSolid(collision);
    u32 flags = entity->flags;
    flags &= ~(1u << 11);
    flags |= 1u << 15;
    entity->flags = flags;
    entity->hidden = false;
    entity->methods->SetTime(entity, float(g_Time_14171F448->time + 0.05));
    entity->methods->Update(entity);
    return true;
}

namespace ClientEffectCreate
{
using ClientEffectCollision::Collision;
using ClientEffectCollision::UpdateCollision_1407F12F0;
struct Entity;
struct Methods
{
    void* pad[93];
    bool (*Init)(Entity*, int, int);
    void* pad2[7];
    void (*Update)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte pad[0x98 - 8];
    volatile u32 flags;
    byte pad2[0x458 - 0x9c];
    Collision collision;
    byte pad3[0x4d8 - 0x458 - sizeof(Collision)];
    int group;
    byte pad4[0x754 - 0x4dc];
    bool hidden;
    byte pad5[0xa60 - 0x755];
    float scale;
    byte pad6[0xac0 - 0xa64];
};
extern "C" int g_Creating_14D4138EC;
extern "C" Entity* Construct_14068F520(void*);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector&);
extern "C" void SetAngles_14061ECA0(Entity*, const QAngle&);
}

// @decomp va=0x14068fa70 symbol=CreateClientEffect_14068FA70 status=cleaned name=CreateClientEffect subsys=client_entities
extern "C" DECOMP_NOINLINE ClientEffectCreate::Entity* CreateClientEffect_14068FA70(const Vector& origin, const QAngle& angles, float scale)
{
    using namespace ClientEffectCreate;
    ++g_Creating_14D4138EC;
    void* memory = MemAlloc_Get()->AllocImpl(sizeof(Entity));
    memset(memory, 0, sizeof(Entity));
    Entity* entity = memory ? Construct_14068F520(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (!entity || !entity->methods->Init(entity, 0, 0))
        return nullptr;
    SetOrigin_14061E9A0(entity, origin);
    QAngle rotation = {angles.x, angles.y, angles.z};
    SetAngles_14061ECA0(entity, rotation);
    if (entity->group != 0)
        entity->group = 0;
    entity->scale = scale;
    Collision& collision = entity->collision;
    if (collision.type != 3)
    {
        UpdateCollision_1407F12F0(&collision);
        collision.type = 3;
    }
    ClientEffectCollision::SetNotSolid(collision);
    u32 flags = entity->flags;
    flags &= ~(1u << 11);
    entity->hidden = false;
    flags |= 1u << 15;
    entity->flags = flags;
    entity->methods->Update(entity);
    return entity;
}
