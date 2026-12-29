#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CDatacenterListPanel::vfunc_128 (DatacenterList_OnKeyCodePressed).
// ---------------------------------------------------------------------------

namespace
{
struct ParentPanel
{
    struct Methods
    {
        void* reserved[128];
        void (*OnKeyCodePressed)(ParentPanel*, int);
    }* methods;
};

struct DatacenterList
{
    struct Methods
    {
        void* reserved[46];
        ParentPanel* (*GetParent)(DatacenterList*);
    }* methods;
};

extern "C" void ListPanel_OnKeyCodePressed_1404B40A0(DatacenterList*, int);
extern "C" void T15_SlotPanel_TickB_92DEF0(DatacenterList*);
}

// @decomp va=0x14092df70 symbol=DatacenterList_OnKeyCodePressed status=cleaned name=CDatacenterListPanel::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void DatacenterList_OnKeyCodePressed(DatacenterList* panel, int key)
{
    switch (key)
    {
    case 64:
    case 115:
        ListPanel_OnKeyCodePressed_1404B40A0(panel, key);
        T15_SlotPanel_TickB_92DEF0(panel);
        break;

    case 70:
    case 116:
    case 121:
    {
        ParentPanel* parent = panel->methods->GetParent(panel);
        parent->methods->OnKeyCodePressed(parent, key);
        break;
    }

    default:
        ListPanel_OnKeyCodePressed_1404B40A0(panel, key);
        break;
    }
}
