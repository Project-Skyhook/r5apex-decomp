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
        void* skip[8];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    byte pad[0x3d8 - 8];
    Panel* header;
    Panel* title;
    Panel* divider;
    struct Holder { byte pad[0x28]; Panel* view; }* body;
    Panel* left;
    Panel* right;
    Panel* middle;
    Panel* option;
    Panel* row;
    Panel* group;
    Panel* spare;
    Panel* end;
    byte gap[0x558 - 0x438];
    Panel* first;
    Panel* second;
    Panel* high;
    Panel* low;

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
    // The identity conversions keep neighboring coordinate calculations separate.
    FORCEINLINE void Position(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), _mm_cvtsi128_si32(_mm_cvtsi32_si128(x)), y);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
extern "C" void Layout_1404A5900(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
}

// @decomp va=0x140493290 symbol=PerformLayout_140493290 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_140493290(Panel* self)
{
    Layout_1404A5900(self);
    int w, h;
    // Width and height queries write two outputs even when only one is used.
    // Keep the scratch storage separate for nested measurements.
    struct Sizes
    {
        int spareW, headerW, groupH, optionH, spareH, rowW;
    } m;
    self->GetSize(w, h);
    int top;
    int y;
    int x;
    int option;

    {
        int a, b;
        SetBounds_1404C3930(self->title, 16, 40, w - 32, self->header->Height(m.headerW, a));
        top = self->header->Height(m.spareW, b) + 44;
    }
    {
        int a, b;
        SetBounds_1404C3930(self->header, 16, top, w - 32, self->header->Height(m.headerW, a));
        top += self->header->Height(m.spareW, b) + 4;
        self->body->view->SetPos(16, top);
        self->body->view->SetSize(w - 32, h - top - 145);
        y = h - 16;
    }
    {
        int a, b;
        int group = self->group->Width(a, m.groupH);
        option = self->option->Width(b, m.optionH);
        x = (self->end->Width(m.spareW, m.spareH) + option) + (group + 28);
        y -= self->right->Height(m.rowW, m.headerW);
    }
    {
        int a, b;
        x -= self->right->Width(a, b);
        self->right->SetPos(x, y);
    }
    {
        int a, b;
        x -= self->middle->Width(a, b) + 6;
        self->middle->SetPos(x, y);
    }
    {
        int a, b;
        self->left->SetPos(x - self->left->Width(a, b) - 6, y);
    }
    {
        int a, b;
        y -= self->divider->Height(b, a) + 8;
        SetBounds_1404C3930(self->divider, 16, y, w - 32, 2);
    }
    {
        int a, b;
        y -= self->group->Height(b, a) + 8;
        self->first->SetPos(16, y);
        self->second->SetPos(166, y);
        y -= 26;
        self->row->SetPos(16, y);
    }
    {
        int a, b;
        x = self->row->Width(a, b) + 22;
        self->low->SetPos(x, y);
    }
    {
        int a, b;
        self->low->SetSize(64, self->row->Height(m.rowW, a));
        self->high->Position(self->low->Width(b, m.spareH) + x + 6, y);
    }
    {
        int a, b;
        self->high->SetSize(64, self->row->Height(m.rowW, a));
        y -= self->group->Height(m.spareH, b) + 8;
        self->group->SetPos(16, y);
    }
    {
        int a, b;
        x = self->group->Width(a, b) + 22;
        self->option->SetPos(x, y);
    }
    {
        int a, b;
        int rightX = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->option->Width(a, b))) + x + 6;
        auto* panel = self->end;
        auto* manager = Manager_14D40B358;
        auto* methods = manager->methods;
        methods->SetPos(manager, panel->methods->GetHandle(panel), rightX, y);
    }
}
