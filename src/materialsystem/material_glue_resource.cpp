#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MaterialKey
{
    void* identity;
    void* payload;
};
struct Resource
{
    byte storage[0x130];
};
struct ResourceIndex
{
    u16 material;
    u16 resource;
    u16 property;
};
struct MaterialGlue
{
    byte reserved[0x10];
    void* identity;
};

extern "C" MaterialKey g_MaterialKeys_16721DAC0[];
extern "C" ResourceIndex* g_ResourceIndices_16723FB00;
extern "C" int* g_ResourceIndexSlots_16723FB08;
extern "C" u32 g_ResourceSlotMask_16723FB20;
extern "C" Resource g_MaterialResources_1635C7990[];
}

// @decomp va=0x1403b47a0 symbol=MaterialGlue_GetResource_1403B47A0 status=cleaned name=CMaterialGlue::vfunc_97 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Resource* MaterialGlue_GetResource_1403B47A0(const MaterialGlue* material, u16 property)
{
    void* identity = material->identity;
    ResourceIndex* entries = g_ResourceIndices_16723FB00;
    u32 slot = property * static_cast<u32>(reinterpret_cast<uintptr_t>(identity));
    for (;; ++slot)
    {
        slot &= g_ResourceSlotMask_16723FB20;
        const s64 index = g_ResourceIndexSlots_16723FB08[slot];
        if (static_cast<s32>(index) >= 0)
        {
            const ResourceIndex* entry = &entries[index];
            if (g_MaterialKeys_16721DAC0[entry->material].identity == identity && entry->property == property)
            {
                const u16 resource = entry->resource;
                if (resource == 0xfffe)
                    goto missing;
                _ReadBarrier();
                if (resource == 0xffff)
                    goto missing;
                return &g_MaterialResources_1635C7990[resource];
            }
        }
        else if (static_cast<s32>(index) == -1)
            break;
        _ReadWriteBarrier();
    }
missing:
    return nullptr;
}
