// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Table
    {
        void* unused[4];
        void (*Update)(Panel*);
        bool (*NeedsUpdate)(Panel*);
        void* reserved[3];
        bool (*HasInput)(Panel*);
        void* pad[2];
        bool (*IsVisible)(Panel*);
    }* table;
};
struct Viewport
{
    struct Table
    {
        void* reserved;
        void (*ShowPanel)(Viewport*, Panel*, bool);
    }* table;
};
struct Animation
{
    byte reserved[0x27b];
    bool enabled;
};
struct Root
{
    struct Table { void* (*GetVPanel)(Root*); }* table;
    byte pad[0x2d0 - 8];
    Viewport view;
    byte pad1[0x328 - 0x2d8];
    Panel** panels;
    size_t capacity, grow;
    int count;
    byte pad2[12];
    Panel* active;
    Panel* previous;
    void* reserved;
    Animation* animation;
    int width, height;
};
struct Manager
{
    struct Table
    {
        void* pad[12];
        void (*GetSize)(Manager*, void*, int&, int&);
        void* reserved[71];
        void (*MoveToFront)(Manager*, void*);
    }* table;
};
struct Setting
{
    byte reserved[0x6c];
    int value;
};
extern "C" Root* g_Root_1693BCEA8;
extern "C" Manager* g_Panels_14D40B358;
extern "C" Setting* g_Animation_142346968;
extern "C" void BaseThink_1404C6A70(Root*);
}

// @decomp va=0x140a6cfc0 size=356 symbol=ViewportThink_140A6CFC0 status=cleaned name=FullscreenViewport::vfunc_106 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ViewportThink_140A6CFC0(Root* self)
{
    if (self->active && !self->active->table->IsVisible(self->active))
    {
        if (self->previous)
        {
            if (self->previous->table->HasInput(self->previous))
            {
                self->active = self->previous;
                self->view.table->ShowPanel(&self->view, self->active, true);
            }
            else
                self->active = nullptr;
            self->previous = nullptr;
        }
        else
            self->active = nullptr;
    }

    Manager* panels = g_Panels_14D40B358;
    Setting* setting = g_Animation_142346968;
    bool enabled = setting->value != 0;
    Animation* animation = self->animation;
    _WriteBarrier();
    animation->enabled = enabled;
    Manager* current = panels;
    current->table->MoveToFront(current, self->table->GetVPanel(self));
    for (int i = 0; i < self->count; ++i)
    {
        Panel* p = self->panels[i];
        if (p && p->table->NeedsUpdate(p) && p->table->IsVisible(p))
            p->table->Update(p);
    }

    int width, height;
    panels = g_Panels_14D40B358;
    void* root = g_Root_1693BCEA8->table->GetVPanel(g_Root_1693BCEA8);
    panels->table->GetSize(panels, root, width, height);
    if (self->width != width || self->height != height)
    {
        self->width = width;
        self->height = height;
    }
    BaseThink_1404C6A70(self);
}
