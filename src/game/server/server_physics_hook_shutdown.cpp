#include "tier0/platform.h"
#include <string.h>

namespace
{
struct IMemAlloc { void** vftable; };
}

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    extern u8* g_pPhysWorld_14172C018;
    extern u8 g_PhysMgr_142392EE8[];
    extern u8* g_pPhysEnv_14D4EB688;
    extern void* g_pPhysObj_14D4EA6B0;
    extern u8* g_pPhysList_14D4ECBC0;
    extern void* g_pPhysFree_1423A21A0;
    extern s32 g_PhysFreeCount_1423A218C;
    extern u32 g_PhysHandle_165DB1CAC;
    extern u8 g_bPhysActive_14D4ECF95;
    extern u8 g_PhysZeroBuf_165DB1D00[];
    IMemAlloc* CreateGlobalMemAlloc();
    void FreeBlock_14117FCF0(void* ptr, s32 sz);
    void PhysHandleClose_14045BF20(u32 h, s32 z, s64 m1);
    void PhysCb_140F62C00();
    void ReleaseOwnedPhysicsStorage_140A844A0(void* world);
}

static FORCEINLINE void FreeMem(void*& p)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    (*reinterpret_cast<void (**)(IMemAlloc*, void*)>(g_pMemAlloc_14D40B538->vftable + 5))(
        g_pMemAlloc_14D40B538, p);
}

// @decomp va=0x140d77420 size=348 symbol=CPhysicsHook_Shutdown_140D77420 status=cleaned name=CPhysicsHook::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsHook_Shutdown_140D77420(u8* __restrict self)
{
    u8* w = g_pPhysWorld_14172C018;
    if (!w || !*reinterpret_cast<void**>(w) || !*reinterpret_cast<void**>(w + 8))
        return;
    (*reinterpret_cast<void (**)(void*)>(*reinterpret_cast<u8**>(g_PhysMgr_142392EE8) + 0x28))(g_PhysMgr_142392EE8);
    (*reinterpret_cast<void (**)(u8*, void*)>(*reinterpret_cast<u8**>(g_pPhysEnv_14D4EB688) + 0x48))(g_pPhysEnv_14D4EB688, g_pPhysObj_14D4EA6B0);
    g_pPhysObj_14D4EA6B0 = nullptr;
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(g_pPhysEnv_14D4EB688) + 0x60))(g_pPhysEnv_14D4EB688);
    u8* list = g_pPhysList_14D4ECBC0;
    if (list)
    {
        u8* node = *reinterpret_cast<u8**>(list + 8);
        while (node)
        {
            u8* next = *reinterpret_cast<u8**>(node + 8);
            --g_PhysFreeCount_1423A218C;
            *reinterpret_cast<void**>(node) = g_pPhysFree_1423A21A0;
            g_pPhysFree_1423A21A0 = node;
            node = next;
        }
        *reinterpret_cast<void**>(list + 8) = nullptr;
        FreeBlock_14117FCF0(list, 0x10);
    }
    *reinterpret_cast<s32*>(self + 0x20) = 0;
    *reinterpret_cast<s32*>(self + 0x40) = 0;
    *reinterpret_cast<s32*>(self + 0x60) = 0;
    g_pPhysList_14D4ECBC0 = nullptr;
    if (*reinterpret_cast<s64*>(self + 0x58) >= 0)
    {
        void*& p = *reinterpret_cast<void**>(self + 0x48);
        if (p)
        {
            FreeMem(p);
            *reinterpret_cast<void**>(self + 0x48) = nullptr;
        }
        *reinterpret_cast<u64*>(self + 0x50) = 0;
    }
    if (g_PhysHandle_165DB1CAC)
    {
        PhysHandleClose_14045BF20(g_PhysHandle_165DB1CAC, 0, -1);
        g_PhysHandle_165DB1CAC = 0;
    }
    g_bPhysActive_14D4ECF95 = 0;
    PhysCb_140F62C00();
    ReleaseOwnedPhysicsStorage_140A844A0(g_pPhysWorld_14172C018);
    memset(g_PhysZeroBuf_165DB1D00, 0, 0x800);
}
