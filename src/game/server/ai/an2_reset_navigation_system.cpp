// Server AI CAI_SystemHook helper: reset navigation system.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct NavigationBuffer
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
    int count;
    byte pad[12];
};
struct NavigationCache
{
    NavigationBuffer* buffer;
    byte pad[48];
};
struct ScheduleRecord
{
    ScheduleRecord* next;
};
}
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void DestroyScheduleRecord_140CA3D10(ScheduleRecord*);
extern "C" int g_NavigationCount;
extern "C" bool g_UpdatingNavigation;
extern "C" bool g_BuildingNavigation;
extern "C" void* g_CurrentNavigator;
extern "C" int g_ScheduleCount;
extern "C" bool g_NavCachesLoaded;
extern "C" NavigationCache g_NavCaches[10];
extern "C" ScheduleRecord* g_ScheduleRecords;
static Allocator* g_Allocator;

static FORCEINLINE void ReleaseBuffer(NavigationBuffer* __restrict buffer)
{
    if (buffer->grow >= 0)
    {
        if (buffer->data)
        {
            Allocator* allocator = g_Allocator;
            if (!allocator)
                g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
            allocator->methods->Free(allocator, buffer->data);
            buffer->data = nullptr;
        }
        buffer->capacity = 0;
    }
}

// @decomp va=0x140ef8f40 symbol=ResetNavigationSystem status=cleaned name=CAI_SystemHook::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNavigationSystem()
{
    const bool loaded = g_NavCachesLoaded;
    g_NavigationCount = 0;
    g_UpdatingNavigation = false;
    g_BuildingNavigation = false;
    g_CurrentNavigator = nullptr;
    g_ScheduleCount = 0;
    if (loaded)
    {
        g_NavCachesLoaded = false;
        for (NavigationCache* current = g_NavCaches; reinterpret_cast<ptrdiff_t>(current) < reinterpret_cast<ptrdiff_t>(g_NavCaches + 10); ++current)
        {
            NavigationCache& cache = *current;
            NavigationBuffer* buffer = cache.buffer;
            buffer->count = 0;
            ReleaseBuffer(buffer);

            buffer = cache.buffer;
            if (buffer)
            {
                buffer->count = 0;
                ReleaseBuffer(buffer);
                ReleaseBuffer(buffer);
                SizedDelete_14117FCF0(buffer, sizeof(NavigationBuffer));
            }

            cache.buffer = nullptr;
            Allocator* allocator = g_Allocator;
            if (!allocator)
                g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
            // The cache allocation pointer precedes the buffer slot.
            void*& data = reinterpret_cast<void**>(&cache)[-1];
            allocator->methods->Free(allocator, data);
            data = nullptr;
        }
    }

    ScheduleRecord* record = g_ScheduleRecords;
    while (record)
    {
        ScheduleRecord* next = record->next;
        DestroyScheduleRecord_140CA3D10(record);
        SizedDelete_14117FCF0(record, 0x188);
        record = next;
    }
    g_ScheduleRecords = nullptr;
}
