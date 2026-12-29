#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    } *methods;
};
struct Resource
{
    u64 first[6], second[4];
    unsigned kind, flags;
    void *payload, *reserved, *vertices, *indices, *storage;
};
struct Group
{
    int count;
    Resource* items;
};
struct Manager
{
    struct Methods
    {
        void* pad[20];
        bool (*Disabled)(Manager*);
        void* gap[153];
        void (*ReleaseFirst)(Manager*, u64*);
        void (*ReleaseSecond)(Manager*, u64*);
    } *methods;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
extern Manager* g_Manager_14D40B320;
Allocator* Create_140462930();
void SizedDelete_14117FCF0(void*, size_t);
}
static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* heap = g_Allocator_14D40B538;
    if (!heap)
        g_Allocator_14D40B538 = heap = Create_140462930();
    return heap;
}
static FORCEINLINE void Release(void* data)
{
    Allocator* heap = GetAllocator();
    heap->methods->Free(heap, data);
}
}

// @decomp va=0x140457010 symbol=ReleaseGroups_140457010 status=cleaned name=ReleaseGroups_140457010 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseGroups_140457010(void*, int count, Group** groups)
{
    if (!*groups || !g_Manager_14D40B320)
        return;
    for (int i = 0; i < count; ++i)
    {
        Group& group = (*groups)[i];
        for (int j = 0; j < group.count; ++j)
        {
            Resource& item = group.items[j];
            if (item.flags & 4)
            {
                Release(item.storage);
                item.storage = nullptr;
                item.flags &= ~4;
            }
            if (item.flags & 2)
            {
                Release(item.storage);
                item.flags &= ~2;
                item.storage = nullptr;
            }
            if (item.vertices)
            {
                Release(item.vertices);
                item.vertices = nullptr;
            }
            if (item.indices)
            {
                Release(item.indices);
                item.indices = nullptr;
            }
            if (item.first[3])
            {
                if (g_Manager_14D40B320 && !g_Manager_14D40B320->methods->Disabled(g_Manager_14D40B320))
                    g_Manager_14D40B320->methods->ReleaseFirst(g_Manager_14D40B320, item.first);
                memset(item.first, 0, sizeof(item.first));
            }
            if (item.second[1])
            {
                if (g_Manager_14D40B320 && !g_Manager_14D40B320->methods->Disabled(g_Manager_14D40B320))
                    g_Manager_14D40B320->methods->ReleaseSecond(g_Manager_14D40B320, item.second);
                memset(item.second, 0, sizeof(item.second));
            }
            if (item.payload)
            {
                Allocator* heap = g_Allocator_14D40B538;
                void* data = item.payload;
                if (!heap)
                {
                    heap = Create_140462930();
                    data = item.payload;
                    g_Allocator_14D40B538 = heap;
                }
                heap->methods->Free(heap, data);
                item.payload = nullptr;
            }
        }
        if (group.items)
        {
            Release(group.items);
            group.items = nullptr;
        }
    }
    if (*groups)
    {
        SizedDelete_14117FCF0(*groups, sizeof(Group));
        *groups = nullptr;
    }
}

