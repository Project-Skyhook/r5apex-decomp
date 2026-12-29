// Source Engine filesystem: CMaterialSystem::HasMaterial implementation.
#include "tier0/platform.h"
#include <string.h>
#include <malloc.h>

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[139];
        bool (*valid)(Material*);
    }* ops;
};

extern "C" void ParseName_1403BF4F0(const char*, int, char**, bool*);
extern "C" Material* FindMaterial_1403B6BE0(void*, const char*, bool, int);
}

// @decomp va=0x1403bf650 symbol=HasMaterial_1403BF650 status=cleaned name=CMaterialSystem::HasMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HasMaterial_1403BF650(u8* system, const char* name, bool flag)
{
    size_t length = strlen(name);
    char* normalized = static_cast<char*>(_alloca((length + 16) & ~size_t(15)));
    bool special;
    ParseName_1403BF4F0(name, int(length), &normalized, &special);
    Material* material = FindMaterial_1403B6BE0(system + 0x3d0, normalized, flag, 0);
    return material && material->ops->valid(material);
}
