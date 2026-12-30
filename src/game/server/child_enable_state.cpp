#include "game/server/entity_handle_lookup.h"

namespace
{
struct DirtyTable
{
    u8 reserved[0x40];
    short flags[1];
};
struct Globals
{
    u8 reserved[0x78];
    DirtyTable* table;
};
struct Child
{
    u8 reserved[0x58];
    short index;
    u8 gap[0xc8 - 0x5a];
    u32 flags;
};
struct Controller
{
    u8 reserved[0xb15];
    bool enabled;
    u8 gap[0xd14 - 0xb16];
    u32 handle;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void Refresh_140D649B0(Child*);
extern "C" void AddFlags_140B59DB0(Child*, int);

static FORCEINLINE Child* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    u32 index = handle == ~0u ? 65535u : handle & 65535u;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[index];
    return slot.serial == handle >> 16 ? reinterpret_cast<Child*>(slot.entity) : nullptr;
}
}

// @decomp va=0x140d6e040 size=246 symbol=SetChildEnabled_140D6E040 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetChildEnabled_140D6E040(Controller* self, bool enabled)
{
    self->enabled = enabled;
    if (enabled)
    {
        Child* child = Resolve(self->handle);
        u32 flags = child->flags;
        if (flags & 0x20)
        {
            u32 value = flags & ~0x20;
            if (flags != value)
            {
                if (child->index != -1)
                    _InterlockedOr16(&g_Globals_14D4EC368->table->flags[child->index], 0x200);
                child->flags = value;
            }
        }
        _InterlockedAnd16(&g_Globals_14D4EC368->table->flags[child->index], ~0x40);
        Refresh_140D649B0(child);
    }
    else
        AddFlags_140B59DB0(Resolve(self->handle), 0x20);
}
