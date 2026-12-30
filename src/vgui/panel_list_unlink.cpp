#include "tier1/utlindexedlist.h"

namespace vgui
{
struct LLNode40
{
    u8  data[0x20];
    u16 prev;
    u16 next;
    u8  pad[0x04];
};
static_assert(sizeof(LLNode40) == 0x28, "LLNode40");

struct PanelList : CUtlIndexedList<LLNode40>
{
    void Unlink(u16 elem);
};

// @decomp va=0x14052ef90 symbol=?Unlink@PanelList@vgui@@QEAAXG@Z status=cleaned name=vgui::PanelList::Unlink subsys=vgui_and_input
DECOMP_NOINLINE void PanelList::Unlink(u16 elem)
{
    UnlinkIndex(elem);
}
}
