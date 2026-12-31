// @decomp-flags /fp:precise
// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include "tier0/platform.h"

extern "C" u8* ModelData_ResolveEntry_14033DD80(void* studio, u32 idx);

namespace
{
struct CStudioHdr
{
    u8 pad_00[0x08];
    u8* m_pStudioHdr;
    u8* m_pVModel;
};
}

// @decomp va=0x1401d4730 symbol=Studio_InitPoseParameters_1401D4730 status=cleaned name=sub_1401d4730 subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_InitPoseParameters_1401D4730(CStudioHdr* studio, float* poseParams)
{
    s32 count;
    auto* virt = studio->m_pVModel;
    if (!virt)
    {
        auto* hdr = studio->m_pStudioHdr;
        count = hdr ? *reinterpret_cast<s32*>(hdr + 0x134) : 0;
    }
    else
        count = *reinterpret_cast<s32*>(virt + 0x60);

    u32 idx = 0;
    s64 slot = 0;
    do
    {
        poseParams[slot] = 0.5f;
        if (slot < count)
        {
            u8* desc = ModelData_ResolveEntry_14033DD80(studio, idx);
            float start = *reinterpret_cast<float*>(desc + 8);
            if (start < 0.0f)
            {
                float end = *reinterpret_cast<float*>(desc + 12);
                if (end > 0.0f)
                    poseParams[slot] = -(start / (end - start));
            }
        }
        ++idx;
        ++slot;
    } while (slot < 24);
}
