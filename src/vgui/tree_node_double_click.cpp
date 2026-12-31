#include "tier1/keyvalues_node.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace vgui { struct TextEntry3; }

namespace
{
struct IPanel
{
    struct Vtbl
    {
        void* pad0[12];
        void (*GetSize)(IPanel*, void*, s32*, s32*); // +0x60
        void* pad1[9];
        void (*RemoveTick)(IPanel*, void*);          // +0xB0
    }* vtbl;
};
struct TreeNodeText
{
    void** vtbl;
    u8 pad08[0x764];
    u8 editing;
    u8 pad76D[0x25];
    u8 pendingEdit;
    u8 editRequested;
};

extern "C" IPanel* g_pPanel_14D40B3C0;
extern "C" void* InitKeyValueInt_140472FB0(void*, const char*, const char*, s32);
extern "C" void TextEntry_OnMouseDoublePressed(vgui::TextEntry3*, s32);
extern "C" void Panel_PostActionSignal_4c4fb0_w5g(u8*, void*);
}

// @decomp va=0x140504180 size=177 status=cleaned symbol=TreeNodeText_OnMouseDoublePressed name=TreeNodeText::OnMouseDoublePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNodeText_OnMouseDoublePressed(TreeNodeText* self, s32 code)
{
    if (self->editing)
    {
        TextEntry_OnMouseDoublePressed(reinterpret_cast<vgui::TextEntry3*>(self), code);
        return;
    }
    if (self->pendingEdit)
    {
        IPanel* p = g_pPanel_14D40B3C0;
        self->pendingEdit = 0;
        self->editRequested = 0;
        using GetVP = void* (__fastcall*)(void*);
        IPanel::Vtbl* pv = p->vtbl;
        pv->RemoveTick(PointerOps::ThroughSimd(p), reinterpret_cast<GetVP>(self->vtbl[0])(self));
    }
    void* mem = KeyValueTree::GetSystem()->Alloc(sizeof(KeyValueTree::Key));
    void* msg = mem ? InitKeyValueInt_140472FB0(mem, "MouseDoublePressed", "code", code) : nullptr;
    Panel_PostActionSignal_4c4fb0_w5g(reinterpret_cast<u8*>(self), msg);
}
