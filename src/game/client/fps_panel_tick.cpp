#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct FPSPanel
{
    struct Methods
    {
        void* slots[38];
        void (*SetVisible)(FPSPanel*, bool);
        void* reserved[103];
        void (*SetInputEnabled)(FPSPanel*, int);
        void (*SetPaintEnabled)(FPSPanel*, int);
    }* methods;
    byte reserved[0x27c];
    float minimum;
    double timestamp;
    float samples[32];
    byte reserved2[4];
    unsigned oldest;
    unsigned newest;
    bool active;
};

struct CVar
{
    byte reserved[0x6c];
    int value;
};

struct ClientGlobals
{
    byte reserved[0xc];
    float frameTime;
};

extern "C" bool g_ForceFPSVisible_14D4152BF;
extern "C" CVar* volatile g_ShowFPS_1422E0F88;
extern "C" CVar* volatile g_ShowPosition_1422D8A38;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" void* FillMemory_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140749f70 symbol=FPSPanel_OnTick_140749F70 status=cleaned name=CFPSPanel::vfunc_33 subsys=client_entities
extern "C" DECOMP_NOINLINE void FPSPanel_OnTick_140749F70(FPSPanel* panel)
{
    bool visible;
    if (g_ForceFPSVisible_14D4152BF)
        visible = true;
    else if (!((g_ShowFPS_1422E0F88->value && 0.0f < g_ClientGlobals_14171F448->frameTime) || g_ShowPosition_1422D8A38->value))
    {
        panel->active = false;
        visible = false;
    }
    else
    {
        if (!panel->active)
        {
            panel->active = true;
            panel->timestamp = -1.0;
            panel->minimum = -1.0f;
            panel->oldest = ~0u;
            panel->newest = ~0u;
            FillMemory_14119FFD0(panel->samples, 0, sizeof(panel->samples));
        }
        visible = true;
    }
    panel->methods->SetVisible(panel, visible);
    panel->methods->SetInputEnabled(panel, 0);
    panel->methods->SetPaintEnabled(panel, 0);
}
