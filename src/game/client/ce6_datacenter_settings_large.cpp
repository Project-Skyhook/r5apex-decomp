#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CDatacenterListPanel::ApplySettings.
// ---------------------------------------------------------------------------

namespace
{
struct Panel;
struct PanelMethods
{
    void* (*GetVPanel)(Panel*);
    void* reserved[238];
    void (*AddColumn)(Panel*, int, const char*, const char*, int, int);
    void* unused[11];
    void (*SetSortFunc)(Panel*, int, int (*)(void*, void*, void*));
    void (*SetSortColumn)(Panel*, int);
};
struct Panel
{
    PanelMethods* methods;
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" void BaseApplySettings_1404B5A50(Panel*, void*);
extern "C" int ComparePing_14092DC70(void*, void*, void*);
}

// @decomp va=0x14092de00 symbol=DatacenterApplySettings_14092DE00 status=cleaned name=CDatacenterListPanel::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void DatacenterApplySettings_14092DE00(Panel* panel, void* settings)
{
    BaseApplySettings_1404B5A50(panel, settings);
    panel->methods->AddColumn(panel, 0, "displayName", "#GAMEUI_DATACENTERNAME", 220, 0);
    panel->methods->AddColumn(panel, 1, "ping", "#GAMEUI_DATACENTERPING", 80, 0);
    panel->methods->AddColumn(panel, 2, "loss", "#GAMEUI_DATACENTERLOSS", 180, 0);
    VGui* gui = g_VGui_14D40B3C0;
    VGui::Methods* methods = gui->methods;
    methods->AddTickSignal(gui, panel->methods->GetVPanel(panel), 100);
    panel->methods->SetSortFunc(panel, 1, ComparePing_14092DC70);
    panel->methods->SetSortColumn(panel, 1);
}
