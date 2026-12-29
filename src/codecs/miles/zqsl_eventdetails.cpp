#include "tier0/platform.h"
namespace
{
struct Event
{
    u64 id;
    byte handle[16];
    unsigned controllers;
    int diagnostic;
    float minimum, maximum;
};
struct Controller { byte data[64]; };
extern "C" void* g_Driver_14D4DF238;
extern "C" u64 g_NumControllers_14D4DF250;
extern "C" Controller g_Controllers_14D4E02E8[];
extern "C" __declspec(dllimport) int MilesEventGetDetails(void*, void*, const char**, unsigned*, float*, float*);
extern "C" __declspec(dllimport) int MilesEventReferencesController(void*, void*, Controller*);

// Assumes a valid UTF-8 name. Drop a trailing partial code point on truncation.
static FORCEINLINE void Copy(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 256)
        {
            output[i - 1] = 0;
            char* last = output + 254;
            u32 continuation = 0;
            while ((static_cast<byte>(*(last - continuation)) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            unsigned required = (0xe5000000u >> ((byte(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}
static FORCEINLINE bool HasPrefix(const char* name, const char* prefix, size_t n)
{
    size_t i = 0;
    do
    {
        int a = name[i], b = prefix[i];
        ++i;
        --n;
        if (a != b)
        {
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (n);
    return true;
}
}

// @decomp va=0x1409af740 symbol=ReadEventDetails_1409AF740 status=cleaned name=ReadEventDetails subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ReadEventDetails_1409AF740(Event* event)
{
    const char* source = nullptr;
    float maximum = 0;
    unsigned flags = 0;
    float minimum = 0;
    if (!MilesEventGetDetails(g_Driver_14D4DF238, event->handle, &source, &flags, &maximum, &minimum))
        return false;
    char name[256];
    Copy(name, source);
    for (char* p = name; *p; ++p)
    {
        if (*p >= 'A' && *p <= 'Z')
            *p += 32;
        else if (*p == '.')
            *p = '_';
    }
    event->diagnostic = 0;
    if (HasPrefix(name, "diag_", 5))
        event->diagnostic = 1;
    u64 hash = 0xcbf29ce484222325ull;
    for (const char* p = name; *p; ++p)
    {
        byte c = *p;
        if (c >= 'A' && c <= 'Z')
            c += 32;
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
    }
    event->id = hash;
    event->minimum = minimum;
    event->maximum = maximum;
    event->controllers = 0;
    for (u64 i = 0; i != g_NumControllers_14D4DF250; ++i)
    {
        if (MilesEventReferencesController(g_Driver_14D4DF238, event->handle, &g_Controllers_14D4E02E8[i]))
            event->controllers = unsigned(u64(event->controllers) | (1ull << i));
    }
    return true;
}
