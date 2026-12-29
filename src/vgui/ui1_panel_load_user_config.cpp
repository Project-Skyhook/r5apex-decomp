// Source Engine vgui: Panel_LoadUserConfig implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[98];
        void (*ApplyUserConfig)(Panel*, void*);
    }* methods;
    byte reserved[0x2b8];
    char* dialogName;
    int dialogId;
};
struct System
{
    struct Methods
    {
        void* slots[16];
        void* (*GetUserConfigFileData)(System*, const char*, int);
    }* methods;
};
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
        void* slots[3];
        void (*Free)(MemAlloc*, void*);
    }* methods;
};
extern "C" System* g_System_14D40B370;
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE MemAlloc* Allocator()
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    return allocator;
}
}

// @decomp va=0x14049f230 symbol=Panel_LoadUserConfig_14049F230 status=cleaned name=Panel_LoadUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_LoadUserConfig_14049F230(Panel* panel, const char* dialogName, int dialogId)
{
    auto config = g_System_14D40B370->methods->GetUserConfigFileData(g_System_14D40B370, dialogName, dialogId);
    auto oldName = panel->dialogName;
    auto allocator = Allocator();
    allocator->methods->Free(allocator, oldName);
    ptrdiff_t size = strlen(dialogName) + 1;
    allocator = Allocator();
    auto name = static_cast<char*>(allocator->methods->Allocate(allocator, size));
    panel->dialogName = name;
    Strncpy_1411BD6D0(name, dialogName, size);
    if (size > 0)
        name[size - 1] = 0;
    panel->dialogId = dialogId;
    if (config)
        panel->methods->ApplyUserConfig(panel, config);
}
