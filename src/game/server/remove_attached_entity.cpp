#include "game/server/entity_slot_handle.h"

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
struct Carrier
{
    u8 reserved[0x58];
    short index;
    u8 pad[0x6924 - 0x5a];
    ServerHandles::SlotHandle attached;
};
extern "C" Globals* g_Globals_14D4EC368;
struct Vector { float x, y, z; };
extern "C" void CalculatePosition_140D00790(u8*);
extern "C" void SetPosition_140D01340(Carrier*, const Vector&);
extern "C" void RemoveEntity_140E37010(u8*);
}

// @decomp va=0x140ddcf50 size=232 symbol=RemoveAttachedEntity_140DDCF50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveAttachedEntity_140DDCF50(Carrier* self)
{
    if (u8* entity = self->attached.Resolve<false>())
    {
        if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
            CalculatePosition_140D00790(entity);
        Vector origin = *reinterpret_cast<Vector*>(entity + 0x450);
        SetPosition_140D01340(self, origin);
        RemoveEntity_140E37010(entity + 0x40);
    }
    if (self->attached.Resolve<false>())
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Globals_14D4EC368->table->flags[self->index], 0x200);
        self->attached.index = ~0u;
    }
}
