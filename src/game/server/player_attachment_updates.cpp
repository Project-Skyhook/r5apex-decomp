#include "tier0/platform.h"

namespace
{
struct Handle { u32 index; };

struct Player
{
    byte pad[0x6390];
    Handle handles[3];
    byte gap[0x7238 - 0x639c];
    void* controller;
};

struct Entry
{
    void* entity;
    u32 serial;
    byte pad[36];
};

extern "C" Entry g_entInfoList_14241F1A8[];
extern "C" void UpdateController_140F7ABF0(void*);
extern "C" void UpdateEntity_140B6C460(void*, u32);
}

// @decomp va=0x140dd8480 size=137 symbol=UpdatePlayerAttachments_140DD8480 status=cleaned name=UpdatePlayerAttachments subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePlayerAttachments_140DD8480(Player* self, u32 arg)
{
    UpdateController_140F7ABF0(self->controller);
    Handle* it = self->handles;
    Handle* end = it + 3;
    while (it != end)
    {
        u32 handle = it->index;
        if (handle != 0xffffffffu)
        {
            Entry& slot = g_entInfoList_14241F1A8[static_cast<u16>(handle)];
            if (slot.serial == (handle >> 16) && slot.entity)
                UpdateEntity_140B6C460(slot.entity, arg);
        }
        ++it;
    }
}
