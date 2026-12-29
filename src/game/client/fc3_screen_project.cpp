// @decomp-ltcg
// @decomp-flags /fp:precise
// Projects a world-space position to screen coordinates, handling letterbox/aspect scaling.
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct DisplayInfo
{
    byte pad_00[0x10];
    float m_flAspect; // +0x10
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad[0x1a8 / 8];
        void (*GetScreenSize)(VGuiSurface*, int& w, int& h);
    }* vtable;
};

struct MaterialSystem
{
    struct VTable
    {
        void* pad[0x1d8 / 8];
        const DisplayInfo* (*GetDisplayInfo)(MaterialSystem*);
    }* vtable;
};

struct FlagBox
{
    bool val;
    byte pad[7];
};

extern "C" byte g_bUseOverride_16447F760;
extern "C" byte g_bLetterbox_14D415264;
extern "C" int g_nViewMode_14171FDAC;
extern "C" int g_nOverrideW_16859ABF8;
extern "C" int g_nOverrideH_16859ABFC;
extern "C" void* g_pLetterboxObj_14D474DF0;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B3B0;
extern "C" MaterialSystem* g_pMatSys_14D40B378;

extern "C" bool View_GetAspectExt_14074C640(bool* flag, float* scale, int* outH, int* outH2);
extern "C" int ProjectPoint_1405C3890(int* outX, int* outY, const Vector* worldPos, int w, int h, int offX, int offY);

static DECOMP_NOINLINE bool View_GetAspect_14074C640(void* unused, bool* flag, float* scale, int* outH, int* outH2)
{
    (void)unused;
    return View_GetAspectExt_14074C640(flag, scale, outH, outH2);
}

static FORCEINLINE void GetViewportSize(int& w, int& h)
{
    if ((g_bUseOverride_16447F760 & 1) || (g_bLetterbox_14D415264 && g_pLetterboxObj_14D474DF0))
    {
        w = g_nOverrideW_16859ABF8;
        h = g_nOverrideH_16859ABFC;
    }
    else
    {
        g_pVGuiSurface_14D40B3B0->vtable->GetScreenSize(g_pVGuiSurface_14D40B3B0, w, h);
    }
}
}

extern "C" __declspec(dllexport) bool KeepViewGetAspect_14074C640(void* unused, bool* flag, float* scale, int* outH, int* outH2)
{
    return View_GetAspect_14074C640(unused, flag, scale, outH, outH2);
}

// @decomp va=0x1405c3970 symbol=WorldToScreenScaled_1405C3970 status=cleaned name=sub_1405c3970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool WorldToScreenScaled_1405C3970(const Vector* worldPos, int* outX, int* outY, FlagBox flag)
{
    Vector pos = *worldPos;
    int screenW, screenH;
    int offY = 0;
    int offX = 0;

    if (((g_bUseOverride_16447F760 & 1) || (g_bLetterbox_14D415264 && g_pLetterboxObj_14D474DF0)) && g_nViewMode_14171FDAC != 1)
    {
        GetViewportSize(screenW, screenH);

        flag.val = false;
        float scale = 1.0f;
        int aspectH;
        if (View_GetAspect_14074C640(nullptr, &flag.val, &scale, &aspectH, &aspectH))
        {
            float targetAspect = g_pMatSys_14D40B378->vtable->GetDisplayInfo(g_pMatSys_14D40B378)->m_flAspect * scale;
            float screenAspect = static_cast<float>(screenW) / static_cast<float>(screenH);
            if (targetAspect / screenAspect > 1.0f)
            {
                int newH = static_cast<int>(static_cast<float>(screenW) / targetAspect);
                offY = (screenH - newH) / 2;
                screenH = newH;
            }
            else
            {
                int newW = static_cast<int>(static_cast<float>(screenH) * targetAspect);
                offX = (screenW - newW) / 2;
                screenW = newW;
            }
        }
    }
    else
    {
        g_pVGuiSurface_14D40B3B0->vtable->GetScreenSize(g_pVGuiSurface_14D40B3B0, screenW, screenH);
    }

    if (ProjectPoint_1405C3890(outX, outY, &pos, screenW, screenH, offX, offY) != 0)
    {
        *outX = -640;
        *outY = -640;
        return false;
    }
    return true;
}
