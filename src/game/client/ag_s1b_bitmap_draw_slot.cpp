// Bitmap image slot paint helper resolving panel size when provided.
#include "tier0/platform.h"

namespace BitmapDrawSlotImpl
{
struct IPanelVtbl
{
    u8 m_pad00[0x60];
    void (*GetSize)(void* self, u64 vpanel, s32* w, s32* h);
};

struct IPanel
{
    IPanelVtbl* vtbl;
};

struct ImageSlot
{
    u8 m_pad00[0x28];
    s32 m_nX;     // +0x28
    s32 m_nY;     // +0x2C
    s32 m_nWide;  // +0x30
    s32 m_nTall;  // +0x34
};

extern "C" IPanel* g_pVGuiPanel_14D40B358;
extern "C" void DrawImageRect_140748560(
    ImageSlot* slot, s32 x, s32 y, s32 w, s32 h, float u, float v);
} // namespace BitmapDrawSlotImpl

using namespace BitmapDrawSlotImpl;

// @decomp va=0x140748860 symbol=BitmapImageSlot_Paint_140748860 status=cleaned name=sub_140748860 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapImageSlot_Paint_140748860(
    ImageSlot* self, u64 vpanel, float u, float v)
{
    s32 wide, tall;
    if (vpanel)
    {
        g_pVGuiPanel_14D40B358->vtbl->GetSize(g_pVGuiPanel_14D40B358, vpanel, &wide, &tall);
    }
    else
    {
        wide = self->m_nWide;
        tall = self->m_nTall;
    }

    DrawImageRect_140748560(self, self->m_nX, self->m_nY, wide, tall, u, v);
}
