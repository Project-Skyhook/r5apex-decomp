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
extern "C" Material* FindMaterial_1403B6BE0(void*, const char*, bool, bool);

struct KeyValues;
struct KeySystem
{
    struct Methods
    {
        void* reserved[2];
        void (*Free)(KeySystem*, KeyValues*);
    }* methods;
};

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void NormalizeCase_1411C1878(char*);
extern "C" Material* CreateMaterial_1403AB4E0(const char*, bool, int, KeyValues*);
extern "C" void RegisterMaterial_1403B20E0(void*, Material*);
extern "C" void ClearKeyValues_140473210(KeyValues*);
extern "C" KeySystem g_KeySystem_141F105C0;
}

// @decomp va=0x1403bf650 symbol=HasMaterial_1403BF650 status=cleaned name=CMaterialSystem::HasMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HasMaterial_1403BF650(u8* system, const char* name, bool flag)
{
    size_t length = strlen(name);
    char* normalized = static_cast<char*>(_alloca((length + 16) & ~size_t(15)));
    bool special;
    ParseName_1403BF4F0(name, int(length), &normalized, &special);
    Material* material = FindMaterial_1403B6BE0(system + 0x3d0, normalized, flag, false);
    return material && material->ops->valid(material);
}

// @decomp va=0x1403bf3b0 symbol=FindOrCreateMaterial_1403BF3B0 status=cleaned name=CMaterialSystem::vfunc_129 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* FindOrCreateMaterial_1403BF3B0(byte* self, const char* name, bool procedural,
    int group, KeyValues* values)
{
    const size_t size = strlen(name) + 1;
    auto* normalized = static_cast<char*>(_alloca((size + 15) & ~size_t(15)));
    CopyText_1411BD6D0(normalized, name, size);
    if (static_cast<ptrdiff_t>(size) > 0)
        normalized[size - 1] = '\0';
    NormalizeCase_1411C1878(normalized);
    for (char* current = normalized; *current; ++current)
    {
        if (*current == '/' || *current == '\\')
            *current = '/';
    }

    Material* material = FindMaterial_1403B6BE0(self + 0x3d0, normalized, procedural, true);
    if (material != nullptr)
    {
        if (values != nullptr)
        {
            ClearKeyValues_140473210(values);
            g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, values);
            return material;
        }
        return material;
    }

    material = CreateMaterial_1403AB4E0(name, procedural, group, values);
    RegisterMaterial_1403B20E0(self + 0x3d0, material);
    return material;
}
