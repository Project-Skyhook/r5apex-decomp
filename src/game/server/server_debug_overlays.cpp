// Server-side entity debug text overlays (DrawDebugTextOverlays).

#include "tier1/strformat.h"
#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C" const char* g_szSearchPathPref_SDO[];
extern "C" const char* g_szSearchPathType_SDO[];
extern "C" const char g_szEmptyStr_SDO[];

extern "C" char* CopyBounded_1411BD6D0(char*, const char*, size_t);
extern "C" void DrawEntityText_140CE53E0(void*, int, const char*, float, int, int, int, int);
extern "C" int DrawBaseOverlay_140CE5C70(void*);
extern "C" int DrawEnabledOverlay_140E26FA0(byte*);

// @decomp va=0x140d45720 symbol=CEnvShake_DrawDebugTextOverlays_0x140d45720 status=cleaned name=CEnvShake::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CEnvShake_DrawDebugTextOverlays_0x140d45720(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        Format_14047CBE0(tempstr, sizeof(tempstr), "    magnitude: %f", (f64)*(f32*)(self + 0xb10));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "    frequency: %f", (f64)*(f32*)(self + 0xb14));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "    duration: %f", (f64)*(f32*)(self + 0xb18));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "    radius: %f", (f64)*(f32*)(self + 0xb1c));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d4a4a0 symbol=CEnvExplosion_DrawDebugTextOverlays_0x140d4a4a0 status=cleaned name=CEnvExplosion::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CEnvExplosion_DrawDebugTextOverlays_0x140d4a4a0(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        Format_14047CBE0(tempstr, sizeof(tempstr), "    magnitude: %i", *(s32*)(self + 0xb10));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d6aad0 symbol=CFuncBrush_DrawDebugTextOverlays_0x140d6aad0 status=cleaned name=CFuncBrush::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CFuncBrush_DrawDebugTextOverlays_0x140d6aad0(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        Format_14047CBE0(
            tempstr,
            sizeof(tempstr),
            "angles: %g %g %g",
            (f64)*(f32*)(self + 0x560),
            (f64)*(f32*)(self + 0x564),
            (f64)*(f32*)(self + 0x568));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d74a80 symbol=CPathCorner_DrawDebugTextOverlays_0x140d74a80 status=cleaned name=CPathCorner::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPathCorner_DrawDebugTextOverlays_0x140d74a80(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        const char* target = *(const char**)(self + 0xd0);
        if (target)
        {
            Format_14047CBE0(tempstr, sizeof(tempstr), "Target: %s", target);
        }
        else
        {
            CopyBounded_1411BD6D0(tempstr, "Target:   -  ", sizeof(tempstr));
            tempstr[sizeof(tempstr) - 1] = 0;
        }
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "PathID: %d", *(s32*)(self + 0xb24));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d758c0 symbol=CSearchPath_DrawDebugTextOverlays_0x140d758c0 status=cleaned name=CSearchPath::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSearchPath_DrawDebugTextOverlays_0x140d758c0(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        Format_14047CBE0(tempstr, sizeof(tempstr), "Num users: %d", *(s32*)(self + 0xb18));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "Pref: %s", g_szSearchPathPref_SDO[*(s32*)(self + 0xb10)]);
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        s32 pathType = *(s32*)(self + 0xb20);
        if (pathType > 19)
        {
            Format_14047CBE0(tempstr, sizeof(tempstr), "Type: %s", g_szSearchPathType_SDO[pathType]);
            DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
            text_offset++;
        }
    }
    return text_offset;
}

// @decomp va=0x140d8ccb0 symbol=CPhysExplosion_DrawDebugTextOverlays_0x140d8ccb0 status=cleaned name=CPhysExplosion::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysExplosion_DrawDebugTextOverlays_0x140d8ccb0(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        Format_14047CBE0(tempstr, sizeof(tempstr), "    magnitude: %f", (f64)*(f32*)(self + 0xb10));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        const char* limit = *(const char**)(self + 0xb18);
        Format_14047CBE0(tempstr, sizeof(tempstr), "    limit to: %s", limit ? limit : g_szEmptyStr_SDO);
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e2a0e0 symbol=CTriggerLook_DrawDebugTextOverlays_0x140e2a0e0 status=cleaned name=CTriggerLook::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerLook_DrawDebugTextOverlays_0x140e2a0e0(u8* self)
{
    s32 text_offset = DrawEnabledOverlay_140E26FA0(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        f32 rem = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_load_ss((const f32*)(self + 0xd1c))));
        Format_14047CBE0(tempstr, sizeof(tempstr), "Time:   %3.2f", (f64)(*(f32*)(self + 0xd18) - rem));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e30c90 symbol=CTriggerWind_DrawDebugTextOverlays_0x140e30c90 status=cleaned name=CTriggerWind::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerWind_DrawDebugTextOverlays_0x140e30c90(u8* self)
{
    s32 text_offset = DrawBaseOverlay_140CE5C70(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        Format_14047CBE0(tempstr, sizeof(tempstr), "Dir: %i (%i)", *(s32*)(self + 0xb38), *(s32*)(self + 0xb3c));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        Format_14047CBE0(tempstr, sizeof(tempstr), "Speed: %i (%i)", *(s32*)(self + 0xb28), *(s32*)(self + 0xb2c));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e31120 symbol=CTriggerImpact_DrawDebugTextOverlays_0x140e31120 status=cleaned name=CTriggerImpact::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerImpact_DrawDebugTextOverlays_0x140e31120(u8* self)
{
    s32 text_offset = DrawEnabledOverlay_140E26FA0(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        Format_14047CBE0(tempstr, sizeof(tempstr), "Magnitude: %3.2f", (f64)*(f32*)(self + 0xd10));
        DrawEntityText_140CE53E0(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}
