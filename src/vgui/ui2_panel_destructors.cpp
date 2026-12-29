// Source Engine vgui: vgui::BaseTooltip::DeleteBaseTooltip, vgui::VPanel::DeleteVPanel, and vgui::TreeNodeText::DeleteTreeNodeText helpers.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct BaseTooltip
{
    void** methods;
    void* panel;
    Vector text;
    byte state[0x10];
};

struct VPanel
{
    void** methods;
    Vector children;
    byte state[0xa8];
};

struct TreeNodeText
{
    byte textEntry[0x770];
    BufferCleanup::Buffer text;
    u64 length;
    byte state[0x18];
};

static_assert(sizeof(BaseTooltip) == 0x40, "BaseTooltip size");
static_assert(sizeof(VPanel) == 0xd0, "VPanel size");
static_assert(sizeof(TreeNodeText) == 0x7a8, "TreeNodeText size");

extern "C" void* g_TooltipMethods_14138FE00[];
extern "C" void* g_VPanelMethods_141398AE0[];
extern "C" void DestroyTextEntry_1404EF9C0(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140501df0 symbol=DeleteBaseTooltip_140501DF0 status=cleaned name=vgui::BaseTooltip::DeleteBaseTooltip subsys=vgui_and_input
extern "C" DECOMP_NOINLINE BaseTooltip* DeleteBaseTooltip_140501DF0(BaseTooltip* tooltip, unsigned flags)
{
    tooltip->methods = g_TooltipMethods_14138FE00;
    tooltip->text.Destroy();
    if (flags & 1)
        Delete_14117FCF0(tooltip, sizeof(*tooltip));
    return tooltip;
}

// @decomp va=0x14052a490 symbol=DeleteVPanel_14052A490 status=cleaned name=vgui::VPanel::DeleteVPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE VPanel* DeleteVPanel_14052A490(VPanel* panel, unsigned flags)
{
    panel->methods = g_VPanelMethods_141398AE0;
    panel->children.Destroy();
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}

// @decomp va=0x1405045c0 symbol=DeleteTreeNodeText_1405045C0 status=cleaned name=vgui::TreeNodeText::DeleteTreeNodeText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeNodeText* DeleteTreeNodeText_1405045C0(TreeNodeText* text, unsigned flags)
{
    text->length = 0;
    BufferCleanup::Purge(text->text);
    DestroyTextEntry_1404EF9C0(text);
    if (flags & 1)
        Delete_14117FCF0(text, sizeof(*text));
    return text;
}
