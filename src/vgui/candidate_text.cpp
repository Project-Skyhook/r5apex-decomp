#include "tier0/platform.h"

namespace
{
struct Provider
{
    struct Methods
    {
        void* pad00[11];
        int (*Count)(Provider*);
        void (*Get)(Provider*, int, int, wchar_t*);
    }* methods;
};
struct Option
{
    byte pad00[0x6c];
    int value;
};
extern "C" Provider* g_Provider_14C199EB0;
extern "C" Option* g_Enabled_141878D68;
}

// @decomp va=0x140521300 symbol=VGui_GetCandidateText status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_GetCandidateText(void*, int index, wchar_t* out, int size)
{
    out[0] = 0;
    if (index < 0)
        return;
    int count;
    if (g_Enabled_141878D68->value && g_Provider_14C199EB0)
        count = g_Provider_14C199EB0->methods->Count(g_Provider_14C199EB0);
    else
        count = 0;
    if (index < count && g_Enabled_141878D68->value && g_Provider_14C199EB0)
    {
        size_t limit = size_t(size) / 2;
        g_Provider_14C199EB0->methods->Get(g_Provider_14C199EB0, index, int(limit), out);
        out[limit - 1] = 0;
    }
}
