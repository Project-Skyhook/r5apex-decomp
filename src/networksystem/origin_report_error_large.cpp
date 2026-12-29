// Source Engine networksystem: Origin_ReportError implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

struct ErrorListener
{
    void (**vtable)(ErrorListener*);
};

struct MetricSetting
{
    byte reserved[0x6c];
    int enabled;
};

extern "C" ErrorListener g_Listener_141741310;
extern "C" MetricSetting* g_Metrics_141871D58;
extern "C" int g_ErrorLevel_1634F16A8;
extern "C" bool g_OriginError_1634F16A6;

extern "C" void Report_140210590(int, const char*);
extern "C" void SetError_14023CCA0(bool);
extern "C" void SubmitMetric_140234980(const char*, ...);

// @decomp va=0x1403306e0 symbol=Origin_ReportError_1403306E0 status=cleaned name=Origin_ReportError subsys=network
extern "C" DECOMP_NOINLINE void Origin_ReportError_1403306E0(const char* format, ...)
{
    char text[1024];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    Report_140210590(1, text);
    g_Listener_141741310.vtable[35](&g_Listener_141741310);
    SetError_14023CCA0(true);
    if (!g_ErrorLevel_1634F16A8)
    {
        g_ErrorLevel_1634F16A8 = -1;
        if (g_Metrics_141871D58->enabled)
            SubmitMetric_140234980("s_origin.errorLevel.%s.%d:1|c\n", "Origin_Error", -1);
    }
    g_OriginError_1634F16A6 = true;
}
