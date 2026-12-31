// @decomp-flags /volatile:iso
#include "tier0/memalloc.h"
#include <cstring>
#include "game/client/entity_root_parent.h"

namespace
{
struct Drone
{
    void* methods;
    void* reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* model;
};
struct DroneHandle
{
    u16 index, serial;
};

extern "C" byte g_DroneMethods_1413CC278[];
extern "C" byte g_DroneRenderable_1413E4CC0[];
extern "C" byte g_DroneNetworkable_1413E7650[];
extern "C" byte g_DroneThinkable_1413DEF88[];
extern "C" byte g_DroneModel_1413E6BB8[];
extern "C" DroneHandle g_DroneHandle_14173DAA4;
extern "C" float g_DroneTime_14D413E40;
extern "C" void DestroyClientNPC_1405DD520(Drone*);
extern "C" void DeleteSized_1401B3280(void*, size_t);

static FORCEINLINE Drone* ResolveActiveDrone()
{
    u32 handle;
    std::memcpy(&handle, &g_DroneHandle_14173DAA4, sizeof(handle));
    if (handle == 0xffffffff)
        return nullptr;
    auto* slots = g_entList_141f33f58;
    const int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u16>(handle)));
    const EntSlot& entry = slots[index];
    const auto serial = static_cast<const volatile DroneHandle&>(g_DroneHandle_14173DAA4).serial;
    return entry.serial == serial ? reinterpret_cast<Drone*>(entry.ent) : nullptr;
}
}

// @decomp va=0x14063def0 symbol=ScalarDeletingDtor_14063def0 status=cleaned name=DestroyClientDrone subsys=client_entities
extern "C" DECOMP_NOINLINE Drone* ScalarDeletingDtor_14063def0(Drone* self, unsigned flags)
{
    self->methods = g_DroneMethods_1413CC278;
    self->renderable = g_DroneRenderable_1413E4CC0;
    self->networkable = g_DroneNetworkable_1413E7650;
    self->thinkable = g_DroneThinkable_1413DEF88;
    self->model = g_DroneModel_1413E6BB8;

    if (self == ResolveActiveDrone())
    {
        const u32 invalid = 0xffffffff;
        std::memcpy(&g_DroneHandle_14173DAA4, &invalid, sizeof(invalid));
        g_DroneTime_14D413E40 = 0.0f;
    }

    DestroyClientNPC_1405DD520(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->FreeImpl(self);
        }
        else
            DeleteSized_1401B3280(self, 0x1a80);
    }
    return self;
}
