// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

static FORCEINLINE int Get(KeyValues* keys, const char* name, int fallback = 0)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}

struct Panels
{
    struct Table
    {
        void* pad[3];
        void (*Pos)(Panels*, void*, int&, int&);
        void* gap[8];
        void (*Size)(Panels*, void*, int&, int&);
    }* methods;
};
struct Manager
{
    struct Table
    {
        void* pad[15];
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Manager* manager_14D40B3A8;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[25];
        int (*Scheme)(Panel*);
        bool (*Proportional)(Panel*);
        void* gap[18];
        Panel* (*Parent)(Panel*);
    }* methods;
    byte pad[0xe4];
    short x, y, dx, dy;
    byte gap[6];
    byte corner : 4;
    byte gap2[5];
    byte resize : 4;
    FORCEINLINE void Size(int& w, int& h)
    {
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, methods->Handle(this), w, h);
    }
};
static FORCEINLINE void Override(Panel* self, KeyValues* keys, const char* name, int& offset)
{
    if (FindKey_1404744E0(keys, name, false))
    {
        auto manager = manager_14D40B3A8;
        offset = manager->methods->Scale(manager, self->methods->Scheme(self), Get(keys, name));
    }
}
}

// @decomp va=0x1404C9D50 symbol=Panel_Resize_1404C9D50 status=cleaned name=vgui::Panel::ApplyAutoResizeSettings subsys=vgui_and_input
extern "C" void Panel_Resize_1404C9D50(Panel* self, KeyValues* keys)
{
    int x, y, w, h;
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, self->methods->Handle(self), x, y);
    self->Size(w, h);
    int resize = Get(keys, "AutoResize");
    int corner = Get(keys, "PinCorner", 10);
    int pw = w, ph = h;
    auto parent = self->methods->Parent(self);
    if (parent)
        parent->Size(pw, ph);
    int px = 0, py = 0, dx = 0, dy = 0;
    switch (corner)
    {
    case 0:
        px = x; py = y;
        dx = x - pw + w; dy = y - ph + h;
        break;
    case 1:
        px = w - pw + x; py = y;
        dx = x; dy = y - ph + h;
        break;
    case 2:
        px = x; py = h - ph + y;
        dx = x - pw + w; dy = y;
        break;
    case 3:
        px = w - pw + x; py = h - ph + y;
        dx = x; dy = y;
        break;
    }
    if (self->methods->Proportional(self))
    {
        Override(self, keys, "PinnedCornerOffsetX", px);
        Override(self, keys, "PinnedCornerOffsetY", py);
        Override(self, keys, "UnpinnedCornerOffsetX", dx);
        Override(self, keys, "UnpinnedCornerOffsetY", dy);
    }
    else
    {
        px = Get(keys, "PinnedCornerOffsetX", px);
        py = Get(keys, "PinnedCornerOffsetY", py);
        dx = Get(keys, "UnpinnedCornerOffsetX", dx);
        dy = Get(keys, "UnpinnedCornerOffsetY", dy);
    }
    self->corner = corner;
    self->resize = resize;
    self->x = px;
    self->y = py;
    self->dx = resize ? dx : 0;
    self->dy = resize ? dy : 0;
}
