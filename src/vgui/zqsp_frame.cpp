#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* skip[8];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
        void* gap[4];
        void (*SetZPos)(Manager*, void*, int);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad[0xd8 - 8];
        bool (*IsProportional)(Panel*);
        byte pad1[0x138 - 0xe0];
        bool (*IsVisible)(Panel*);
        byte pad2[0x208 - 0x140];
        void (*MoveToFront)(Panel*);
        byte pad3[0x918 - 0x210];
        int (*Edge)(Panel*);
        int (*Corner)(Panel*);
        int (*Grip)(Panel*);
        int (*TitleHeight)(Panel*);
    }* methods;
    byte pad[0x300 - 8];
    Panel* top;
    Panel* bottom;
    Panel* left;
    Panel* right;
    Panel* topLeft;
    Panel* topRight;
    Panel* bottomLeft;
    Panel* bottomRight;
    Panel* title;
    Panel* minimize;
    Panel* maximize;
    Panel* restore;
    Panel* close;
    Panel* menu;
    byte gap[0x39d - 0x370];
    byte flags;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void SetZPos(int z)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetZPos(m, methods->GetHandle(this), z);
    }
    FORCEINLINE void Front() { methods->MoveToFront(this); }
    FORCEINLINE bool Visible() { return methods->IsVisible(this); }
    FORCEINLINE int TitleHeight() { return methods->TitleHeight(this); }
};
struct Surface
{
    struct Methods
    {
        void* pad[53];
        void (*GetScreenSize)(Surface*, int&, int&);
        byte gap[0x3b0 - 0x1b0];
        void (*GetProportionalBase)(Surface*, int&, int&);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
extern "C" void Layout_14049EBC0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void UpdateButton_1404A5340(Panel*, Panel*);
}

// @decomp va=0x1404a5900 symbol=Layout_1404A5900 status=cleaned name=Frame_PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Layout_1404A5900(Panel* self)
{
    Layout_14049EBC0(self);
    int w, h;
    self->GetSize(w, h);
    int edge = self->methods->Edge(self);
    int corner = self->methods->Corner(self);
    int span = 2 * corner;
    int grip = self->methods->Grip(self);
    SetBounds_1404C3930(self->top, corner, 0, w - span, edge);
    SetBounds_1404C3930(self->left, 0, corner, edge, h - span);
    SetBounds_1404C3930(self->topLeft, 0, 0, corner, corner);
    SetBounds_1404C3930(self->topRight, w - corner, 0, corner, corner);
    SetBounds_1404C3930(self->bottomLeft, 0, h - corner, corner, corner);
    SetBounds_1404C3930(self->bottom, corner, h - edge, w - grip - corner, edge);
    SetBounds_1404C3930(self->right, w - edge, corner, edge, h - grip - corner);
    SetBounds_1404C3930(self->bottomRight, w - grip, h - grip, grip, grip);

    self->title->SetSize(w - 10, self->TitleHeight());
    self->title->SetZPos(-1);
    self->top->Front();
    self->bottom->Front();
    self->left->Front();
    self->right->Front();
    self->topLeft->Front();
    self->topRight->Front();
    self->bottomLeft->Front();
    self->bottomRight->Front();
    self->maximize->Front();
    self->menu->Front();
    self->minimize->Front();
    self->restore->Front();

    int menuH = self->TitleHeight() - 5;
    int menuW = self->TitleHeight() - 5;
    SetBounds_1404C3930(self->menu, 7, 8, menuW, menuH);

    float scale = 1.0f;
    if (self->methods->IsProportional(self))
    {
        int sw, sh, bw, bh;
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, sw, sh);
        Surface_14D40B3B0->methods->GetProportionalBase(Surface_14D40B3B0, bw, bh);
        scale = float(sh) / float(bh);
    }

    int step = int(20.0f * scale);
    int offset = step;
    int y = int(8.0f * scale);
    if (self->flags & 8) y = int(3.0f * scale);
    int margin = int(5.0f * scale);
    if (self->close->Visible())
    {
        self->close->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->close);
        self->close->SetZPos(1);
    }
    if (self->restore->Visible())
    {
        self->restore->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->restore);
    }
    if (self->maximize->Visible())
    {
        self->maximize->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->maximize);
    }
    if (self->minimize->Visible())
    {
        self->minimize->SetPos(w - margin - offset, y);
        UpdateButton_1404A5340(self, self->minimize);
    }
}
