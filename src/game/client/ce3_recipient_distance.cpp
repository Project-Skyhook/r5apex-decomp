#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_RecipientFilter::GetRecipientDistance.
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Entity
{
    byte reserved0[0xb8];
    Vector viewOffset;
    byte reserved1[0x3bc - 0xc4];
    Vector origin;
};

struct ClientEntity
{
    struct Methods
    {
        void* reserved[170];
        Entity* (*GetPlayer)(ClientEntity*);
    }* methods;
};

struct ClientUnknown
{
    struct Methods
    {
        void* reserved[6];
        ClientEntity* (*GetClientEntity)(ClientUnknown*);
    }* methods;
};

struct Entry
{
    ClientUnknown* entity;
    byte reserved[24];
};

struct ClientGlobals
{
    byte reserved[0x34];
    int maxClients;
};

struct RecipientFilter
{
    byte reserved[0x10];
    int* recipients;
};

extern "C" Entry g_entries_141F33F58[];
extern "C" ClientGlobals* g_ClientGlobals_14171F448;

static DECOMP_FORCEINLINE Entity* GetPlayer(int index)
{
    if (index >= 1 && index <= g_ClientGlobals_14171F448->maxClients)
    {
        if (auto* unknown = g_entries_141F33F58[index].entity)
        {
            if (auto* client = unknown->methods->GetClientEntity(unknown))
                return client->methods->GetPlayer(client);
        }
    }
    return nullptr;
}
}

// @decomp va=0x1406bdb40 symbol=GetRecipientDistance status=cleaned name=C_RecipientFilter::GetRecipientDistance subsys=client_entities
extern "C" DECOMP_NOINLINE int GetRecipientDistance(RecipientFilter* filter, int recipient, const Vector& point)
{
    // Recipients are populated with live client players.
    const Entity* entity = GetPlayer(filter->recipients[recipient]);
    const float x = entity->origin.x + entity->viewOffset.x - point.x;
    const float y = entity->origin.y + entity->viewOffset.y - point.y;
    const float z = entity->origin.z + entity->viewOffset.z - point.z;
    const float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    const int truncated = static_cast<int>(distance);
    return truncated > 0xffff ? 0xffff : truncated;
}


