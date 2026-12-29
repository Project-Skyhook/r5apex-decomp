#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::Layout.
// ---------------------------------------------------------------------------

namespace
{
struct Viewport
{
    struct Methods
    {
        void* slots[47];
        void* (*Parent)(Viewport*);
    }* methods;
};
struct ClientMode
{
    struct Methods
    {
        void* slots[41];
        void (*LayoutGui)(ClientMode*, void*);
    }* methods;
    void* reserved;
    Viewport* viewport;
    u64 state;
    int width, height;
};
struct Panel
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(Panel*, void*, int&, int&);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* slots[187];
        bool (*IsActive)(Engine*);
    }* methods;
};
extern "C" Panel* g_Panel_14D40B358;
extern "C" Engine* g_Engine_14D40B3B0;
extern "C" void SetBounds_1404C3930(Viewport*, int, int, int, int);
}

// @decomp va=0x1405cdb40 symbol=Layout_1405CDB40 status=cleaned name=ClientModeShared::Layout subsys=client_entities
extern "C" DECOMP_NOINLINE void Layout_1405CDB40(ClientMode* mode, bool force)
{
    void* parent = mode->viewport->methods->Parent(mode->viewport);
    if (!parent)
        return;
    int width, height;
    g_Panel_14D40B358->methods->GetSize(g_Panel_14D40B358, parent, width, height);
    bool changed = width != mode->width || height != mode->height;
    bool skip = g_Engine_14D40B3B0 && !g_Engine_14D40B3B0->methods->IsActive(g_Engine_14D40B3B0);
    SetBounds_1404C3930(mode->viewport, 0, 0, width, height);
    if ((changed && !skip) || force)
        mode->methods->LayoutGui(mode, parent);
}
