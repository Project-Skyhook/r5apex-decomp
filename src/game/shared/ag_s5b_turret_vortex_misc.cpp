// Source Engine: Client turret name notification and vortex sphere update vfuncs.
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x10];
    float frametime; // 0x10
};

struct ClientVortexDraw
{
    uint8_t pad_0000[0x9e0];
    uint8_t m_bUseAlt; // 0x9e0
};

struct StringPool
{
    struct Methods
    {
        void* pad[2];
        void (*dispatch)(StringPool*, const char*);
    }* methods;
};

typedef void (*VortexDrawFn)(void* baseEnt, float frametime);
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" StringPool* g_TurretPool_14D413E20;
extern "C" const char* Turret_GetName_1407DBD40(void* self);
extern "C" void VortexSphere_DrawAlt_1409FBCF0(void* baseEnt);

// @decomp va=0x1409f9c10 symbol=C_Turret_NotifyName_1409F9C10 status=cleaned name=C_Turret::vfunc_26 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Turret_NotifyName_1409F9C10(void* self)
{
    const char* name = Turret_GetName_1407DBD40(self);
    if (name && name[0])
        g_TurretPool_14D413E20->methods->dispatch(g_TurretPool_14D413E20, name);
}

// @decomp va=0x1409fda90 symbol=C_VortexSphere_Update_1409FDA90 status=cleaned name=C_VortexSphere::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_VortexSphere_Update_1409FDA90(ClientVortexDraw* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x20;
    if (self->m_bUseAlt)
    {
        VortexSphere_DrawAlt_1409FBCF0(base);
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(base);
    reinterpret_cast<VortexDrawFn>(vtbl[0x3a0 / 8])(base, gpGlobals_Client_14171F448->frametime);
}
