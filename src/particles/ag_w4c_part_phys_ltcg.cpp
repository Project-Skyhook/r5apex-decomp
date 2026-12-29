// @decomp-ltcg
// Source Engine physics velocity helpers with LTCG register preservation.

#include "tier0/platform.h"

struct Vec3
{
    float x;
    float y;
    float z;
};

struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct PhysGlobal
{
    u8    pad_00[0x10];
    void* staticPhys;
};

struct PhysCoreObj
{
    u8  pad_00[0x48];
    s32 lockCount;
};

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];
extern PhysGlobal*    g_pPhysGlobal_14172c018;

void __fastcall Phys_Unlink_140f6e6d0(void* obj);
}

static volatile u64 g_physWakeSink;

// Leaf helper preserving callee-saved registers under LTCG.
static DECOMP_NOINLINE void Phys_Wake_140aa66a0(void* obj)
{
    g_physWakeSink += reinterpret_cast<u64>(obj);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_phys_ltcg(void* obj)
{
    Phys_Wake_140aa66a0(obj);
}

static FORCEINLINE void* ResolveEntityHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ent;
}

// @decomp va=0x140f635b0 symbol=PhysObj_AddVelocity_140F635B0 status=cleaned name=sub_140f635b0 subsys=particles
extern "C" DECOMP_NOINLINE void PhysObj_AddVelocity_140F635B0(u8* self, const Vec3* vel, const Vec3* angVel)
{
    Vec3 tmp;
    const Vec3* pAng = nullptr;
    if (angVel)
    {
        pAng = &tmp;
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(u8*, Vec3*, const Vec3*)>(vtbl[0x178 / 8])(self, &tmp, angVel);
    }
    u8* obj = *reinterpret_cast<u8**>(self + 0x08);
    PhysCoreObj* phys = *reinterpret_cast<PhysCoreObj**>(obj);
    if (phys != g_pPhysGlobal_14172c018->staticPhys)
    {
        u8* owner = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(obj + 0x270) + 0x18);
        if (ResolveEntityHandle(*reinterpret_cast<u32*>(owner + 0x310)) != nullptr)
            return;
        Phys_Unlink_140f6e6d0(obj);
    }
    else if (!(obj[0x40] & 4))
    {
        ++phys->lockCount;
        Phys_Wake_140aa66a0(obj);
        --(*reinterpret_cast<PhysCoreObj**>(obj))->lockCount;
    }
    if (vel)
    {
        *reinterpret_cast<float*>(obj + 0x1b0) += vel->x;
        *reinterpret_cast<float*>(obj + 0x1b4) += vel->y;
        *reinterpret_cast<float*>(obj + 0x1b8) += vel->z;
    }
    if (pAng)
    {
        *reinterpret_cast<float*>(obj + 0x1c0) += pAng->x * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c4) += pAng->y * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c8) += pAng->z * 0.017453292f;
    }
}
