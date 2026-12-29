#include <intrin.h>
#include "tier1/utl_buffer_purge.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[31];
        const char* (*Module)(Panel*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[9];
        void* (*Root)(Surface*);
        void* slots10[58];
        bool (*CursorVisible)(Surface*);
        void* slots69[2];
        bool (*Within)(Surface*, int, int);
        void* slots72[32];
        int (*PopupCount)(Surface*);
        void* (*Popup)(Surface*, int);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
extern "C" s64 drag_141737C68;
extern "C" void HitTest_1404D2760(Panel*, Picks*, int, int, void*);
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[32];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

// @decomp va=0x1404d2860 symbol=Drag_Target_1404D2860 status=cleaned name=vgui::Panel::GetDropTarget subsys=vgui_and_input
extern "C" Panel* Drag_Target_1404D2860(Panel* self)
{
    if (!Resolve(drag_141737C68))
        return nullptr;
    Picks picks;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage), _mm_setzero_si128());
    picks.storage.growSize = 0;
    picks.count = 0;
    int x, y;
    input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
    void* root = surface_14D40B3B0->methods->Root(surface_14D40B3B0);
    Panel* drag = Resolve(drag_141737C68);
    void* excluded = drag->methods->Handle(drag);
    if (surface_14D40B3B0->methods->CursorVisible(surface_14D40B3B0) &&
        surface_14D40B3B0->methods->Within(surface_14D40B3B0, x, y))
    {
        for (int i = surface_14D40B3B0->methods->PopupCount(surface_14D40B3B0) - 1; i >= 0 && !picks.count; --i)
        {
            void* popup = surface_14D40B3B0->methods->Popup(surface_14D40B3B0, i);
            if (popup != root && popup != excluded && panels_14D40B358->methods->Visible(panels_14D40B358, popup))
                HitTest_1404D2760(self, &picks, x, y, popup);
        }
        if (!picks.count)
            HitTest_1404D2760(self, &picks, x, y, root);
    }
    if (picks.count)
    {
        for (int i = picks.count - 1; i >= 0; --i)
        {
            auto panels = panels_14D40B358;
            auto& handle = static_cast<void**>(picks.storage.data)[i];
            auto panel = panels->methods->Lookup(panels, handle, self->methods->Module(self));
            if (panel)
                return panel;
        }
    }
    return nullptr;
}
