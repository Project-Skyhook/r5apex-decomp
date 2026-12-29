#include "tier0/platform.h"

struct DisplayVar
{
    byte pad[0x58];
    const char *text;
};

// The display callback consumes the second and third argument slots only.

extern "C" u32 g_DisplayFlags_141742F98;
extern "C" DisplayVar *g_DisplayVar_141742FA8;
extern "C" void SetDisplayString_140283860(float, void *, const char *);

// @decomp va=0x140283900 symbol=DispatchDisplayString_140283900 status=cleaned name=CEngineVGui::DispatchDisplayString subsys=engine_core
extern "C" NOINLINE void DispatchDisplayString_140283900(float unused, void *data)
{
    const char *text;
    if (g_DisplayFlags_141742F98 & 0x1000)
        text = "FCVAR_NEVER_AS_STRING";
    else
    {
        text = g_DisplayVar_141742FA8->text;
        if (!text)
            text = "";
    }
    SetDisplayString_140283860(unused, data, text);
}
