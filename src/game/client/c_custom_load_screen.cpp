#include "tier0/platform.h"
#include <string.h>

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CopyString_1401F9C10(char*, const char*, int);
extern "C" char g_CustomLoadScreen_14D475220[128];

static FORCEINLINE size_t CustomLoadScreenPrefix(const char* name)
{
    const char* prefix = "loadscreens/custom/";
    size_t i = 0;
    while (prefix[i])
    {
        const byte a = name[i];
        const byte b = prefix[i];
        if (a != b && ((a ^ b) != 0x20 || (a | 0x20) > 'z'))
            return 0;
        ++i;
    }
    return i;
}

struct LoadScreenName { const char* value; };

// @decomp va=0x1407918b0 symbol=SetCustomLoadScreen_1407918B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void SetCustomLoadScreen_1407918B0(LoadScreenName screen)
{
    const char* name = screen.value;
    if (strlen(name) > 127)
    {
        Error_1408DDB70("Loadscreen name \"%s\" exceeds %i characters", name, 127);
        g_CustomLoadScreen_14D475220[0] = 0;
        return;
    }
    if (*name && !CustomLoadScreenPrefix(name))
    {
        Error_1408DDB70("Loadscreen name \"%s\" must start with \"loadscreens/custom/\"", name);
        g_CustomLoadScreen_14D475220[0] = 0;
        return;
    }
    CopyString_1401F9C10(g_CustomLoadScreen_14D475220, name, 128);
}
