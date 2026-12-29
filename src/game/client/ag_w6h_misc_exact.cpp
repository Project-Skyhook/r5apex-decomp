// Client entity exact-matched leaf and particle helpers (wave 6H).
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    f32 x, y, z;
};

struct ParticleData
{
    u8 pad00[0x0C];
    Vec3 m_vMin;
    u8 pad18[0x0C];
    Vec3 m_vMax;
    f32 m_fl30;
    f32 m_fl34;
    f32 m_fl38;
};

extern "C" {
    extern ParticleData g_PartEff_716;
    void sub_14061a4d0(void* p);
    void sub_14061a530(void* p);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x1407161b0 size=121 status=cleaned symbol=CParticleEffect_vfunc_24
extern "C" DECOMP_NOINLINE ParticleData* CParticleEffect_vfunc_24(u8* self)
{
    FieldRef<u64>(&g_PartEff_716, 0x30) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x08) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x18) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x10) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x20) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x28) = 0;
    g_PartEff_716.m_vMin.x = 1.0f;
    g_PartEff_716.m_vMin.y = 1.0f;
    g_PartEff_716.m_vMin.z = 1.0f;
    g_PartEff_716.m_vMax.x = FieldRef<f32>(self, 0x44);
    g_PartEff_716.m_vMax.y = FieldRef<f32>(self, 0x48);
    g_PartEff_716.m_vMax.z = FieldRef<f32>(self, 0x4C);
    return &g_PartEff_716;
}

// @decomp va=0x1406e4570 size=70 status=cleaned symbol=SetBit3AndNotify_6e4570
extern "C" DECOMP_NOINLINE void SetBit3AndNotify_6e4570(u8* self, bool set)
{
    u32 oldVal = FieldRef<u32>(self, 0xA34);
    u32 newVal = oldVal & ~8u;
    if (set)
        newVal |= 8u;
    if (oldVal != newVal)
    {
        FieldRef<u32>(self, 0xA34) = newVal;
        sub_14061a4d0(self);
        sub_14061a530(self);
    }
}
