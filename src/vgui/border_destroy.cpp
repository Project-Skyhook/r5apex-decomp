#include "tier0/pointer_bits.h"
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Border
{
    void** methods;
    BufferCleanup::Buffer lines;
    int lineCount;
    void* comparator;
    BufferCleanup::Buffer indices;
    unsigned reserved[2];
    int freeHead;
    int lastAllocated;
};

extern "C" void* g_BorderMethods_141398350[];
extern "C" void* g_BaseBorderMethods_141399878[];
extern "C" void TreeRemoveAll_14052D370(void*);
}

// @decomp va=0x140522cb0 symbol=DestroyBorder_140522CB0 status=cleaned name=DestroyBorder subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyBorder_140522CB0(Border* __restrict border)
{
    border->methods = g_BorderMethods_141398350;
    TreeRemoveAll_14052D370(&border->comparator);
    border->freeHead = -1;
    BufferCleanup::Purge(border->indices);
    border->lastAllocated = -1;
    BufferCleanup::Purge(border->indices);
    border->lineCount = 0;
    BufferCleanup::Purge(border->lines);
    BufferCleanup::Purge(PointerOps::ThroughCarry(border)->lines);
    border->methods = g_BaseBorderMethods_141399878;
}
