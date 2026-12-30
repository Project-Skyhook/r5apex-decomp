#include "vgui/panel_lookup.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace LoadingScreen
{
using namespace PanelLookup;

struct RuiPanel : Panel
{
    byte pad2[0x280 - 0x208];
    byte rui[1];
};

struct LoadingPanel : Panel
{
    byte pad2[0x76c - 0x208];
    bool show;
    byte gap[0x798 - 0x76d];
    int count;
    byte gap2[0x7c0 - 0x79c];
    double started;
    byte gap3[0x7e8 - 0x7c8];
    bool begin;
    bool update;
    float duration;
};

struct Engine
{
    struct Table
    {
        void* reserved[23];
        void (*Command)(Engine*, const char*);
        void* more[255];
        int (*GetState)(Engine*);
    }* methods;
};
struct LoadingData
{
    byte reserved[0x200];
    char text[256];
    char title[256];
    byte pad[6];
    bool visible;
    bool left;
};

extern "C" byte g_RuiType_14288DCF8;
extern "C" Engine* g_Engine_14D415040;
extern "C" LoadingData* g_Loading_14D4DCFC0;
extern "C" void* g_UI_14D4DCFE8;
extern "C" int g_Count_1647B5698;
extern "C" byte g_Manager_1423321E0[];
extern "C" byte g_Flags_1423321F0;
extern "C" int g_State_14D4DCF8C;
extern "C" void DisplayTime_14094D220(Panel*);
extern "C" void UpdateLoading_14094B0B0(Panel*);
extern "C" void BeginLoading_14094D170();
extern "C" double Time_140466C00();
extern "C" void SetString_1409386A0(void*, Panel*, const char*, const char*);
extern "C" void SetBool_140938830(void*, Panel*, const char*, bool);
extern "C" void SetFloat_140938730(void*, Panel*, const char*, float);
extern "C" void Finish_14094AF70(Panel*);
extern "C" int GetMode_14092B210(void*);
extern "C" bool HasVisibleWindow_14092B170(void*);
extern "C" void Hidden_140923E70(void*);
extern "C" void Refresh_14092B7D0(void*);

// @decomp va=0x140949dc0 symbol=UpdateLoadingFade_140949DC0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateLoadingFade_140949DC0(LoadingPanel* self)
{
    if (self->update)
        DisplayTime_14094D220(self);
    UpdateLoading_14094B0B0(self);
    if (self->begin)
    {
        BeginLoading_14094D170();
        self->started = Time_140466C00();
        self->begin = false;
    }
    auto* log = static_cast<RuiPanel*>(FindControl(self, "SpLog", &g_RuiType_14288DCF8));
    if (log)
    {
        if (g_Loading_14D4DCFC0->visible && self->show && self->count > 0)
        {
            log->methods->SetVisible(log, true);
            SetString_1409386A0(log->rui, log, "spLogLoc", g_Loading_14D4DCFC0->text);
            SetString_1409386A0(log->rui, log, "spLogTitleLoc", g_Loading_14D4DCFC0->title);
            SetBool_140938830(log->rui, log, "isLeft", g_Loading_14D4DCFC0->left);
            SetFloat_140938730(log->rui, log, "loadscreenAlpha", 1.f);
        }
        else
            log->methods->SetVisible(log, false);
    }
    if (self->started <= 0)
        return;
    const float duration = self->duration;
    const float elapsed = float(Time_140466C00() - self->started);
    float alpha;
    if (0.f == duration)
        alpha = elapsed - duration >= 0 ? 0.f : 255.f;
    else
    {
        float t = (elapsed - 0.f) / (duration - 0.f);
        t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.f)));
        alpha = 255.f - t * 255.f;
    }
    Panel* map = FindControl(self, "LoadingMapName", &g_LabelType_142883478);
    Panel* mode = FindControl(self, "LoadingGameMode", &g_LabelType_142883478);
    Panel* logo = FindControl(self, "LoadingTeamLogo", &g_ImageType_142886C50);
    Panel* desc = FindControl(self, "LoadingMapDesc", &g_LabelType_142883478);
    Panel* tip = FindControl(self, "LoadingTip", &g_LabelType_142883478);
    Panel* separator = FindControl(self, "TitleSeparator", &g_ImageType_142886C50);
    Panel* gradient = FindControl(self, "GradientOverlay", &g_ImageType_142886C50);
    auto* info = static_cast<RuiPanel*>(FindControl(self, "GameModeInfoRui", &g_RuiType_14288DCF8));
    if (tip) tip->alpha = float(int(alpha));
    if (map) map->alpha = float(int(alpha));
    if (mode) mode->alpha = float(int(alpha));
    if (logo) logo->alpha = float(int(alpha));
    if (desc) desc->alpha = float(int(alpha));
    if (separator) separator->alpha = float(int(alpha));
    if (gradient) gradient->alpha = float(int(alpha));
    if (info) SetFloat_140938730(info->rui, info, "loadscreenAlpha", alpha / 255.f);
    if (log) SetFloat_140938730(log->rui, log, "loadscreenAlpha", alpha / 255.f);
    if (elapsed >= duration)
    {
        auto* loading = g_Loading_14D4DCFC0;
        self->started = 0;
        loading->visible = false;
        Finish_14094AF70(self);
        if (GetMode_14092B210(g_UI_14D4DCFE8) != 3)
        {
            if (g_Count_1647B5698 > 0 || HasVisibleWindow_14092B170(g_UI_14D4DCFE8))
            {
                Hidden_140923E70(g_Manager_1423321E0);
                bool wasHidden = (g_Flags_1423321F0 & 2) != 0;
                g_Flags_1423321F0 |= 2;
                if (!wasHidden)
                {
                    int state = g_Engine_14D415040->methods->GetState(g_Engine_14D415040);
                    g_State_14D4DCF8C = g_State_14D4DCF8C != state ? state : g_State_14D4DCF8C;
                }
                g_Flags_1423321F0 &= ~8;
                Refresh_14092B7D0(g_UI_14D4DCFE8);
            }
            else
                g_Engine_14D415040->methods->Command(g_Engine_14D415040, "gameui_hide");
        }
        g_Engine_14D415040->methods->Command(g_Engine_14D415040, "unload_level_loadscreen");
    }
}
}
