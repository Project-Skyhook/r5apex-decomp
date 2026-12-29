// Material system: looks up a GPU-level hardware patch KeyValues section for a material.
#include "tier0/platform.h"

namespace
{
extern "C" int* g_GpuLevel_1418845D8;
extern "C" void** g_MaterialSystem_141F03730;
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void* Material_FindPatchKV(const char*, const char*, void*);

__forceinline void* FindGpuPatch(const char* prefix, const char* name, void* kv)
{
    void* result = FindKey_1404744E0(kv, name, false);
    if (result)
        return result;
    char key[256];
    Format_14047CBE0(key, sizeof(key), "%s_%s", prefix, name);
    return FindKey_1404744E0(kv, key, false);
}

__forceinline int FeatureLevel()
{
    return reinterpret_cast<int(*)(void*)>(g_MaterialSystem_141F03730[11])(&g_MaterialSystem_141F03730);
}
}

// @decomp va=0x1403ac000 symbol=FindMaterialHardwarePatch status=cleaned name=FindMaterialHardwarePatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* FindMaterialHardwarePatch(const char* prefix, void* kv)
{
    int gpu = g_GpuLevel_1418845D8[27];
    void* result;
    if (gpu < 1 && (result = FindGpuPatch(prefix, "GPU<1", kv)))
        return result;
    if (gpu < 2 && (result = FindGpuPatch(prefix, "GPU<2", kv)))
        return result;
    if (gpu >= 1 && (result = Material_FindPatchKV(prefix, "GPU>=1", kv)))
        return result;
    if (gpu >= 2 && (result = Material_FindPatchKV(prefix, "GPU>=2", kv)))
        return result;

    if (FeatureLevel() < 90 && (result = Material_FindPatchKV(prefix, "<DX90", kv)))
        return result;
    if (FeatureLevel() < 95 && (result = Material_FindPatchKV(prefix, "<DX95", kv)))
        return result;
    if (FeatureLevel() < 92 && (result = Material_FindPatchKV(prefix, "<DX90_20b", kv)))
        return result;
    if (FeatureLevel() >= 92 && (result = Material_FindPatchKV(prefix, ">=DX90_20b", kv)))
        return result;
    if (FeatureLevel() <= 90 && (result = Material_FindPatchKV(prefix, "<=DX90", kv)))
        return result;
    if (FeatureLevel() >= 90 && (result = Material_FindPatchKV(prefix, ">=DX90", kv)))
        return result;
    if (FeatureLevel() > 90 && (result = Material_FindPatchKV(prefix, ">DX90", kv)))
        return result;

    if (reinterpret_cast<int(*)(void*)>(g_MaterialSystem_141F03730[23])(&g_MaterialSystem_141F03730))
    {
        if ((result = Material_FindPatchKV(prefix, "hdr_dx9", kv)))
            return result;
        if ((result = Material_FindPatchKV(prefix, "hdr", kv)))
            return result;
    }
    else if ((result = Material_FindPatchKV(prefix, "ldr", kv)))
        return result;

    if (reinterpret_cast<bool(*)(void*)>(g_MaterialSystem_141F03730[26])(&g_MaterialSystem_141F03730))
        if ((result = Material_FindPatchKV(prefix, "srgb", kv)))
            return result;
    if (FeatureLevel() >= 90 && (result = Material_FindPatchKV(prefix, "dx9", kv)))
        return result;
    return nullptr;
}
