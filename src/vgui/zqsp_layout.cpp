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
        byte pad[0x788 - 8];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3b8 - 8];
    Panel* left;
    byte gap[0x400 - 0x3c0];
    Panel* right;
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
extern "C" void PerformLayout_1404BE5D0(Panel*);
}

// @decomp va=0x1404d8750 symbol=PerformLayout_1404D8750 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404D8750(Panel* self)
{
    PerformLayout_1404BE5D0(self);
    struct Measurements
    {
        int contentH, y, currentW, currentH, panelH, panelW;
        int leftH, leftW, rightH;
        int leftOtherW, leftOtherH, rightOtherW;
    } m;
    self->GetSize(m.panelW, m.panelH);
    int x, width, height;
    self->methods->GetClientArea(self, x, m.y, width, height);
    width += x;
    height += m.y;

    int contentW;
    self->right->GetSize(m.currentW, m.currentH);
    self->right->methods->GetContentSize(self->right, contentW, m.contentH);
    contentW += 10;
    if (m.currentW > contentW) contentW = m.currentW;
    m.contentH += 10;
    if (m.currentH > m.contentH) m.contentH = m.currentH;
    self->right->SetSize(contentW, m.contentH);
    self->GetSize(m.panelW, m.panelH);
    self->left->SetPos(
        x + (width / 2 - self->left->Width(m.leftW, m.leftOtherH)) - 1,
        height - self->left->Height(m.leftOtherW, m.leftH) - 15);
    self->right->SetPos(
        x + width / 2 + 16,
        height - self->right->Height(m.rightOtherW, m.rightH) - 15);
}
