#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CProxyIsNPC::vfunc_1 (BindIsNPCProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[179];
        bool (*IsNPC)(Entity*);
    }* methods;
};

struct ClientUnknown
{
    struct Methods
    {
        void* reserved[6];
        Entity* (*GetBaseEntity)(ClientUnknown*);
    }* methods;
};

struct ClientRenderable
{
    struct Methods
    {
        void* reserved;
        ClientUnknown* (*GetClientUnknown)(ClientRenderable*);
    }* methods;
};

struct MaterialParam { byte data[0x18]; };
struct IsNPCProxy
{
    byte base[0x20];
    MaterialParam value;
};

extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" void SetProxyValue_1406E7A50(void*, float);
}

// @decomp va=0x140707080 symbol=BindIsNPCProxy status=cleaned name=CProxyIsNPC::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindIsNPCProxy(IsNPCProxy* proxy, ClientRenderable* renderable)
{
    if (!renderable)
        return;

    ClientUnknown* unknown = renderable->methods->GetClientUnknown(renderable);
    Entity* entity = unknown->methods->GetBaseEntity(unknown);
    if (entity && entity->methods->IsNPC(entity))
        return SetProxyValue_1406E7A50(proxy, ReadMaterialParam_1406E76A0(&proxy->value));
    SetProxyValue_1406E7A50(proxy, 0.0f);
}

