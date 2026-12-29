#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
        byte rest[0xf0 - 0x68];
        void (*SetVisible)(Manager*, void*, bool);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;

struct Tree
{
    struct Methods
    {
        byte pad[0x8d8];
        int (*RowHeight)(Tree*, int);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x27c - 8];
    int id;
    byte pad2[0x10];
    Panel** children;
    byte pad3[0x10];
    int count;
    int reserved;
    bool expanded;
    byte pad4[0x2e0 - 0x2b1];
    Tree* tree;
    int data;
    unsigned flags;
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void SetVisible(bool shown)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetVisible(m, methods->GetHandle(this), shown);
    }
};
extern "C" void ShowNode_140505F00(Panel*, bool);
}

// @decomp va=0x140507290 symbol=LayoutNode_140507290 status=cleaned name=TreeViewItem::LayoutNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutNode_140507290(Panel* self, int& skip, int& remaining, int x, int& y)
{
    auto* manager = Manager_14D40B358;
    auto* methods = manager->methods;
    if (self->flags & 2)
    {
        methods->SetVisible(manager, self->methods->GetHandle(self), false);
        self->SetPos(x, y);
        --remaining;
    }
    else
    {
        if (!skip)
        {
            methods->SetVisible(manager, self->methods->GetHandle(self), true);
            self->SetPos(x, y);
            y += self->tree->methods->RowHeight(self->tree, self->id);
            --remaining;
        }
        else
        {
            --skip;
            methods->SetVisible(manager, self->methods->GetHandle(self), false);
        }
        x += 20;
    }

    for (int i = 0; i < self->count; ++i)
    {
        if (remaining > 0 && self->expanded)
            LayoutNode_140507290(self->children[i], skip, remaining, x, y);
        else
        {
            auto* child = self->children[i];
            child->SetVisible(false);
            for (int j = 0; j < child->count; ++j)
            {
                u64 base;
                _addcarry_u64(0, reinterpret_cast<u64>(child->children), 0, &base);
                ShowNode_140505F00(reinterpret_cast<Panel**>(base)[j], false);
            }
        }
    }
}
