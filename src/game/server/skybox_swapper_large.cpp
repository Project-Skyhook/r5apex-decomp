// Server CSkyboxSwapper skybox material precache handler.
#include "tier0/platform.h"
#include <string.h>

namespace SkyboxMaterials
{
struct StringTable;
struct Methods
{
    void* reserved[8];
    int (*add)(StringTable*, bool, const char*, int, const void*);
    int (*lookup)(StringTable*, const char*);
};

struct StringTable { Methods* methods; };
extern "C" StringTable* g_materials_14D4EC4B8;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
}
using namespace SkyboxMaterials;

// @decomp va=0x140e061f0 symbol=SkyboxSwapper_Precache_140E061F0 status=cleaned name=CSkyboxSwapper::Precache subsys=server_and_world
extern "C" DECOMP_NOINLINE void SkyboxSwapper_Precache_140E061F0(u8* entity)
{
    const char*& name = *reinterpret_cast<const char**>(entity + 0xb10);
    if (strlen(name ? name : ""))
    {
        const char* sides[] = {"rt", "bk", "lf", "ft", "up", "dn"};
        for (int i = 0; i < 6; ++i)
        {
            char path[260];
            Format_14047CBE0(path, sizeof(path), "skybox/%s%s", name ? name : "", sides[i]);
            g_materials_14D4EC4B8->methods->add(g_materials_14D4EC4B8, true, path, -1, nullptr);
        }
    }
}
