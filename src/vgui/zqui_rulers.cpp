#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"

namespace {
struct Label;
struct Methods
{
    void* (*Handle)(Label*);
    void* slots[4];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[168];
    void (*Content)(Label*, int&, int&);
    void* pad3[7];
    void (*Size)(Label*, bool);
    void* slots250[6];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* unused;
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Group
{
    struct Table {
        void* pad[16];
        void (*Show)(Group*, bool);
    }* methods;
    byte pad[0x48];
    Label* selected;
    byte pad2[0x38];
    Label* root;
    byte pad3[0x68];
    Label* indicator[4];
    bool rulers;
};
struct Panels
{
    struct Table {
        void* pad[2];
        void (*Position)(Panels*, void*, int, int);
        void (*Pos)(Panels*, void*, int&, int&);
        void* pad2[8];
        void (*Size)(Panels*, void*, int&, int&);
        void* pad3[6];
        void (*Absolute)(Panels*, void*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Table {
        void* pad[11];
        void (*Push)(Surface*, void*, bool);
        void (*Pop)(Surface*, void*);
        void* unused;
        void (*Color)(Surface*, int, int, int, int);
        void* unused2;
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Panels* panels_14D40B358;
extern "C" void SetSize_1404C3890(Label*, int, int);
extern "C" void SetPos_1404C37E0(Label*, int, int);
static FORCEINLINE void Bounds(Label* label, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, label->methods->Handle(label), x, y);
    panels = panels_14D40B358;
    panels->methods->Size(panels, label->methods->Handle(label), w, h);
}
static FORCEINLINE void Position(Label* label, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->Position(panels, label->methods->Handle(label), x, y);
}
static FORCEINLINE void Fill(int x, int y, int right, int bottom)
{
    auto surface = surface_14D40B3B0;
    surface->methods->Fill(surface, x, y, right, bottom);
}
}

// @decomp va=0x14048c120 symbol=Build_Rulers_14048C120 status=cleaned name=vgui::BuildGroup::DrawRulers subsys=vgui_and_input
extern "C" void Build_Rulers_14048C120(Group* self)
{
    if (!self->rulers)
        return;
    if (self->root == self->selected) {
        self->methods->Show(self, false);
        return;
    }
    self->methods->Show(self, true);
    int a, b, W, H;
    Bounds(self->root, a, b, W, H);
    int u, v;
    auto root = self->root;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, root->methods->Handle(root), u, v);
    auto control = static_cast<volatile Group*>(self)->selected;
    a -= u;
    b -= v;
    int x, y, w, h;
    Bounds(control, x, y, w, h);
    auto surface = surface_14D40B3B0;
    surface->methods->Push(surface, self->root->methods->Handle(self->root), false);
    surface_14D40B3B0->methods->Color(surface_14D40B3B0, 255, 255, 255, 255);
    Fill(0, y, x, y + 1);
    Fill(w + x, y, W, y + 1);
    Fill(0, y + h - 1, x, y + h);
    Fill(w + x, y + h - 1, W, y + h);
    Fill(x, 0, x + 1, y);
    Fill(x + w - 1, 0, x + w, y);
    Fill(x, h + y, x + 1, H);
    Fill(x + w - 1, y + h, x + w, H);
    surface = surface_14D40B3B0;
    surface->methods->Pop(surface, self->root->methods->Handle(self->root));

    char buffer[20];
    int lw, lh;
    Label* label;

    Format_14047CBE0(buffer, sizeof(buffer), "%d", x);
    Update(self->indicator[0], buffer, nullptr, 0);
    label = self->indicator[0];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[0], lw, lh);
    SetPos_1404C37E0(self->indicator[0], x / 2 - lw / 2, y - lh + 3);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[1], buffer, nullptr, 0);
    label = self->indicator[1];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[1], lw, lh);
    label = self->indicator[1];
    panels = panels_14D40B358;
    panels->methods->Size(panels, label->methods->Handle(label), lw, lh);
    Position(self->indicator[1], x - lw + 3, y / 2 - lh / 2);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[2], buffer, nullptr, 0);
    label = self->indicator[2];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[2], lw, lh);
    SetPos_1404C37E0(self->indicator[2], x + w + ((W - x - w) / 2 - lw / 2), y + h - 3);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[3], buffer, nullptr, 0);
    label = self->indicator[3];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[3], lw, lh);
    SetPos_1404C37E0(self->indicator[3], x + w, y + h + ((H - y - h) / 2 - lh / 2));
}
