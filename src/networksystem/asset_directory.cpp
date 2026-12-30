#include "tier1/strtools.h"
#include <string.h>

extern "C" const char* const g_AssetDirectories_141306E90[4];

// @decomp va=0x140352af0 symbol=AssetDirectoryIndex_140352AF0 status=cleaned name=AssetDirectoryIndex subsys=network
extern "C" DECOMP_NOINLINE int AssetDirectoryIndex_140352AF0(const char* path)
{
    const char* const* directory = g_AssetDirectories_141306E90;
    for (u32 index = 0; index < 4; ++index, ++directory)
    {
        const char* prefix = *directory;
        if (StringTools::FindInsensitive(path, prefix) == path)
        {
            int length = static_cast<int>(strlen(prefix));
            char separator = path[length];
            if (separator == '/' || separator == '\\')
                return index;
        }
    }
    return -1;
}
