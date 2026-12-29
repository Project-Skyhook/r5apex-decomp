// Server AI navigation point and record cleanup helpers.
#include "tier0/platform.h"

namespace AICleanup
{
struct Allocator
{
    virtual void Unknown0();
    virtual void* Alloc(size_t);
    virtual void Unknown2();
    virtual void* Realloc(void*, size_t);
    virtual void Unknown4();
    virtual void Free(void*);
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    return allocator_14D40B538;
}

struct Vector { float x, y, z; };
extern void Delete_14117FCF0(Vector*, size_t);
struct Points
{
    Vector** data;
    s64 capacity, growth;
    int count;
};
extern Points points_165DB18D0;
struct Record
{
    u16 tag, count;
    void* data;
    u64 flags;
};
struct Records
{
    Record* data;
    s64 capacity, growth;
    int count;
};
}
using namespace AICleanup;

// @decomp va=0x140f35e10 symbol=AI_FreePoints_140F35E10 status=cleaned name=AI_FreePoints subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_FreePoints_140F35E10()
{
    auto& points = points_165DB18D0;
    for (int i = 0; i < points.count; ++i)
        Delete_14117FCF0(points.data[i], sizeof(Vector));
    points.count = 0;
    if (points.growth >= 0)
    {
        if (points.data)
        {
            GetAllocator()->Free(points.data);
            points.data = nullptr;
        }
        points.capacity = 0;
    }
}

// @decomp va=0x140f3fec0 symbol=AI_ClearRecords_140F3FEC0 status=cleaned name=AI_ClearRecords subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearRecords_140F3FEC0(Records* self)
{
    for (s64 i = self->count - 1; i >= 0; --i)
    {
        Record& record = self->data[i];
        if (record.count > 1)
        {
            auto allocator = GetAllocator();
            allocator->Free(record.data);
        }
        record.data = nullptr;
    }
    self->count = 0;
}
