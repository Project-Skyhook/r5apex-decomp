// @decomp-ltcg
#include "render_groups.h"

using namespace RenderGroups;

extern "C"
{
static DECOMP_NOINLINE void ReleaseGroups_140457010(void*, int count, Group** groups)
{
    ReleaseAll(count, groups);
}
}

namespace
{
struct Frame
{
    Group* groups;
    u64 reserved;
};
struct Queue
{
    int first;
    int count;
    Frame* frames;
    int groupCount;
    byte reserved14[0x1c];
    u64 size;
    u64 reserved38;
    void* memory;
};
}

// @decomp va=0x140457300 symbol=RenderQueue_ReleaseGroups status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RenderQueue_ReleaseGroups(void* context, Queue* queue)
{
    Release(queue->memory);
    queue->memory = nullptr;
    queue->size = 0;
    for (int index = queue->first; index < queue->count; ++index)
        ReleaseGroups_140457010(context, queue->groupCount, &queue->frames[index].groups);
    Release(queue->frames);
    queue->frames = nullptr;
}
