#include "tier1/utl_buffer_purge.h"
#include <string.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Vector
{
    BufferCleanup::Buffer memory;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
        BufferCleanup::Purge(memory);
    }
};

struct List
{
    BufferCleanup::Buffer memory;
    s64 count;
    void* pad;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
    }
};

struct Extra
{
    byte pad[2];
    bool active;
    byte reserved[0x18 - 3];
    Vector targets, actions;
    byte tail[0x80 - 0x58];
};

struct Panel : Object
{
    byte gap[0x30 - 8];
    Extra* extra;
    void* unused;
    Object* tooltip;
    bool shared;
    byte gap2[0x60 - 0x49];
    int group;
    void* handle;
    List list;
    int flags;
    int pad;
    Vector first, second;
    byte gap3[0x110 - 0xe0];
    void* name;
    byte gap4[0x150 - 0x118];
    Object* images[2];
    List lists[4];
    byte gap5[0x238 - 0x200];
    Object* observer;
    Object* resource;
    u16 ids[4];
    int count;
    List events;
};
struct Group
{
    void* pad;
    Panel** data;
    u64 capacity, grow;
    int count;
};
extern "C"
{
    extern void* g_Methods_141382708[];
    extern Object* g_Panels_14D40B358;
    extern Object* g_VGui_14D40B3C0;
    void Detach_1404D0540(Panel*, int, int, bool);
    void SetParent_1404C49B0(Panel*, void*);
    void Delete_14117FCF0(Extra*, size_t);
    Group* GetPanelGroup_1404BF040(const char*, int);
}

static FORCEINLINE int Find(Group* group, Panel* panel)
{
    for (int i = 0; i < group->count; ++i)
        if (group->data[i] == panel) return i;
    return -1;
}
}

// The panel group lookup consumes the group ID in EDX and ignores the first argument.
static DECOMP_NOINLINE Group* Lookup_1404BF040(Panel*, int id)
{
    return GetPanelGroup_1404BF040(nullptr, id);
}

// @decomp va=0x1404c3050 symbol=DestroyPanel_1404C3050 status=cleaned name=DestroyPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyPanel_1404C3050(Panel* panel)
{
    panel->methods = g_Methods_141382708;
    for (int i = 0; i < 2; ++i)
        if (auto* image = panel->images[i]) Call<0x20, void>(image);
    if (!panel->shared)
    {
        if (panel->tooltip)
            Call<0, void>(panel->tooltip, 1);
        panel->tooltip = nullptr;
    }
    if (Call<0x3c0, int>(panel) != -1)
    {
        if (Group* group = Lookup_1404BF040(panel, panel->group))
        {
            int i = Find(group, panel);
            if (i != -1)
            {
                s64 move = group->count - i - 1;
                if (move > 0)
                    memmove(group->data + i, group->data + (i + 1), move * sizeof(Panel*));
                --group->count;
            }
        }
    }
    if (panel->extra->active)
        Detach_1404D0540(panel, 0, -1, false);
    panel->flags &= ~64;
    panel->flags |= 1;
    SetParent_1404C49B0(panel, nullptr);
    while (Call<0x108, int>(g_Panels_14D40B358, panel->handle))
    {
        void* child = Call<0x110, void*>(g_Panels_14D40B358, panel->handle, 0);
        if (Call<0x190, bool>(g_Panels_14D40B358, child))
            Call<0x198, void>(g_Panels_14D40B358, child);
        else
            Call<0x100, void>(g_Panels_14D40B358, child, nullptr);
    }
    if (panel->observer)
    {
        for (int i = 0; i < panel->count; ++i)
            Call<0x768, void>(panel->observer, panel->ids[i], panel->handle);
        panel->count = 0;
    }
    Call<0x70, void>(g_VGui_14D40B3C0, panel->handle);
    void* name = panel->name;
    if (!BufferCleanup::g_pMemAlloc)
        BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
    BufferCleanup::g_pMemAlloc->Free(name);
    panel->name = nullptr;
    panel->handle = nullptr;
    if (Extra* extra = panel->extra)
    {
        extra->actions.Clear();
        extra->targets.Clear();
        Delete_14117FCF0(extra, sizeof(Extra));
    }
    panel->extra = nullptr;
    if (panel->resource)
        Call<0, void>(panel->resource, 1);
    panel->resource = nullptr;
    panel->events.Clear();
    panel->lists[3].Clear();
    panel->lists[2].Clear();
    panel->lists[1].Clear();
    panel->lists[0].Clear();
    panel->second.Clear();
    panel->first.Clear();
    panel->list.Clear();
}
