#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include <intrin.h>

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
        methods = reinterpret_cast<Panel::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(methods))));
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
