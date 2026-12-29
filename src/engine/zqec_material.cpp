// Engine client: dispatches material system commands for the active material.
#include "tier0/platform.h"

namespace
{
struct Material
{
    virtual const char *GetName() = 0;
};

struct MaterialSystem
{
    struct Methods
    {
        void *pad[92];
        void (*command92)(MaterialSystem *, const char *, bool);
        void *pad2[7];
        void (*command100)(MaterialSystem *, const char *);
    } *methods;
};
}

extern "C" Material *FindMaterial_14020B4A0();
extern "C" MaterialSystem *g_MaterialSystem_14D40B378;

// @decomp va=0x14020b400 symbol=MaterialCommand_14020B400 status=cleaned name=MaterialCommand_20B400 subsys=engine_core
extern "C" NOINLINE void MaterialCommand_14020B400()
{
    Material *material = FindMaterial_14020B4A0();
    if (material)
        g_MaterialSystem_14D40B378->methods->command100(g_MaterialSystem_14D40B378, material->GetName());
}

// @decomp va=0x14020b450 symbol=MaterialCommand_14020B450 status=cleaned name=MaterialCommand_20B450 subsys=engine_core
extern "C" NOINLINE void MaterialCommand_14020B450()
{
    Material *material = FindMaterial_14020B4A0();
    if (material)
        g_MaterialSystem_14D40B378->methods->command92(g_MaterialSystem_14D40B378, material->GetName(), true);
}
