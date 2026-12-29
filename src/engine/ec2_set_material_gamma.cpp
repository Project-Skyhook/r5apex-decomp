// Source Engine engine: SetMaterialGamma implementation.
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct Command
{
    int reserved, count;
    byte storage[0x408];
    const char* args[64];
};
struct MaterialConfig
{
    byte reserved0[0x1c];
    float gamma;
    byte reserved1[0x1c];
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[48];
        const MaterialConfig* (*GetConfig)(MaterialSystem*);
        void (*ApplyConfig)(MaterialSystem*, const MaterialConfig*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" const float g_MaxGamma_1415BBEB4;

}

// @decomp va=0x14024a290 symbol=SetMaterialGamma_14024A290 status=cleaned name=SetMaterialGamma subsys=engine_core
extern "C" DECOMP_NOINLINE void SetMaterialGamma_14024A290(const Command* command)
{
    if (command->count < 2)
        return;
    float gamma = static_cast<float>(atof(command->args[1]));
    if (gamma >= 0.1f && g_MaxGamma_1415BBEB4 >= gamma)
    {
        MaterialConfig config = *g_Materials_14D40B378->methods->GetConfig(g_Materials_14D40B378);
        config.gamma = gamma;
        g_Materials_14D40B378->methods->ApplyConfig(g_Materials_14D40B378, &config);
    }
}
