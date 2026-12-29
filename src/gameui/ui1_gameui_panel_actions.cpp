// Source Engine gameui: CPlayerList::vfunc_270 (PlayerList_SelectPanel), FindFirstVisiblePlayer, FindLastVisiblePlayer, and 3 more helpers.
#include "tier0/platform.h"

namespace
{
struct PlayerList;
struct PlayerRow
{
    struct Methods
    {
        void* (*Handle)(PlayerRow*);
        void* slots[37];
        void (*SetVisible)(PlayerRow*, bool);
        void* slots2[10];
        void (*SetParent)(PlayerRow*, PlayerRow*);
        void* slots3[4];
        void (*AddActionSignalTarget)(PlayerRow*, PlayerList*);
        void* slots4[17];
        void (*InvalidateLayout)(PlayerRow*, bool, bool);
        void* slots5[69];
        void (*OnAddedToList)(PlayerRow*, bool);
    }* methods;
    byte reserved[0x1fc];
    float alpha;
    byte reserved2[0x30];
    void* navigationContext;
};
struct PlayerList
{
    struct Methods
    {
        void* slotsA[24];
        const char* (*GetName)(PlayerList*);
        void* slots0[47];
        void (*InvalidateLayout)(PlayerList*, bool, bool);
        void* slots1[196];
        bool (*SelectRow)(PlayerList*, u16, int, bool, bool, bool);
    }* methods;
    byte reserved[0x230];
    void* navigationContext;
    byte reservedContext[0xa8];
    PlayerRow** rows;
    byte reserved2[0x10];
    int count;
    byte reserved3[0x84];
    PlayerRow* viewport;
    byte reserved4[0x2c];
    byte visibilityFlags;
    byte reserved5[3];
    u16 selectedIndex;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[3];
        void (*GetPosition)(PanelManager*, void*, int*, int*);
        void* slots2[8];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void UpdatePlayerList_1409442B0(PlayerList*);
extern "C" int UtlVecAddU64_1401e97e0(void*, const void*);
extern "C" void* SetString_140472DC0(void*, const char*, const char*, const char*);
extern "C" void PostPlayerListMessage_1404C4FB0(PlayerList*, void*);
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;
static FORCEINLINE void GetPosition(PlayerRow* panel, int& x, int& y)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetPosition(manager, panel->methods->Handle(panel), &x, &y);
}

static FORCEINLINE void GetSize(PlayerRow* panel, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), &width, &height);
}

static FORCEINLINE bool IsVisible(PlayerList* list, PlayerRow* row, bool requireFullyVisible)
{
    int viewportHeight, viewportX, viewportWidth, rowX, rowWidth;
    int rowY, viewportY, rowHeight;
    GetPosition(list->viewport, viewportX, viewportY);
    GetSize(list->viewport, viewportWidth, viewportHeight);
    int height = viewportHeight;
    GetPosition(row, rowX, rowY);
    GetSize(row, rowWidth, rowHeight);
    if (requireFullyVisible)
        return rowY >= viewportY && rowY + rowHeight <= viewportY + height;
    if (rowY >= viewportY && rowY < viewportY + height)
        return true;
    int rowBottom = rowY + rowHeight;
    return rowBottom > viewportY && rowBottom <= viewportY + height;
}
}

// @decomp va=0x140942110 symbol=PlayerList_SelectPanel_140942110 status=cleaned name=CPlayerList::vfunc_270 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool PlayerList_SelectPanel_140942110(PlayerList* list, void* panel)
{
    for (int i = 0; i < list->count; ++i)
    {
        if (panel == list->rows[i])
            return list->methods->SelectRow(list, static_cast<u16>(i), 1, true, true, false);
    }
    return false;
}


// @decomp va=0x140943590 symbol=FindFirstVisiblePlayer_140943590 status=cleaned name=FindFirstVisiblePlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int FindFirstVisiblePlayer_140943590(PlayerList* list, bool requireFullyVisible)
{
    for (int i = 0; i < list->count; ++i)
    {
        auto row = list->rows[i];
        if (row && IsVisible(list, row, requireFullyVisible))
            return i;
    }
    return 0;
}

// @decomp va=0x140943710 symbol=FindLastVisiblePlayer_140943710 status=cleaned name=FindLastVisiblePlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int FindLastVisiblePlayer_140943710(PlayerList* list, bool requireFullyVisible)
{
    for (int i = list->count; i > 0; )
    {
        --i;
        auto row = list->rows[i];
        if (row && IsVisible(list, row, requireFullyVisible))
            return i;
    }
    return 0;
}

// @decomp va=0x140943470 symbol=PlayerList_UpdateVisibleRows_140943470 status=cleaned name=CPlayerList::vfunc_283 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PlayerList_UpdateVisibleRows_140943470(PlayerList* list)
{
    int first = FindFirstVisiblePlayer_140943590(list, false);
    int last = FindLastVisiblePlayer_140943710(list, false);
    int y = 0, x;
    auto firstRow = static_cast<u16>(first) < list->count ? list->rows[static_cast<u16>(first)] : nullptr;
    if (firstRow)
    {
        auto manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        methods->GetPosition(manager, firstRow->methods->Handle(firstRow), &x, &y);
    }
    for (int i = 0; i < static_cast<u16>(list->count); ++i)
    {
        if (static_cast<u16>(i) >= list->count)
            continue;
        auto row = list->rows[static_cast<u16>(i)];
        if (!row)
            continue;
        if (i >= first && i <= last)
        {
            row->methods->SetVisible(row, true);
            if (list->visibilityFlags & 4)
                row->alpha = 255.0f;
        }
        else
        {
            row->methods->SetVisible(row, false);
            if (list->visibilityFlags & 4)
                row->alpha = 0.0f;
        }
    }
}


// @decomp va=0x140943e60 symbol=PlayerList_SortRows_140943E60 status=cleaned name=CPlayerList::vfunc_272 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PlayerList_SortRows_140943E60(PlayerList* list, bool (*less)(PlayerRow*, PlayerRow*))
{
    for (int pass = 0; pass < list->count - 1; ++pass)
    {
        for (int i = 0; i < list->count - pass - 1; ++i)
        {
            if (less(list->rows[i + 1], list->rows[i]))
            {
                auto row = list->rows[i];
                list->rows[i] = list->rows[i + 1];
                list->rows[i + 1] = row;
            }
        }
    }
    UpdatePlayerList_1409442B0(list);
    list->methods->InvalidateLayout(list, false, false);
}


// @decomp va=0x1409423e0 symbol=PlayerList_AddRow_1409423E0 status=cleaned name=CPlayerList::vfunc_264 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 PlayerList_AddRow_1409423E0(PlayerList* list, PlayerRow* row, bool immediate)
{
    auto item = row;
    list->selectedIndex = static_cast<u16>(UtlVecAddU64_1401e97e0(&list->rows, &row));
    item->navigationContext = list->navigationContext;
    item->methods->SetParent(item, list->viewport);
    item->methods->InvalidateLayout(item, false, immediate);
    UpdatePlayerList_1409442B0(list);
    list->methods->InvalidateLayout(list, false, false);
    auto message = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    PostPlayerListMessage_1404C4FB0(list, message ? SetString_140472DC0(message, "OnItemAdded", "panelName", list->methods->GetName(list)) : nullptr);
    item->methods->AddActionSignalTarget(item, list);
    item->methods->OnAddedToList(item, true);
    return list->selectedIndex;
}
