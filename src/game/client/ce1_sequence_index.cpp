#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ResolveSequenceIndex.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};

struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xf34 - 0x18];
    float pose[24];
    byte reservedF94[0x10e0 - 0xf94];
    void* studioHeader;
};

union SequenceCount
{
    s64 raw;
    int limit;
};

extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" int GetSequenceIndex_140B41910(void*, int, int, int*);

FORCEINLINE void EnsureStudioHeader(ClientAnimating* entity)
{
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);
}
}


// @decomp va=0x1405f9d40 symbol=ResolveSequenceIndex_1405F9D40 status=cleaned name=ResolveSequenceIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int ResolveSequenceIndex_1405F9D40(ClientAnimating* entity, int group, int sequence, SequenceCount count)
{
    EnsureStudioHeader(entity);
    if (!entity->studioHeader)
        return -1;

    int& limit = count.limit;
    limit = 1;
    int index = GetSequenceIndex_140B41910(entity->studioHeader, group, sequence, &limit);
    if (limit != 1)
        index = -1;
    return index;
}



