#include "tier0/platform.h"
#include <string.h>

namespace
{
struct StringTable
{
    struct Methods
    {
        void* pad[14];
        void (*SetStringUserData)(StringTable*, int, int, const char*);
    }* methods;
};
struct Container
{
    struct Methods
    {
        void* pad[3];
        StringTable* (*FindTable)(Container*, const char*);
    }* methods;
};
extern "C" StringTable* g_Styles_16073AED0;
extern "C" Container* g_Tables_16073AEC0;
extern "C" void Sys_Error(const char*, ...);
}

// @decomp va=0x1403145e0 symbol=CVEngineServer_LightStyle status=cleaned name=CVEngineServer::LightStyle subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_LightStyle(void*, int index, const char* val)
{
    if (!val)
        Sys_Error("LightStyle with NULL value!\n");

    auto* styles = g_Styles_16073AED0;
    if (!styles)
    {
        auto* found = g_Tables_16073AEC0->methods->FindTable(g_Tables_16073AEC0, "lightstyles");
        styles = found;
        g_Styles_16073AED0 = found;
    }
    int len = int(strlen(val)) + 1;
    styles->methods->SetStringUserData(styles, index, len, val);
}
