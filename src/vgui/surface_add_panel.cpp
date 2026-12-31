#include "tier0/pointer_bits.h"
#include <new>
#include "tier0/platform.h"
#include "tier1/utlvector.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[7];
        void (*SetPopup)(Panel*, bool);
        void* pad[45];
        void (*SetKeyboardInput)(Panel*, bool);
        void (*SetMouseInput)(Panel*, bool);
    }* methods;
};
struct PanelSystem
{
    struct Methods
    {
        void* reserved[32];
        void (*SetParent)(PanelSystem*, Panel*, Panel*);
        void* pad[6];
        Panel* (*GetParent)(PanelSystem*, Panel*);
        void* extra[3];
        bool (*IsPopup)(PanelSystem*, Panel*);
    }* methods;
};
using List = CUtlVector<Panel*>;
struct Surface
{
    byte state[0xc0];
    Panel* embedded;
    byte reserved[8];
    List popups;
};
extern "C" PanelSystem* g_System_14D40B358;
extern "C" void UtlVec8_AddToTail(List*);
extern "C" void MovePopupToFront_140548570(Surface*, Panel*);

static FORCEINLINE void CreatePopup(Surface* self, Panel* panel, bool mouse, bool keyboard)
{
    if (!g_System_14D40B358->methods->GetParent(g_System_14D40B358, panel))
        g_System_14D40B358->methods->SetParent(g_System_14D40B358, panel, self->embedded);
    panel->methods->SetPopup(panel, true);
    panel->methods->SetKeyboardInput(panel, keyboard);
    panel->methods->SetMouseInput(panel, mouse);
    const int index = self->popups.Count();
    int found = -1;
    for (int i = 0; i < index; ++i)
    {
        if (self->popups[i] == panel)
        {
            found = i;
            break;
        }
    }
    if (found == -1)
    {
        UtlVec8_AddToTail(&self->popups);
        new (self->popups.Base() + index) Panel*(panel);
        return;
    }
    MovePopupToFront_140548570(self, panel);
}

struct PanelHandle { Panel* value; };
}

// @decomp va=0x1405462c0 symbol=AddPanel_1405462C0 status=cleaned name=CMatSystemSurface::AddPanel subsys=physics
extern "C" DECOMP_NOINLINE void AddPanel_1405462C0(Surface* self, PanelHandle panelInput)
{
    Panel* panel = panelInput.value;
    if (g_System_14D40B358->methods->IsPopup(g_System_14D40B358, panel))
        CreatePopup(self, PointerOps::ThroughSimd(panel), true, true);
}
