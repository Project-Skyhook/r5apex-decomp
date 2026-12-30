// @decomp-ltcg
#include "game/server/entity_handle_lookup.h"

namespace ServerEntityChain
{
using namespace ServerHandles;

struct Entity
{
    byte pad[0xc94];
    u32 link;

    FORCEINLINE Entity* Next() const
    {
        if (link == ~0u)
            return nullptr;
        Entry& slot = g_EntInfoList_14241F1A8[link & 0xffffu];
        return slot.serial == (link >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
    }
};

extern "C" u8 g_clsBase_142895798[];
extern "C" u8 g_clsTarget_14289aa08[];
extern "C" Entity* DynamicCast_Ent(Entity*, u32, void*, void*, int);

static FORCEINLINE void FollowChain(Entity* current, Entity* stopAt)
{
    for (;;)
    {
        Entity* next = current->Next();
        current = DynamicCast_Ent(next, 0, &g_clsBase_142895798, &g_clsTarget_14289aa08, 0);
        if (!current || current == stopAt)
            break;
    }
}

// @decomp va=0x140e04dc0 size=122 status=cleaned symbol=sub_140e04dc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void sub_140e04dc0(Entity* self, void*, void*, Entity* stopAt)
{
    FollowChain(self, stopAt);
}

static DECOMP_NOINLINE void FollowChain_140E04DC0(Entity* self, void*, void*, Entity* stopAt,
    void* = nullptr, void* = nullptr, void* = nullptr, void* = nullptr)
{
    FollowChain(self, stopAt);
}

// @decomp va=0x140e04e40 size=17 symbol=CheckEntityChain_140E04E40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CheckEntityChain_140E04E40(Entity* self)
{
    FollowChain_140E04DC0(self, nullptr, nullptr, self);
}
}
