#include <cstring>
#include "tier0/platform.h"

namespace {
struct Color { u8 rgba[4]; };
struct Panel { virtual void* GetVPanel() = 0; };
struct PanelService { const void* const* methods; };
using GetPair = void (*)(PanelService*, void*, int*, int*);
}

extern "C" PanelService* g_PanelService_14D40B358;

extern "C" void DrawRoundedPanel_14074D740(unsigned color, int width, int height);

// @decomp va=0x14074db50 symbol=LoadingDiscPanel_PaintBackground status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDiscPanel_PaintBackground(Panel* panel)
{
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int width, height;
    reinterpret_cast<GetPair>(methods[12])(service, handle, &width, &height);
    Color black;
    black.rgba[0] = 0;
    black.rgba[1] = 0;
    black.rgba[2] = 0;
    black.rgba[3] = 255;
    unsigned packed;
    memcpy(&packed, &black, sizeof(packed));
    DrawRoundedPanel_14074D740(packed, width, height);
}
