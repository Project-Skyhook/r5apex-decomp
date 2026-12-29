// Source Engine filesystem: GetVariant implementation.
#include "tier0/platform.h"

namespace
{
struct Material
{
    struct Methods
    {
        void* pad[21];
        bool (*needsCopy)(Material*);
        void* pad2[27];
        bool (*isTranslucent)(Material*);
        void* pad3[80];
        void (*copyState)(Material*, Material*);
    }* ops;
};

extern "C" Material* g_Variants_14C1DA630[][10];
}

// @decomp va=0x1403ad100 symbol=GetVariant_1403AD100 status=cleaned name=GetVariant subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* GetVariant_1403AD100(u32 group, u8 slot, Material* material)
{
    u32 index = group * 8;
    if (material->ops->isTranslucent(material))
        index |= 1;

    if (material->ops->needsCopy(material))
    {
        auto* variant = g_Variants_14C1DA630[index | 2][slot];
        variant->ops->copyState(variant, material);
        return variant;
    }
    return g_Variants_14C1DA630[index][slot];
}
