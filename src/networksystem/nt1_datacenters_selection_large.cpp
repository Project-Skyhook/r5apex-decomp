// Source Engine networksystem: Datacenters_UpdateSelection implementation.
#include "tier0/platform.h"

namespace
{
struct Center
{
    byte reserved[0x44];
    char name[64];
    int region;
    byte pad[36];
    int samples;
    int flags;
};

struct Directory
{
    Center centers[128];
    byte reserved[8];
    int best[29];
    int selected;
    int preferred;
    bool ready;
};

struct ConVar
{
    struct Methods
    {
        void* slots[14];
        void (*SetValue)(ConVar*, const char*);
    }* methods;
    byte reserved[0x64];
    int value;
};

extern "C" Directory g_Centers_16068CCC0;
extern "C" ConVar* g_Requested_14173D548;
extern "C" ConVar* g_Current_14173D198;
extern "C" ConVar* g_Preferred_14173D238;
extern "C" ConVar* g_MinSamples_141738D28;
extern "C" int ChooseCenter_140246260(int, int);
}

// @decomp va=0x1402464a0 symbol=UpdateSelection_1402464A0 status=cleaned name=Datacenters_UpdateSelection subsys=network
extern "C" DECOMP_NOINLINE void UpdateSelection_1402464A0(int index)
{
    Directory& dir = g_Centers_16068CCC0;
    Center& center = dir.centers[index];
    if (ChooseCenter_140246260(index, dir.best[center.region]) == index)
        dir.best[center.region] = index;
    if (ChooseCenter_140246260(index, dir.selected) != index)
        return;
    if (dir.selected != index)
    {
        dir.selected = index;
        dir.preferred = index;
        g_Requested_14173D548->methods->SetValue(g_Requested_14173D548, center.name);
        g_Current_14173D198->methods->SetValue(g_Current_14173D198, center.name);
        g_Preferred_14173D238->methods->SetValue(g_Preferred_14173D238, center.name);
    }
    if (!dir.ready && center.samples >= g_MinSamples_141738D28->value)
        dir.ready = true;
}
