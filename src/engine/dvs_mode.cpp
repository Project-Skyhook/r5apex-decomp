#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
struct Command
{
    int reserved;
    int argc;
    byte pad08[0x408];
    const char* argv[64];
};
struct MaterialSettings
{
    byte pad00[0x18];
    u8 mode;
    byte pad19[0x23];
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad00[48];
        const MaterialSettings* (*GetSettings)(MaterialSystem*);
        void (*ApplySettings)(MaterialSystem*, MaterialSettings*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x14024a180 symbol=SetDvsMode status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void SetDvsMode(const Command* args)
{
    if (args->argc < 2)
        return;
    u8 mode = u8(ParseInt_1411ADD80(args->argv[1]));
    if (mode && mode != 12)
        return;
    ConVarRef dvs("dvs_enable");
    if (mode != 12)
        dvs.object->methods->SetInt(dvs.object, 0);
    MaterialSettings settings = *g_MaterialSystem_14D40B378->methods->GetSettings(g_MaterialSystem_14D40B378);
    settings.mode = mode;
    g_MaterialSystem_14D40B378->methods->ApplySettings(g_MaterialSystem_14D40B378, &settings);
}
