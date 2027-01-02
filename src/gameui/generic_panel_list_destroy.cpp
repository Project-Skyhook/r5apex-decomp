#include "tier0/memalloc.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel;
struct PanelOps
{
    void* (*GetVPanel)(Panel*);
    void* reserved08[28];
    void (*DeletePanel)(Panel*);
    void* reservedF0[7];
    void* (*Destroy)(Panel*, unsigned);
};
struct Panel { PanelOps* methods; };
struct PanelList : Panel
{
    byte reserved[0x2e0];
    Panel** panels;
    s64 capacity;
    s64 growth;
    int count;
    byte reserved2[0x84];
    Panel* itemRegion;
    Panel* reserved3;
    Panel* verticalScroll;
    Panel* downArrow;
    Panel* upArrow;
};

static_assert(offsetof(PanelList, count) == 0x300, "Item count");
static_assert(offsetof(PanelList, verticalScroll) == 0x398, "Vertical scroll bar");

struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*ChildCount)(PanelManager*, void*);
        void* (*Child)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelOps g_PanelListVtable_14148B940;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void DestroyBasePanel_14049E930(PanelList*);

static FORCEINLINE void Purge(PanelList* list, bool releaseStorage = false)
{
    if (list->growth >= 0)
    {
        if (releaseStorage) _ReadWriteBarrier();
        auto data = list->panels;
        if (data)
        {
            auto allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                data = list->panels;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->FreeImpl(data);
            list->panels = nullptr;
        }
        list->capacity = 0;
    }
}
}

// @decomp va=0x140941140 symbol=DestroyObject_140941140 status=cleaned name=GenericPanelList::~GenericPanelList subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DestroyObject_140941140(PanelList* list)
{
    list->methods = &g_PanelListVtable_14148B940;
    if (list->verticalScroll)
        list->verticalScroll->methods->Destroy(list->verticalScroll, 1);
    if (list->itemRegion)
        list->itemRegion->methods->Destroy(list->itemRegion, 1);
    if (list->downArrow)
        list->downArrow->methods->Destroy(list->downArrow, 1);
    if (list->upArrow)
        list->upArrow->methods->Destroy(list->upArrow, 1);

    int i = 0;
    if (i < list->count)
    {
        auto manager = g_PanelManager_14D40B358;
        do
        {
            for (int child = 0;; ++child)
            {
                int children;
                if (manager)
                {
                    auto methods = manager->methods;
                    children = methods->ChildCount(manager, list->methods->GetVPanel(list));
                    manager = g_PanelManager_14D40B358;
                }
                else children = 0;
                if (child >= children)
                    break;

                auto methods = manager->methods;
                auto handle = methods->Child(manager, list->methods->GetVPanel(list), child);
                auto panel = methods->Resolve(manager, handle, g_Module_167F4FAF0);
                Panel* item = list->panels[i];
                if (panel == item)
                    item->methods->DeletePanel(item);
                manager = g_PanelManager_14D40B358;
            }
        } while (++i < list->count);
    }

    list->count = 0;
    // Both the vector and its underlying memory object purge owned storage.
    Purge(list);
    Purge(list, true);
    DestroyBasePanel_14049E930(list);
}
