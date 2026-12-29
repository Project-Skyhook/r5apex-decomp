// Source Engine: Updates the active session tag ConVar value.
#include "tier0/platform.h"
#include <time.h>

struct SessionVar
{
    struct Methods
    {
        void* pad[14];
        void (*set)(SessionVar*, const char*);
    }* methods;
    u8 reserved[0x50];
    const char* text;
};
extern "C" SessionVar* g_tagVar_141744B08;
extern "C" char g_sessionTag_16705B8B0[128];
extern "C" int g_sessionFlags_141840448;
extern "C" SessionVar* g_prefixVar_141840458;
extern "C" int V_snprintf_14047CBE0(char*, int, const char*, ...);

// @decomp va=0x1402706c0 symbol=UpdateSessionTag_1402706C0 status=cleaned name=UpdateSessionTag subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateSessionTag_1402706C0()
{
    char* tag = g_sessionTag_16705B8B0;
    if (*tag)
    {
        const char* prefix = "0:";
        size_t i = 0;
        while (prefix[i])
        {
            if (tag[i] != prefix[i])
                return;
            ++i;
        }
        if (i == 0)
            return;
    }
    time_t stamp;
    time(&stamp);
    const char* text;
    if (g_sessionFlags_141840448 & 0x1000)
        text = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* str = g_prefixVar_141840458->text;
        text = str ? str : "";
    }
    V_snprintf_14047CBE0(tag, 128, "%s:%I64u:%i", text, stamp, 2);
    g_tagVar_141744B08->methods->set(g_tagVar_141744B08, tag);
}
