#include "tier1/utl_buffer_purge.h"

namespace
{
struct Link
{
    void* data;
    int previous;
    int next;
};

struct GraphPanel
{
    byte reserved[0x280];
    BufferCleanup::Buffer linkStorage;
    int head, tail, firstFree, linkCount;
    int reserved2, lastAllocated;
    byte reserved3[0x28];
    BufferCleanup::Buffer sampleStorage;
    int sampleCount;
    byte reserved4[0xc];
};
static_assert(sizeof(GraphPanel) == 0x300, "GraphPanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404a84e0 symbol=DeleteGraphPanel_1404A84E0 status=cleaned name=vgui::GraphPanel::DeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE GraphPanel* DeleteGraphPanel_1404A84E0(GraphPanel* panel, unsigned flags)
{
    panel->sampleCount = 0;
    BufferCleanup::Purge(panel->sampleStorage);
    BufferCleanup::Purge(panel->sampleStorage);
    if (panel->lastAllocated != -1)
    {
        int index = panel->head;
        if (index != -1)
        {
            do
            {
                auto& link = static_cast<Link*>(panel->linkStorage.data)[index];
                int next = static_cast<Link*>(panel->linkStorage.data)[index].next;
                link.previous = index;
                link.next = next == -1 ? panel->firstFree : next;
                index = next;
            } while (index != -1);
        }
        if (panel->head != -1)
            panel->firstFree = panel->head;
        panel->head = -1;
        panel->tail = -1;
        panel->linkCount = 0;
    }
    BufferCleanup::Purge(panel->linkStorage);
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
