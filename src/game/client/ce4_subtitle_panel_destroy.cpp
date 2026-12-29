#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CSubtitlePanel::vfunc_37 (SubtitlePanel_Destroy).
// ---------------------------------------------------------------------------

namespace
{
struct SubtitlePanel
{
    byte reserved[0x2a0];
    void* entries;
    size_t allocated;
    intptr_t growSize;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Panel_Destroy_1404C3050(SubtitlePanel*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140746c80 symbol=SubtitlePanel_Destroy_140746C80 status=cleaned name=CSubtitlePanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE SubtitlePanel* SubtitlePanel_Destroy_140746C80(SubtitlePanel* panel, unsigned flags)
{
    if (panel->growSize >= 0)
    {
        if (panel->entries)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            allocator->methods->Free(allocator, panel->entries);
            panel->entries = nullptr;
        }
        panel->allocated = 0;
    }
    Panel_Destroy_1404C3050(panel);
    if (flags & 1)
        SizedDelete_14117FCF0(panel, 0x420);
    return panel;
}

