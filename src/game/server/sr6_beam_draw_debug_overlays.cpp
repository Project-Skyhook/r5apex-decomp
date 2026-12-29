#include "tier0/platform.h"

extern "C" s32 V_snprintf_14047CBE0(char* dst, s64 size, const char* fmt, ...);
extern "C" void CBaseEntity_AddDebugOverlayText_140CE53E0(void* self, s32 line, const char* text, float duration, s32 r, s32 g, s32 b, s32 a);
extern "C" s32 CBaseEntity_DrawDebugTextOverlays_140CE5C70(void* self);
extern "C" void CBaseEntity_CalcAbsolutePosition_140D00790(void* self);

// @decomp va=0x140b6f9d0 symbol=CBeam_DrawDebugTextOverlays_140B6F9D0 status=cleaned name=CBeam::vfunc_35 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBeam_DrawDebugTextOverlays_140B6F9D0(u8* self)
{
    s32 textOffset = CBaseEntity_DrawDebugTextOverlays_140CE5C70(self);
    if (self[0x5E0] & 1)
    {
        u32 flags = *reinterpret_cast<u32*>(self + 0x230);
        if (u8(flags >> 11) & 1)
        {
            CBaseEntity_CalcAbsolutePosition_140D00790(self);
            flags = *reinterpret_cast<u32*>(self + 0x230);
        }
        if (u8(flags >> 11) & 1)
        {
            CBaseEntity_CalcAbsolutePosition_140D00790(self);
            flags = *reinterpret_cast<u32*>(self + 0x230);
        }
        if (u8(flags >> 11) & 1)
            CBaseEntity_CalcAbsolutePosition_140D00790(self);

        char buffer[512];
        V_snprintf_14047CBE0(
            buffer,
            sizeof(buffer),
            "start: (%.2f,%.2f,%.2f)",
            *reinterpret_cast<float*>(self + 0x450),
            *reinterpret_cast<float*>(self + 0x454),
            *reinterpret_cast<float*>(self + 0x458));
        CBaseEntity_AddDebugOverlayText_140CE53E0(self, textOffset, buffer, 0.0f, 255, 255, 255, 255);
        ++textOffset;

        V_snprintf_14047CBE0(
            buffer,
            sizeof(buffer),
            "end  : (%.2f,%.2f,%.2f)",
            *reinterpret_cast<float*>(self + 0xBA8),
            *reinterpret_cast<float*>(self + 0xBAC),
            *reinterpret_cast<float*>(self + 0xBB0));
        CBaseEntity_AddDebugOverlayText_140CE53E0(self, textOffset, buffer, 0.0f, 255, 255, 255, 255);
        ++textOffset;
    }
    return textOffset;
}
