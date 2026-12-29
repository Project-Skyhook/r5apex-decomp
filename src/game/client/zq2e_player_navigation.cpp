#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct PlayerRow
{
    struct Methods
    {
        void* (*Handle)(PlayerRow*);
        void* slots[38];
        bool (*IsVisible)(PlayerRow*);
    }* methods;
    byte reserved1[0x178];
    s64 previous;
    byte reserved2[0x20];
    s64 next;
};
struct PlayerList
{
    byte reserved1[0x2e8];
    PlayerRow** rows;
    byte reserved2[0x10];
    int count;
    byte reserved3[0xb8];
    byte navigationFlags;
    byte reserved4[6];
    bool wrap;
    byte reserved5[4];
    void (*onRowUpdated)(PlayerList*, PlayerRow*);
};
struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[78];
        void* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void ResolveLink(s64 handle)
{
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(handle)) != -1)
    {
        auto panel = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (panel)
            g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, panel, g_Module_167F4FAF0);
    }
}

static FORCEINLINE s64 MakeLink(PlayerRow* row)
{
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    return methods->MakeHandle(vgui, row->methods->Handle(row));
}
}

// @decomp va=0x1409442b0 symbol=UpdatePlayerList_1409442B0 status=cleaned name=UpdatePlayerList subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdatePlayerList_1409442B0(PlayerList* list)
{
    for (int i = 0; i != list->count; ++i)
    {
        auto row = list->rows[i];
        ResolveLink(row->previous);
        row->previous = -1;
        row = list->rows[i];
        ResolveLink(row->next);
        row->next = -1;
    }

    if (list->navigationFlags & 1)
    {
        int i = 0;
        PlayerRow* previous = nullptr;
        while (i != list->count)
        {
            if (list->rows[i]->methods->IsVisible(list->rows[i]))
            {
                previous = list->rows[i];
                ++i;
                break;
            }
            ++i;
        }

        const auto first = previous;
        for (; i != list->count; ++i)
        {
            auto row = list->rows[i];
            if (row->methods->IsVisible(row))
            {
                ResolveLink(previous->next);
                previous->next = MakeLink(row);
                ResolveLink(row->previous);
                row->previous = MakeLink(previous);
                previous = reinterpret_cast<PlayerRow*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(row))));
            }
        }

        if (first && list->wrap)
        {
            ResolveLink(first->previous);
            first->previous = previous ? MakeLink(previous) : -1;
            ResolveLink(previous->next);
            previous->next = MakeLink(first);
        }
    }
    if (list->onRowUpdated)
    {
        for (int i = 0; i != list->count; ++i)
            list->onRowUpdated(list, list->rows[i]);
    }
}
