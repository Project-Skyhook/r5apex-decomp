#include "tier0/platform.h"

namespace
{
struct Cache
{
    struct Methods
    {
        void* slots[14];
        void (*Flush)(Cache*, bool, bool);
        void (*Print)(Cache*, int, const char*);
    }* methods;
};

struct Command
{
    int reserved;
    int count;
    byte buffer[0x410];
    const char* section;
};
extern "C" Cache* g_DataCache_14D40B368;
}

// @decomp va=0x14023d6a0 symbol=Cache_FlushUnlocked status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_FlushUnlocked()
{
    g_DataCache_14D40B368->methods->Flush(g_DataCache_14D40B368, true, true);
}

// @decomp va=0x14023d6c0 symbol=Cache_FlushLocked status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_FlushLocked()
{
    g_DataCache_14D40B368->methods->Flush(g_DataCache_14D40B368, false, true);
}

// @decomp va=0x14023d6e0 symbol=Cache_Print status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_Print(const Command* args)
{
    const char* section = nullptr;
    if (args->count == 2)
        section = args->section;
    g_DataCache_14D40B368->methods->Print(g_DataCache_14D40B368, 1, section);
}

// @decomp va=0x14023d710 symbol=Cache_PrintLRU status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_PrintLRU(const Command* args)
{
    const char* section = nullptr;
    if (args->count == 2)
        section = args->section;
    g_DataCache_14D40B368->methods->Print(g_DataCache_14D40B368, 2, section);
}

// @decomp va=0x14023d740 symbol=Cache_PrintSummary status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_PrintSummary(const Command* args)
{
    const char* section = nullptr;
    if (args->count == 2)
        section = args->section;
    g_DataCache_14D40B368->methods->Print(g_DataCache_14D40B368, 0, section);
}

// @decomp va=0x14023d760 symbol=Cache_List status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Cache_List()
{
    g_DataCache_14D40B368->methods->Print(g_DataCache_14D40B368, 3, nullptr);
}
