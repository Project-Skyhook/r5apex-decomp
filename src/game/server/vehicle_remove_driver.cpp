#include "entity_slot_handle.h"

namespace
{
struct DirtyTable
{
    u8 reserved[0x40];
    short flags[0x8000];
};
struct Globals
{
    u8 reserved[0x78];
    DirtyTable* table;
};
struct Vehicle
{
    u8 reserved[0x58];
    short index;
    u8 pad[0x11f0 - 0x5a];
    ServerHandles::SlotHandle driver;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void RemoveDriver_140E3D810(Vehicle*, u8*);
}

// @decomp va=0x140e3d290 size=221 symbol=VehicleRemoveDriver_140E3D290 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VehicleRemoveDriver_140E3D290(Vehicle* self)
{
    if (!self->driver.Resolve<false>())
        Warning_1408DDB70("Cannot call VehicleRemoveDriver on a vehicle that does not have a driver!");
    RemoveDriver_140E3D810(self, self->driver.Resolve());
    if (self->driver.Resolve<false>())
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Globals_14D4EC368->table->flags[self->index], 0x200);
        self->driver.index = ~0u;
    }
}
