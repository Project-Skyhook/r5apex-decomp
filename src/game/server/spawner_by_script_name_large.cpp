// Server spawner lookup by script name.
#include "tier0/platform.h"
#include <string.h>

extern "C" s64 g_count_165DAD670;
extern "C" u8* g_spawners_165D2D670[];
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140e0bd00 symbol=GetSpawnerByScriptName_140E0BD00 status=cleaned name=GetSpawnerByScriptName subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* GetSpawnerByScriptName_140E0BD00(const char* name)
{
    if (!name || !*name)
    {
        Error_1408DDB70("GetSpawnerByScriptName(): No script name given.\n");
        return nullptr;
    }

    u8* found = nullptr;
    for (int i = 0; i < g_count_165DAD670; ++i)
    {
        u8* entity = g_spawners_165D2D670[i];
        if (u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1)
            continue;
        const char* scriptName = reinterpret_cast<const char*>(entity + 0x248);
        if (*scriptName && !strcmp(scriptName, name))
        {
            if (found)
            {
                Error_1408DDB70("GetSpawnerByScriptName(): More than one spawner found with script name '%s'\n", name);
                break;
            }
            found = entity;
        }
    }
    if (!found)
        Error_1408DDB70("GetSpawnerByScriptName(): No spawner found with script name '%s'\n", name);
    return found;
}
