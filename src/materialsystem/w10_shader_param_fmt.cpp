// @decomp-flags /GA
#include "tier0/platform.h"

namespace W10ShaderParamFmt
{

struct INamedResource
{
    virtual const char* GetName() = 0;
};

struct ShaderParamInfo
{
    u8   pad00[0x04];
    u8   m_nType;   // +0x04
    s8   m_nFlags;  // +0x05
};

extern "C" char g_szParamBuf_1699EEE90[0x400];
extern "C" int  V_snprintf_14047CBE0(char* pDest, size_t maxLen, const char* pFormat, ...);

} // namespace W10ShaderParamFmt

using namespace W10ShaderParamFmt;

// Formats a shader parameter value (int, float, vec2/3/4, 2x3, 4x4 matrix, or named resource/string)
// into a static 1024-byte formatting buffer.
// @decomp va=0x1403dd040 symbol=FormatShaderParamValue_1403DD040 status=cleaned name=FormatShaderParamValue subsys=rendering
extern "C" DECOMP_NOINLINE const char* FormatShaderParamValue_1403DD040(const ShaderParamInfo* pInfo, const void* pValue)
{
    switch (pInfo->m_nType)
    {
    case 0:
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "%d",
                             *(const s32*)pValue);
        return g_szParamBuf_1699EEE90;
    case 1:
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "%.8g",
                             (double)*(const float*)pValue);
        return g_szParamBuf_1699EEE90;
    case 2:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g]",
                             (double)v[0], (double)v[1]);
        return g_szParamBuf_1699EEE90;
    }
    case 3:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2]);
        return g_szParamBuf_1699EEE90;
    }
    case 4:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90), "[%.8g %.8g %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2], (double)v[3]);
        return g_szParamBuf_1699EEE90;
    }
    case 5:
    {
        const float* v = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90),
                             "[%.8g %.8g  %.8g %.8g  %.8g %.8g]",
                             (double)v[0], (double)v[1], (double)v[2],
                             (double)v[3], (double)v[4], (double)v[5]);
        return g_szParamBuf_1699EEE90;
    }
    case 6:
    {
        const float* m = (const float*)pValue;
        V_snprintf_14047CBE0(g_szParamBuf_1699EEE90, sizeof(g_szParamBuf_1699EEE90),
                             "[%.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g  %.8g %.8g %.8g %.8g]",
                             (double)m[0],  (double)m[1],  (double)m[2],  (double)m[3],
                             (double)m[4],  (double)m[5],  (double)m[6],  (double)m[7],
                             (double)m[8],  (double)m[9],  (double)m[10], (double)m[11],
                             (double)m[12], (double)m[13], (double)m[14], (double)m[15]);
        return g_szParamBuf_1699EEE90;
    }
    case 8:
    {
        INamedResource* pRes = *(INamedResource* const*)pValue;
        if (!pRes)
            return "(null)";
        if (pInfo->m_nFlags < 0)
            return (const char*)pRes;
        return pRes->GetName();
    }
    default:
        return "";
    }
}
