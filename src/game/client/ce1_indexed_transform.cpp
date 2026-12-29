#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_37 (GetIndexedTransform).
// ---------------------------------------------------------------------------

namespace
{
struct Transform
{
    float rows[3][4];
};
struct TransformProvider
{
    struct Methods
    {
        void* reserved[24];
        const Transform* (*GetTransform)(const TransformProvider*);
    }* methods;
};
struct ClientEntity
{
    byte reserved[0xac8];
    TransformProvider* provider;
};
struct EntityList
{
    ClientEntity** items;
    byte reserved[0x10];
    int count;
};
extern "C" EntityList g_EntityList_16447AE00;
}

// @decomp va=0x1405c0cc0 symbol=GetIndexedTransform_1405C0CC0 status=cleaned name=CHLClient::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetIndexedTransform_1405C0CC0(void*, int index, Transform* output)
{
    if (index < 0 || index >= g_EntityList_16447AE00.count)
        return false;
    const ClientEntity* entity = g_EntityList_16447AE00.items[index];
    if (!entity)
        return false;
    TransformProvider* provider = entity->provider;
    if (provider)
    {
        const Transform* transform = provider->methods->GetTransform(provider);
        _mm_storeu_ps(output->rows[0], _mm_loadu_ps(transform->rows[0]));
        _mm_storeu_ps(output->rows[1], _mm_loadu_ps(transform->rows[1]));
        _mm_storeu_ps(output->rows[2], _mm_loadu_ps(transform->rows[2]));
        return true;
    }
    return false;
}
