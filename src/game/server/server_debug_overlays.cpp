// Server-side entity debug text overlays (DrawDebugTextOverlays).

#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C" const char* g_szSearchPathPref_SDO[];
extern "C" const char* g_szSearchPathType_SDO[];
extern "C" const char g_szEmptyStr_SDO[];

extern "C" s32 V_snprintf_SDO(char* dst, s32 len, const char* fmt, ...);
extern "C" char* V_strncpy_SDO(char* dst, const char* src, u64 maxLen);
extern "C" void CBaseEntity_EntityText_SDO(void* ent, s32 textOffset, const char* text, f32 duration, s32 r, s32 g, s32 b, s32 a);
extern "C" s32 CBaseEntity_DrawDebugTextOverlays_SDO(void* ent);
extern "C" s32 CBaseTrigger_DrawDebugTextOverlays_SDO(void* ent);

// @decomp va=0x140d45720 symbol=CEnvShake_DrawDebugTextOverlays_0x140d45720 status=cleaned name=CEnvShake::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CEnvShake_DrawDebugTextOverlays_0x140d45720(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "    magnitude: %f", (f64)*(f32*)(self + 0xb10));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "    frequency: %f", (f64)*(f32*)(self + 0xb14));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "    duration: %f", (f64)*(f32*)(self + 0xb18));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "    radius: %f", (f64)*(f32*)(self + 0xb1c));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d4a4a0 symbol=CEnvExplosion_DrawDebugTextOverlays_0x140d4a4a0 status=cleaned name=CEnvExplosion::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CEnvExplosion_DrawDebugTextOverlays_0x140d4a4a0(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "    magnitude: %i", *(s32*)(self + 0xb10));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d6aad0 symbol=CFuncBrush_DrawDebugTextOverlays_0x140d6aad0 status=cleaned name=CFuncBrush::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CFuncBrush_DrawDebugTextOverlays_0x140d6aad0(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        V_snprintf_SDO(
            tempstr,
            sizeof(tempstr),
            "angles: %g %g %g",
            (f64)*(f32*)(self + 0x560),
            (f64)*(f32*)(self + 0x564),
            (f64)*(f32*)(self + 0x568));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d74a80 symbol=CPathCorner_DrawDebugTextOverlays_0x140d74a80 status=cleaned name=CPathCorner::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPathCorner_DrawDebugTextOverlays_0x140d74a80(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        const char* target = *(const char**)(self + 0xd0);
        if (target)
        {
            V_snprintf_SDO(tempstr, sizeof(tempstr), "Target: %s", target);
        }
        else
        {
            V_strncpy_SDO(tempstr, "Target:   -  ", sizeof(tempstr));
            tempstr[sizeof(tempstr) - 1] = 0;
        }
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "PathID: %d", *(s32*)(self + 0xb24));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140d758c0 symbol=CSearchPath_DrawDebugTextOverlays_0x140d758c0 status=cleaned name=CSearchPath::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSearchPath_DrawDebugTextOverlays_0x140d758c0(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "Num users: %d", *(s32*)(self + 0xb18));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "Pref: %s", g_szSearchPathPref_SDO[*(s32*)(self + 0xb10)]);
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        s32 pathType = *(s32*)(self + 0xb20);
        if (pathType > 19)
        {
            V_snprintf_SDO(tempstr, sizeof(tempstr), "Type: %s", g_szSearchPathType_SDO[pathType]);
            CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
            text_offset++;
        }
    }
    return text_offset;
}

// @decomp va=0x140d8ccb0 symbol=CPhysExplosion_DrawDebugTextOverlays_0x140d8ccb0 status=cleaned name=CPhysExplosion::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysExplosion_DrawDebugTextOverlays_0x140d8ccb0(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[512];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "    magnitude: %f", (f64)*(f32*)(self + 0xb10));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        const char* limit = *(const char**)(self + 0xb18);
        V_snprintf_SDO(tempstr, sizeof(tempstr), "    limit to: %s", limit ? limit : g_szEmptyStr_SDO);
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e2a0e0 symbol=CTriggerLook_DrawDebugTextOverlays_0x140e2a0e0 status=cleaned name=CTriggerLook::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerLook_DrawDebugTextOverlays_0x140e2a0e0(u8* self)
{
    s32 text_offset = CBaseTrigger_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        f32 rem = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_load_ss((const f32*)(self + 0xd1c))));
        V_snprintf_SDO(tempstr, sizeof(tempstr), "Time:   %3.2f", (f64)(*(f32*)(self + 0xd18) - rem));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e30c90 symbol=CTriggerWind_DrawDebugTextOverlays_0x140e30c90 status=cleaned name=CTriggerWind::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerWind_DrawDebugTextOverlays_0x140e30c90(u8* self)
{
    s32 text_offset = CBaseEntity_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "Dir: %i (%i)", *(s32*)(self + 0xb38), *(s32*)(self + 0xb3c));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;

        V_snprintf_SDO(tempstr, sizeof(tempstr), "Speed: %i (%i)", *(s32*)(self + 0xb28), *(s32*)(self + 0xb2c));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}

// @decomp va=0x140e31120 symbol=CTriggerImpact_DrawDebugTextOverlays_0x140e31120 status=cleaned name=CTriggerImpact::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CTriggerImpact_DrawDebugTextOverlays_0x140e31120(u8* self)
{
    s32 text_offset = CBaseTrigger_DrawDebugTextOverlays_SDO(self);
    if (*(u32*)(self + 0x5e0) & 1)
    {
        char tempstr[255];
        V_snprintf_SDO(tempstr, sizeof(tempstr), "Magnitude: %3.2f", (f64)*(f32*)(self + 0xd10));
        CBaseEntity_EntityText_SDO(self, text_offset, tempstr, 0.0f, 255, 255, 255, 255);
        text_offset++;
    }
    return text_offset;
}
