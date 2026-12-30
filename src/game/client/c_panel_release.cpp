#include "tier0/platform.h"

namespace
{
struct PanelEntry
{
    void* panel;
    byte reserved[32];
};
}

extern "C" PanelEntry g_Panels_1646E4688[];
extern "C" void ReleasePanel_14071C970(u32 index);

// @decomp va=0x14071c810 symbol=ReleasePanelHandle_14071C810 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleasePanelHandle_14071C810(void*, u32 handle)
{
    u32 index = handle & 0xfff;
    if (handle < 0xfffffffeu && g_Panels_1646E4688[index].panel)
        ReleasePanel_14071C970(index);
}
