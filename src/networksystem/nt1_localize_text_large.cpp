// Source Engine networksystem: LocalizeText implementation.
#include "tier0/platform.h"

namespace
{
struct Localization
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localization*, const char*);
        void* reserved[2];
        int (*ToAnsi)(Localization*, const wchar_t*, char*, size_t);
        void* other[4];
        void (*Format)(Localization*, wchar_t*, int, const wchar_t*, void*);
    }* methods;
};
extern "C" Localization* g_Localize_14D40B388;
}

// @decomp va=0x14031e900 symbol=LocalizeText_14031E900 status=cleaned name=LocalizeText subsys=network
extern "C" DECOMP_NOINLINE void LocalizeText_14031E900(const char* key, char* out, int size)
{
    wchar_t buffer[1024];
    auto* methods = g_Localize_14D40B388->methods;
    const wchar_t* text = methods->Find(g_Localize_14D40B388, key);
    methods->Format(g_Localize_14D40B388, buffer, sizeof(buffer), text, nullptr);
    g_Localize_14D40B388->methods->ToAnsi(g_Localize_14D40B388, buffer, out, size);
}
