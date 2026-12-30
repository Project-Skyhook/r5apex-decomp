#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
extern "C" const char* g_Names_1412FF740[8];
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x14023b5a0 symbol=Engine_FindNameIndex status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE byte Engine_FindNameIndex(const char* name)
{
    for (u32 i = 0; i < 8; ++i)
        if (!Compare_140466D30(g_Names_1412FF740[i], name))
            return byte(i);
    return 8;
}

namespace
{
struct Symbols
{
    struct Methods
    {
        void* slots[9];
        bool (*Test)(Symbols*, const char*);
    }* methods;
};
extern "C" Symbols g_Keys_141F105C0;
}

// @decomp va=0x140471d40 symbol=IsPlatformNameValid status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool IsPlatformNameValid(const char* name)
{
    if (*name == '$')
        ++name;
    if (!Compare_140466D30(name, "WIN32") || !Compare_140466D30(name, "WIN64") ||
        !Compare_140466D30(name, "WINDOWS") || !Compare_140466D30(name, "PC"))
        return true;
    if (!Compare_140466D30(name, "GAMECONSOLE"))
        return false;
    if (!Compare_140466D30(name, "DURANGO") ||
        !Compare_140466D30(name, "PS4") || !Compare_140466D30(name, "DEMO"))
        return false;
    return g_Keys_141F105C0.methods->Test(&g_Keys_141F105C0, name);
}
