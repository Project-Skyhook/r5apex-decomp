#include "engine/fixed_memory_large.h"

// @decomp va=0x1402a0f60 symbol=GrowFixedMemory24_1402A0F60 status=cleaned name=GrowFixedMemory24_1402A0F60 subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowFixedMemory24_1402A0F60(void*, s64 requested)
{
    if (requested > 0)
        GrowBlocks<24>(&g_storage_16069FC30, requested);
}

// @decomp va=0x1402a1150 symbol=GrowFixedMemory112_1402A1150 status=cleaned name=GrowFixedMemory112_1402A1150 subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowFixedMemory112_1402A1150(FixedMemory* self, s64 requested)
{
    GrowBlocks<112>(self, requested);
}
