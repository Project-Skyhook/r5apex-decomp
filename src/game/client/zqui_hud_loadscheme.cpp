// @decomp-ltcg
#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
        void* slots25[13];
        void (*Show)(Panel*, bool);
        void* slots39[38];
        void (*Paint)(Panel*, bool);
        void* slot78;
        void (*Background)(Panel*, bool);
    }* methods;
};
struct Loading : Panel {
    byte pad[0x750];
    Panel* working;
    int reserved;
    bool active;
    int texture;
    bool flags[3];
    float progress;
    float next;
    byte pad2[0x3c];
    float start;
    byte pad3[0x18];
    int x, y;
    int dots, gap, dotWidth, dotHeight;
};
struct Scheme {
    struct Methods {
        void* slot;
        const char* (*String)(Scheme*, const char*);
    }* methods;
};
struct Scale {
    struct Methods {
        void* slots[11];
        int (*Proportional)(Scale*, int);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[38];
        int (*Find)(Surface*, const char*);
        void* slot39;
        void (*SetFile)(Surface*, int, const char*, int, bool);
        void* slots41[11];
        int (*Create)(Surface*, bool);
    }* methods;
};
struct Setting {
    byte pad[0x6c];
    int enabled;
};
extern "C" Setting* single_142332B48;
extern "C" Setting* narrow_142332DC8;
extern "C" Surface* surface_14D40B3B0;
extern "C" Scale* scale_14D40B3A8;
extern "C" void BaseScheme_140928A40(Loading*, Scheme*);
extern "C" int Parse_1411ADD80(const char*);
extern "C" void Reset_14094CDA0(Loading*, int, bool);
extern "C" double Time_140466C00();
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte type_1428825B0;
extern "C" byte type_142883478;
extern "C" byte type_142886C50;
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*Pos)(PanelSystem*, void*, int&, int&);
        void* slots4[29];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE Panel* Find(Panel* menu, const char* name)
{
    for (int i = 0; i < Count(menu); ++i)
    {
        Panel* child = Child(menu, i);
        if (child && !Compare_140466D30(child->methods->Name(child), name))
            return child;
    }
    return nullptr;
}
}

// @decomp va=0x14094a830 symbol=Loading_Scheme_14094A830 status=cleaned name=LoadingProgress::ApplySchemeSettings subsys=hud_and_rui
extern "C" void Loading_Scheme_14094A830(Loading* self, Scheme* scheme)
{
    BaseScheme_140928A40(self, scheme);
    self->methods->Paint(self, true);
    self->methods->Background(self, true);
    self->active = true;
    int texture = surface_14D40B3B0->methods->Find(surface_14D40B3B0, "vgui/loadbar_dots");
    if (texture == -1)
    {
        texture = surface_14D40B3B0->methods->Create(surface_14D40B3B0, false);
        surface_14D40B3B0->methods->SetFile(surface_14D40B3B0, texture, "vgui/loadbar_dots", 1, false);
    }
    self->texture = texture;
    auto anchor = Cast_14119FA5C(Find(self, "ProgressBarAnchor"), 0, &type_1428825B0, &type_142883478, 0);
    if (anchor)
    {
        auto panels = panels_14D40B358;
        panels->methods->Pos(panels, anchor->methods->Handle(anchor), self->x, self->y);
    }
    self->dots = Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.NumDots"));
    auto scale = scale_14D40B3A8;
    self->gap = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotGap")));
    scale = scale_14D40B3A8;
    self->dotWidth = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotWidth")));
    scale = scale_14D40B3A8;
    self->dotHeight = scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, "LoadingProgress.DotHeight")));
    if (single_142332B48->enabled)
    {
        self->dotWidth *= self->dots;
        self->dots = 1;
    }
    if (narrow_142332DC8->enabled)
    {
        self->dots *= self->dotWidth;
        self->dotWidth = 1;
    }
    self->progress = 0;
    if (self->active)
    {
        self->flags[0] = true;
        self->flags[1] = true;
        self->flags[2] = true;
        Reset_14094CDA0(self, 0, true);
        self->working = Cast_14119FA5C(Find(self, "WorkingAnim"), 0, &type_1428825B0, &type_142886C50, 0);
        if (self->working)
            self->working->methods->Show(self->working, false);
        self->next = static_cast<float>(Time_140466C00() + 0.2f);
        self->start = static_cast<float>(Time_140466C00());
    }
}
