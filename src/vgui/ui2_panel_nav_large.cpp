// Source Engine vgui: ResolveNavTarget implementation.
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
        void* slots[46];
        Panel* (*Parent)(Panel*);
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
extern "C" Panel* FindChildByName_1404C4D30(Panel*, const char*, bool);
extern "C" void SetPanel_1404CDEF0(Handle*, Panel*);

FORCEINLINE Panel* Handle::Get() const
{
    void* raw = id == -1 ? nullptr : g_VGui_14D40B3C0->methods->Resolve(g_VGui_14D40B3C0, id);
    return !raw ? nullptr : g_Panels_14D40B358->methods->GetPanel(g_Panels_14D40B358, raw, g_ModuleName_167F4FAF0);
}

template<int N>
static FORCEINLINE Panel* Resolve(Panel* self)
{
    Navigation& link = self->links[N];
    if (!link.target.Get() && link.size && link.size - 1 > 0)
    {
        Panel* parent = self->methods->Parent(self);
        Panel* found = FindChildByName_1404C4D30(parent, link.Name(), true);
        if (!found)
        {
            parent = parent->methods->Parent(parent);
            found = FindChildByName_1404C4D30(parent, link.Name(), true);
        }
        if (found)
            SetPanel_1404CDEF0(&link.target, found);
    }
    return link.target.Get();
}
}

// @decomp va=0x1404d3930 symbol=ResolveNavTarget_1404D3930 status=cleaned name=ResolveNavTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ResolveNavTarget_1404D3930(Panel* self)
{
    return Resolve<0>(self);
}

// @decomp va=0x1404d3a90 symbol=ResolveNavTarget_1404D3A90 status=cleaned name=ResolveNavTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ResolveNavTarget_1404D3A90(Panel* self)
{
    return Resolve<1>(self);
}
