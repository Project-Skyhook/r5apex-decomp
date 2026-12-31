#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[0x128/8];
        void (*Destroy)(Panel*, int);
        void* gap[(0x840-0x130)/8];
        bool (*Initialize)(Panel*, void*, void*);
    }* methods;
    byte pad[0x2d0-8];
    int index;
};
extern "C" Panel* Panel_Construct_14074ED00(void* mem, void* parent);
extern "C" Panel::Methods g_Methods_1413FC2E0;
extern "C" void BaseInit_14049E5B0(Panel*, void*, void*);
}

// @decomp va=0x140709370 symbol=CreatePanel_140709370 status=cleaned name=CreatePanel subsys=client_entities
extern "C" Panel* CreatePanel_140709370(void*, void* arg, void* context, void* data, void* parent)
{
    auto* panel = static_cast<Panel*>(MemAlloc_Get()->AllocImpl(0x2d8));
    if (panel)
    {
        BaseInit_14049E5B0(panel, parent, arg);
        auto* methods = &g_Methods_1413FC2E0;
        methods = PointerOps::ThroughSimd(methods);
        panel->methods = methods;
        static_cast<volatile Panel*>(panel)->index = -1;
        if (!methods->Initialize(panel, context, data))
        {
            panel->methods->Destroy(panel, 1);
            return nullptr;
        }
        return panel;
    }
    return nullptr;
}

// @decomp va=0x1407a1960 symbol=PanelFactory_CreatePanel_1407A1960 status=cleaned name=CPanelFactory::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* PanelFactory_CreatePanel_1407A1960(
    void*, void*, void* arg1, void* arg2, void* parent)
{
    void* mem = PointerOps::ThroughCarry(MemAlloc_Get()->AllocImpl(0x318));
    Panel* panel = mem ? Panel_Construct_14074ED00(mem, parent) : nullptr;
    if (panel && !panel->methods->Initialize(panel, arg1, arg2))
    {
        panel->methods->Destroy(panel, 1);
        panel = nullptr;
    }
    return panel;
}
