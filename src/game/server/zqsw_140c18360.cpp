// Server: allocates a script networked variable slot with category limit checks.
#include "tier0/platform.h"

struct NetworkCategory
{
    int limit[5];
    int used[5];
    byte pad[264 - 40];
};
extern "C" NetworkCategory g_Categories_1695091F0[];
extern "C" const char* g_Names_14131B428[];
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c18360 symbol=AllocateNetVar_140C18360 status=cleaned name=AllocateNetVar subsys=server_and_world
extern "C" DECOMP_NOINLINE int AllocateNetVar_140C18360(NetworkCategory* category, int slot, const char* name)
{
    int current = category->used[slot];
    int maximum = category->limit[slot];
    if (current >= maximum)
    {
        s64 index = category - g_Categories_1695091F0;
        Error_1408DDB70("Too many script networked %s in category \"%s\" (max %d, see console for list)", name, g_Names_14131B428[index], maximum);
        return -1;
    }
    category->used[slot] = current + 1;
    return current;
}
