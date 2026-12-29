// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec3 { float x, y, z; };
struct Item
{
    byte pad[0x38];
    byte flags;
    byte pad1[0x47];
    Vec3* position;
};

struct Group
{
    byte pad[0x38];
    void* owner;
    byte flags;
    byte pad1[0x4f];
    Vec3 previous;
    byte pad2[4];
    Vec3 current;
    byte pad3[0x24];
    Item** items;
    unsigned count;
    byte pad4[0xd4];
    Vec3 direction;
    byte pad5[4];
    Vec3 velocity;
};

struct Record
{
    Item* item;
    float distance;
};

struct Entry
{
    Item* item;
    byte data[0x248];
};

struct Batch
{
    int count;
    Entry entries[1];
};

extern "C" bool Phys_CmpZ_140aa5900(const Record&, const Record&);
extern "C" void SortRecords_140AA6F10(Record*, Record*, ptrdiff_t, bool (*)(const Record&, const Record&));
extern "C" byte g_BatchData_1693F4480[];
extern "C" long g_BatchOffset_14D4E6D34;
extern "C" void ProcessBatch_140AA4DF0(Batch*, void*);
}

// @decomp va=0x140aa5910 symbol=BuildBatches_140AA5910 status=cleaned name=BuildBatches subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BuildBatches_140AA5910(Group** groups, size_t count, void* context)
{
    for (size_t i = 0; i < count; ++i)
    {
        Group* group = groups[i];
        if (group->flags & 4)
            continue;
        if (group->current.x == group->previous.x &&
            group->current.y == group->previous.y &&
            group->current.z == group->previous.z &&
            group->velocity.x == 0 && group->velocity.y == 0 && group->velocity.z == 0 &&
            group->owner)
            continue;

        float x = group->direction.x;
        float y = group->direction.y;
        float z = group->direction.z;
        Record sorted[4096];
        int n = 0;
        for (unsigned j = 0; j < group->count; ++j)
        {
            Item* item = group->items[j];
            if (item->flags & 8)
            {
                Record& record = sorted[n++];
                record.item = item;
                const Vec3& p = *item->position;
                record.distance = x * p.x + y * p.y + z * p.z;
            }
        }
        SortRecords_140AA6F10(sorted, sorted + n, n, Phys_CmpZ_140aa5900);
        long offset = _InterlockedExchangeAdd(&g_BatchOffset_14D4E6D34, 8 + n * sizeof(Entry));
        Batch* batch = reinterpret_cast<Batch*>(g_BatchData_1693F4480 + offset);
        batch->count = n;
        for (int j = 0; j < n; ++j)
            batch->entries[j].item = sorted[j].item;
        ProcessBatch_140AA4DF0(batch, context);
    }
}
