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
        byte pad[0x138 - 8];
        bool (*IsVisible)(Panel*);
        byte gap1[0x788 - 0x140];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3b8 - 8];
    Panel* left;
    Panel* right;
    Panel* label;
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
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
extern "C" void Layout_1404A5900(Panel*);
}

// @decomp va=0x1404be5d0 symbol=PerformLayout_1404BE5D0 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404BE5D0(Panel* self)
{
    // Width and height queries also write the unused axis. Keep the
    // temporary pairs separate when two calls feed the same position.
    struct Measurements
    {
        int a, b, w, currentW, currentH, rightH, leftW, h;
        int c, d, leftH, y, e, f;
    } m;
    int x, width, height;
    self->methods->GetClientArea(self, x, m.y, width, height);
    width += x;
    height += m.y;
    self->GetSize(m.w, m.h);
    self->left->GetSize(m.currentW, m.currentH);
    self->left->methods->GetContentSize(self->left, m.leftW, m.leftH);
    m.leftW += 10;
    if (m.currentW > m.leftW) m.leftW = m.currentW;
    m.leftH += 10;
    if (m.currentH > m.leftH) m.leftH = m.currentH;
    self->left->SetSize(m.leftW, m.leftH);

    int rightW = 0;
    m.rightH = 0;
    if (self->right->methods->IsVisible(self->right))
    {
        self->right->GetSize(m.currentW, m.currentH);
        self->right->methods->GetContentSize(self->right, rightW, m.rightH);
        rightW += 10;
        if (m.currentW > rightW) rightW = m.currentW;
        m.rightH += 10;
        if (m.currentH > m.rightH) m.rightH = m.currentH;
        self->right->SetSize(rightW, m.rightH);
    }

    m.w = m.w > self->label->Width(m.b, m.c) + 100 ? m.w : self->label->Width(m.a, m.d) + 100;
    int minimum = 2 * (m.leftW + rightW) + 30;
    if (m.w <= minimum) m.w = minimum;
    self->SetSize(m.w, m.h);
    self->GetSize(m.w, m.h);
    self->label->SetPos(
        x + (width / 2 - self->label->Width(m.a, m.d) / 2), m.y + 5);

    if (!self->right->methods->IsVisible(self->right))
    {
        self->left->SetPos(
            x + (width / 2 - self->left->Width(m.b, m.c) / 2),
            height - self->left->Height(m.d, m.a) - 15);
    }
    else
    {
        self->left->SetPos(
            x + (width / 4 - self->left->Width(m.b, m.e) / 2),
            height - self->left->Height(m.d, m.a) - 15);
        self->right->SetPos(
            x + (3 * width / 4 - self->left->Width(m.a, m.e) / 2),
            height - self->left->Height(m.f, m.c) - 15);
    }

    Layout_1404A5900(self);
    self->GetSize(m.w, m.h);
}
