// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[0x170 / 8];
        void* (*Parent)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[2];
        void (*SetPosition)(PanelManager*, void*, int, int);
        void* slots1[8];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

}

// @decomp va=0x140749080 symbol=LayoutCenterStringLabel_140749080 status=cleaned name=LayoutCenterStringLabel subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutCenterStringLabel_140749080(Panel* self)
{
    if (!self->methods->Parent(self))
        return;
    int height, width;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, self->methods->Parent(self), &width, &height);

    int labelHeight = int(height * 0.3);
    int labelWidth = width;
    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    methods->SetSize(manager, self->methods->Handle(self), labelWidth, labelHeight);

    int y = int(height * 0.35 - labelHeight / 2);
    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    methods->SetPosition(manager, self->methods->Handle(self), 0, y);
}
