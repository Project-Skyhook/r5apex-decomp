// Server config and profile file path formatter.
#include "tier0/platform.h"

extern "C" bool GetProfileDirectory_140C93DD0(char*, size_t, int);
extern "C" int FormatPath_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x140c93ed0 symbol=GetProfilePath_140C93ED0 status=cleaned name=GetProfilePath subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetProfilePath_140C93ED0(char* path, size_t length, int type)
{
    char directory[512];
    if (!GetProfileDirectory_140C93DD0(directory, length, type))
        return false;
    const char* filename;
    switch (type)
    {
    case 0: filename = "settings.cfg"; break;
    case 1: filename = "profile.cfg"; break;
    case 2: filename = "videoconfig.txt"; break;
    case 3: filename = ""; break;
    case 4: filename = "previousgamestate.txt"; break;
    default: filename = "error.cfg"; break;
    }
    FormatPath_14047CBE0(path, length, "%s/%s", directory, filename);
    return true;
}
