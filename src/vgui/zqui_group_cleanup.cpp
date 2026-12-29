// Destroys a VGUI BuildGroup, disposing its dialog handle and owned name/storage allocations.
#include <intrin.h>
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Destroy)(Panel*, int);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[31];
        bool (*Visible)(Panels*, void*);
        void* slots1[7];
        void* (*Parent)(Panels*, void*);
        void* slots2[38];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char Module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 handle)
{
    if (handle == -1)
        return nullptr;
    auto root = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, handle);
    return root ? g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, root, Module_167F4FAF0) : nullptr;
}

struct BuildGroup
{
    void** methods;
    unsigned handle;
    byte pad[0x4c];
    List panels;
    void* name;
    void* path;
    s64 dialog;
    byte extra[16];
    List values[3];
    Panel* borders[4];
    void* owner;
    List groups;
};
extern "C" void* Methods_14136E140[];
struct Entry
{
    unsigned serial : 31;
    unsigned free : 1;
    BuildGroup* value;
};
extern "C" Entry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;
extern "C" int g_Live_1641E4F20;
extern "C" List g_Free_1641E4F48;
extern "C" void Grow_1401E9C50(List*, s64);
static FORCEINLINE void Free(void* pointer)
{
    using namespace BufferCleanup;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(pointer);
}
}

// @decomp va=0x14048b8f0 symbol=BuildGroup_Destroy_14048B8F0 status=cleaned name=BuildGroup_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_Destroy_14048B8F0(BuildGroup* self)
{
    self->methods = Methods_14136E140;
    _ReadBarrier();
    if (Resolve(self->dialog))
    {
        auto panel = Resolve(self->dialog);
        if (panel)
            panel->methods->Destroy(panel, 1);
    }
    using namespace BufferCleanup;
    auto allocator = g_pMemAlloc;
    self->dialog = -1;
    _ReadBarrier();
    auto name = self->name;
    if (!allocator)
        g_pMemAlloc = allocator = CreateGlobalMemAlloc();
    allocator->Free(name);
    Free(self->path);
    for (int i = 0; i < 4; ++i)
    {
        auto panel = self->borders[i];
        if (panel)
        {
            panel->methods->Destroy(panel, 1);
            self->borders[i] = nullptr;
        }
    }

    unsigned index = self->handle & 0xfffff;
    if (index < g_Count_1641E4F40)
    {
        auto& entry = g_Entries_1641E4F28[index];
        ++entry.serial;
        if (!entry.free)
        {
            entry.free = 1;
            --g_Live_1641E4F20;
        }
        entry.value = nullptr;
        if (entry.serial < 0x7ff)
        {
            int slot = g_Free_1641E4F48.count;
            s64 additional = s64(slot + 1) - g_Free_1641E4F48.storage.allocationCount;
            if (additional > 0)
                Grow_1401E9C50(&g_Free_1641E4F48, additional);
            ++g_Free_1641E4F48.count;
            static_cast<unsigned*>(g_Free_1641E4F48.storage.data)[slot] = index;
        }
    }
    self->handle = -1;
    self->groups.Destroy();
    self->values[2].Destroy();
    self->values[1].Destroy();
    self->values[0].Destroy();
    self->panels.Destroy();
}
