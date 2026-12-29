// Server AI navigation node initialization helper.
#include <cstring>
#include "tier1/utl_buffer_purge.h"

namespace AINodes
{
using namespace BufferCleanup;
struct Vector { float x, y, z; };
struct Node
{
    int id;
    Vector position;
    float heights[5];
    float yaw;
    u64 type;
    int flags[5];
    byte costs[5];
    int offsets[5];
    Buffer links;
    int count;
    int reserved;
    int index;
    int state;
    u64 extra;
    int group;
    int previous;
    int limit;
    int bounds[2];
};
}
using namespace AINodes;

// @decomp va=0x140f29b50 symbol=AI_InitNode_140F29B50 status=cleaned name=AI_InitNode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Node* AI_InitNode_140F29B50(Node* self, int id, const Vector& position, float yaw)
{
    auto allocator = g_pMemAlloc;
    self->links.data = nullptr;
    self->links.allocationCount = 4;
    self->links.growSize = 0;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_pMemAlloc = allocator;
    }
    using Alloc = void* (*)(IMemAlloc*, size_t);
    self->links.data = (*reinterpret_cast<Alloc**>(allocator))[1](allocator, 4 * sizeof(void*));
    self->count = 0;
    if (int* bounds = self->bounds)
        std::memset(bounds, 0, sizeof(self->bounds));
    self->position.x = position.x;
    self->position.y = position.y;
    self->position.z = position.z;
    self->id = id;
    for (int i = 0; i < 5; ++i)
    {
        self->heights[i] = 0;
        self->flags[i] = 0;
        self->costs[i] = 10;
        self->offsets[i] = 0;
    }
    self->yaw = yaw;
    self->group = 0;
    self->extra = 0;
    self->state = 0;
    self->limit = 0;
    self->type = 2;
    self->index = -1;
    self->previous = -1;
    return self;
}
