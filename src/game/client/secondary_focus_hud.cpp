#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Input;
struct PanelManager;

struct InputMethods
{
    void* reserved[0x20 / 8];
    void* (*GetFocusPanel)(Input*);
    void* reservedAfterFocus[(0x220 - 0x28) / 8];
    void* (*GetSecondaryFocusPanel)(Input*);
};

struct PanelManagerMethods
{
    void* reserved[0x270 / 8];
    void* (*ResolvePanel)(PanelManager*, void*, const char*);
};

struct Input
{
    InputMethods* methods;
};

struct PanelManager
{
    PanelManagerMethods* methods;
};

struct HudElement
{
    byte prefix[0x30];
    void* scriptObject;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void* g_Ui_14D423B18;
extern "C" HudElement* FindHudElement_14098E380(void*, void*);
}

// @decomp va=0x140786f80 symbol=GetSecondaryFocusHudObject_140786F80 status=cleaned name=sub_140786f80 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetSecondaryFocusHudObject_140786F80()
{
    auto* input = g_Input_14D40B3B8;
    auto* manager = g_PanelManager_14D40B358;
    auto* managerMethods = manager->methods;
    auto* panel = managerMethods->ResolvePanel(manager, input->methods->GetSecondaryFocusPanel(input), "ClientDLL");
    HudElement* element;
    if (!panel)
    {
        _ReadBarrier();
        return nullptr;
    }
    _ReadBarrier();
    if (!(element = FindHudElement_14098E380(g_Ui_14D423B18, panel)))
    {
        _ReadBarrier();
        return nullptr;
    }
    return element->scriptObject;
}
