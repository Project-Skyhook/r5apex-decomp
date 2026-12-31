// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ModelSystem
{
    struct Methods
    {
        void* reserved[0xa8 / 8];
        bool (*CheckFirst)(ModelSystem*, void*);
        void* padB0[(0x128 - 0xb0) / 8];
        bool (*CheckSecond)(ModelSystem*, void*);
    }* methods;
};
struct ModelNode
{
    byte reserved[0x18];
    void* model;
    byte reserved20[8];
    s32 weight;
    byte reserved2c[0xc];
    ModelNode* next;
};
extern "C" ModelSystem* g_ModelSystem_14D413E20;
}

// @decomp va=0x140729ff0 symbol=CollectModelNodes_140729FF0 status=cleaned name=CollectModelNodes subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CollectModelNodes_140729FF0(void*, ModelNode** outNodes, u8* outFlags, s32* __restrict outTotal, ModelNode* const* head)
{
    s32 count = 0;
    *outTotal = 0;
    for (ModelNode* node = *head; node; node = node->next)
    {
        auto* modelSystem = g_ModelSystem_14D413E20;
        const bool first = modelSystem->methods->CheckFirst(modelSystem, node->model);
        modelSystem = g_ModelSystem_14D413E20;
        const bool second = modelSystem->methods->CheckSecond(modelSystem, node->model);
        if (first || second)
        {
            *outNodes = node;
            const u8 bits = (static_cast<u8>(first) * 2) | static_cast<u8>(second);
            ++count;
            *outFlags = bits;
            ++outNodes;
            *outTotal += node->weight;
            ++outFlags;
        }
    }
    return count;
}
