// VGui: resolves panel navigation targets.
#include <emmintrin.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Handle
{
    s64 id;
    Panel* Get() const;
};
struct Navigation
{
    const char* text;
    s64 capacity, grow, size;
    Handle target;

    FORCEINLINE const char* Name() const
    {
        const char* name = "";
        if (size)
            name = text;
        return name;
    }
};
struct Panel
{
    struct Methods
    {
        void* slots[39];
        bool (*IsVisible)(Panel*);
        void* reserved[6];
        Panel* (*Parent)(Panel*);
        void* extra[16];
        bool (*IsEnabled)(Panel*);
    }* methods;
    byte pad[0x158];
    Navigation links[6];
};
struct Gui
{
    struct Methods
    {
        void* slots[19];
        void* (*Resolve)(Gui*, s64);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*GetPanel)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Gui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" Panel* Panel_FindChildByName_1404C4D30(Panel*, const char*, bool);
extern "C" void SetPanel_1404CDEF0(Handle*, Panel*);

FORCEINLINE Panel* Handle::Get() const
{
    void* raw = id == -1 ? nullptr : g_VGui_14D40B3C0->methods->Resolve(g_VGui_14D40B3C0, id);
    return !raw ? nullptr : g_Panels_14D40B358->methods->GetPanel(g_Panels_14D40B358, raw, g_ModuleName_167F4FAF0);
}

static FORCEINLINE bool Visible(Handle& h)
{
    Panel* p = h.Get();
    return p->methods->IsVisible(p);
}

static FORCEINLINE bool Enabled(Handle& h)
{
    Panel* p = h.Get();
    const Panel::Methods* methods = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((uintptr_t)p)))->methods;
    return methods->IsEnabled(p);
}


template<int N>
static FORCEINLINE Panel* Resolve(Panel* self, Handle& handle)
{
    Navigation& link = self->links[N];
    if (!handle.Get() && link.size && link.size - 1 > 0)
    {
        Panel* parent = self->methods->Parent(self);
        Panel* found = Panel_FindChildByName_1404C4D30(parent, link.Name(), true);
        if (!found)
        {
            parent = parent->methods->Parent(parent);
            found = Panel_FindChildByName_1404C4D30(parent, link.Name(), true);
        }
        if (found)
            SetPanel_1404CDEF0(&handle, found);
    }
    return handle.Get();
}
}

// @decomp va=0x1404d3bf0 symbol=GetNavTarget_1404D3BF0 status=cleaned name=GetNavTarget_4D3BF0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GetNavTarget_1404D3BF0(Panel* self, int depth)
{
    Handle& handle = self->links[2].target;
    Panel* next = Resolve<2>(self, handle);
    if (handle.Get() && (!Visible(handle) || !Enabled(handle)) && depth < 100)
        next = GetNavTarget_1404D3BF0(next, depth + 1);
    return next;
}

// @decomp va=0x1404d3e40 symbol=GetNavTarget_1404D3E40 status=cleaned name=GetNavTarget_4D3E40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GetNavTarget_1404D3E40(Panel* self, int depth)
{
    Handle& handle = self->links[3].target;
    Panel* next = Resolve<3>(self, handle);
    if (handle.Get() && (!Visible(handle) || !Enabled(handle)) && depth < 100)
        next = GetNavTarget_1404D3E40(next, depth + 1);
    return next;
}
