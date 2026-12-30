#include "vgui/panel_access.h"
#include <string.h>

namespace
{
using namespace PanelAccess;
struct PanelService
{
    struct Methods
    {
        void* pad[19];
        void* (*GetHandle)(PanelService*, u64);
    }* methods;
};
extern "C" PanelService* g_Service_14D40B3C0;

struct Entry
{
    u64 handle;
    u16 key, group;
    byte reserved[0x3c];
};

struct Registry
{
    byte reserved[0x2a0];
    Entry* entries;
    byte pad[0x10];
    int count;
};

static FORCEINLINE Panel* Resolve(u64 handle)
{
    if (handle != ~0ull)
    {
        auto* id = g_Service_14D40B3C0->methods->GetHandle(g_Service_14D40B3C0, handle);
        if (id)
            return g_Manager_14D40B358->methods->Resolve(g_Manager_14D40B358, id, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x140487c80 symbol=RemovePanelEntry_140487C80 status=cleaned name=RemovePanelEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RemovePanelEntry_140487C80(Registry* self, Panel* target, u16 group, u16 key)
{
    for (int i = 0; i < self->count; ++i)
    {
        if (Resolve(self->entries[i].handle) == target)
        {
            Entry* entries = self->entries;
            if (entries[i].group == group && entries[i].key != key)
            {
                s64 remaining = self->count - i - 1;
                if (remaining > 0)
                    memmove(&entries[i], &entries[i + 1], size_t(remaining) * sizeof(Entry));
                --self->count;
                return;
            }
        }
    }
}
