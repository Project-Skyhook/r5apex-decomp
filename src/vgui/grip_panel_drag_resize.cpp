#include "tier0/index_bits.h"
// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots1[4];
        void (*Repaint)(Panel*);
        void* slots6[66];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slots73[202];
        bool (*IsResizable)(Panel*);
        void* slots276[12];
        bool (*IsScreenClampEnabled)(Panel*);
        void* slots289[7];
        void (*SetBounds)(Panel*, int, int, int, int);
    }* methods;
};
struct GripPanel
{
    byte reserved[0x278];
    Panel* frame;
    int directionX, directionY;
    int reserved2;
    int startX, startY, width, height;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* slots1[3];
        void (*GetMinimumSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404a2360 symbol=GripPanel_DragResize_1404A2360 status=cleaned name=GripPanel::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GripPanel_DragResize_1404A2360(GripPanel* grip, int deltaX, int deltaYInput)
{
    unsigned deltaYBits;
    _addcarry_u32(0, static_cast<unsigned>(deltaYInput), 0, &deltaYBits);
    int deltaY = static_cast<int>(deltaYBits);
    if (!grip->frame->methods->IsResizable(grip->frame))
        return;
    auto frame = grip->frame;
    int x = grip->startX;
    int yInput = grip->startY;
    unsigned yBits;
    _addcarry_u32(0, static_cast<unsigned>(yInput), 0, &yBits);
    int y = static_cast<int>(yBits);
    int width = grip->width;
    int height = grip->height;

    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    int minWidth, minHeight;
    methods->GetMinimumSize(manager, frame->methods->Handle(frame), &minWidth, &minHeight);
    const int directionX = grip->directionX;
    width += directionX * deltaX;
    if (directionX == -1)
    {
        if (width < minWidth)
        {
            deltaX = grip->width - minWidth;
        }
        x += deltaX;
    }
    const int directionY = grip->directionY;
    height += directionY * deltaY;
    if (directionY == -1)
    {
        if (height < minHeight)
        {
            deltaY = grip->height - minHeight;
        }
        y += deltaY;
    }

    if (grip->frame->methods->IsScreenClampEnabled(grip->frame))
    {
        const int zero = 0;
        x = IndexOps::ThroughCarry(x >= 0 ? x : zero);
        y = IndexOps::ThroughCarry(y >= 0 ? y : zero);
        int screenWidth, screenHeight;
        g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
        frame = grip->frame;
        manager = g_PanelManager_14D40B358;
        methods = manager->methods;
        int frameWidth, frameHeight;
        methods->GetSize(manager, frame->methods->Handle(frame), &frameWidth, &frameHeight);
        if (x + frameWidth > screenWidth)
            x = screenWidth - frameWidth;
        if (y + frameHeight > screenHeight)
            y = screenHeight - frameHeight;
    }
    grip->frame->methods->SetBounds(grip->frame, x, y, width, height);
    grip->frame->methods->InvalidateLayout(grip->frame, false, false);
    grip->frame->methods->Repaint(grip->frame);
}
