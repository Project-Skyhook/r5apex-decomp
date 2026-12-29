// Client UI: applies KeyValues settings to a PlayerListItem panel.
#include "tier0/platform.h"

namespace ClientListSettings
{
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[23];
        const char* (*GetName)(Panel*);
    }* methods;
    byte pad08[0xe0 - 8];
    int color;
    byte padE4[0x474 - 0xe4];
    int font;
    byte pad478[0x6d4 - 0x478];
    int defaultFont;
    int defaultColor;
    Panel* controls[12];
};

struct PanelSystem
{
    struct Table
    {
        void* pad[33];
        int (*GetChildCount)(PanelSystem*, void*);
        void* (*GetChild)(PanelSystem*, void*, int);
        void* pad2[43];
        Panel* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};

extern "C" PanelSystem* g_PanelSystem_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_LabelType_142883478;
extern "C" byte g_ImageType_142886C50;
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void BaseApplySettings_140946BF0(Panel*, void*);

static FORCEINLINE Panel* FindChild(Panel* panel, const char* name)
{

    for (int index = 0; ; ++index)
    {
        PanelSystem* system = g_PanelSystem_14D40B358;
        int count = system ? system->methods->GetChildCount(system, panel->methods->GetVPanel(panel)) : 0;
        if (index >= count)
            break;
        system = g_PanelSystem_14D40B358;
        auto* methods = system->methods;
        auto child = methods->GetChild(system, panel->methods->GetVPanel(panel), index);
        Panel* item = methods->GetPanel(system, child, g_ModuleName_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->GetName(item), name))
        {
            return item;
        }
    }
    return nullptr;
}

static FORCEINLINE Panel* FindControl(Panel* panel, const char* name, const void* type)
{
    return DynamicCast_14119FA5C(FindChild(panel, name), 0, &g_PanelType_1428825B0, type, 0);
}

// @decomp va=0x140932140 symbol=PlayerListItem_ApplySettings status=cleaned name=PlayerListItem::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerListItem_ApplySettings(Panel* self, void* settings)
{
    BaseApplySettings_140946BF0(self, settings);
    self->defaultFont = self->font;
    self->defaultColor = self->color;
    self->controls[0] = FindControl(self, "LblLevel", &g_LabelType_142883478);
    self->controls[1] = FindControl(self, "ColumnLineMic", &g_LabelType_142883478);
    self->controls[2] = FindControl(self, "ColumnLineLevel", &g_LabelType_142883478);
    self->controls[3] = FindControl(self, "ImgBackground", &g_ImageType_142886C50);
    self->controls[4] = FindControl(self, "ImgBackgroundNeutral", &g_ImageType_142886C50);
    self->controls[6] = FindControl(self, "ImgGen", &g_ImageType_142886C50);
    self->controls[7] = FindControl(self, "ImgGenOverlay", &g_ImageType_142886C50);
    self->controls[8] = FindControl(self, "LblGen", &g_LabelType_142883478);
    self->controls[9] = FindControl(self, "ImgMic", &g_ImageType_142886C50);
    self->controls[10] = FindControl(self, "CoopIcon", &g_ImageType_142886C50);
    self->controls[11] = FindControl(self, "ImgPartyLeader", &g_ImageType_142886C50);
}
}

