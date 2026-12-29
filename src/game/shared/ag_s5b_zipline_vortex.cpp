// Source Engine: Client zipline and vortex sphere virtual method implementations.
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x10];
    float frametime; // 0x10
};

struct ZiplineSystem
{
    struct Methods
    {
        void* pad[2];
        bool (*registerEntity)(ZiplineSystem*, void*);
    }* methods;
};

struct ClientZipline
{
    uint8_t pad_0000[0xe30];
    int32_t m_mode;     // 0xe30
    uint8_t pad_0e34[0x1bc];
    uint32_t m_value;   // 0xff0
};

struct ClientVortexSphere
{
    uint8_t pad_0000[0x440];
    uint8_t m_effectList[0x80]; // 0x440
    int32_t m_activeCount;      // 0x4c0
};

typedef void (*UpdateVortexFn)(void* baseEnt, float frametime);
} // namespace

extern "C" ZiplineSystem g_ZiplineSystem_1422C98C8;
extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" void VortexSphere_BaseOnDataChanged_14061DE50(ClientVortexSphere* self, int32_t updateType);
extern "C" void VortexSphere_CleanupEffects_1407F17D0(void* effectList);

// @decomp va=0x140a0f590 symbol=C_Zipline_OnPostData_140A0F590 status=cleaned name=C_Zipline::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int32_t C_Zipline_OnPostData_140A0F590(
    ClientZipline* self,
    void* arg1,
    void* arg2,
    const uint32_t* pValue)
{
    (void)arg1;
    (void)arg2;
    if (self->m_mode <= 1)
        return 0;

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x10;
    if (g_ZiplineSystem_1422C98C8.methods->registerEntity(&g_ZiplineSystem_1422C98C8, base))
        self->m_value = *pValue;
    return 1;
}

// @decomp va=0x1409fda30 symbol=C_VortexSphere_OnDataChanged_1409FDA30 status=cleaned name=C_VortexSphere::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_VortexSphere_OnDataChanged_1409FDA30(
    ClientVortexSphere* self,
    int32_t updateType)
{
    VortexSphere_BaseOnDataChanged_14061DE50(self, updateType);
    if (updateType == 1)
    {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x18;
        void** vtbl = *reinterpret_cast<void***>(base);
        reinterpret_cast<UpdateVortexFn>(vtbl[0x3a0 / 8])(base, gpGlobals_Client_14171F448->frametime);
    }

    if (self->m_activeCount != 0)
        self->m_activeCount = 0;

    VortexSphere_CleanupEffects_1407F17D0(self->m_effectList);
}
