#include "game/client/entity_handle_lookup.h"
// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/pointer_bits.h"

namespace
{
struct Entity
{
    byte pad[0x7FC];
    bool ready;
};
struct Player
{
    struct Functions
    {
        void* reserved[151];
        bool (*isActive)(Player*);
    } *vtable;

    byte pad[0x16B0 - 8];
    byte inventory[0x1788 - 0x16B0];
    unsigned primary;
    byte pad1[0x2668 - 0x178C];
    unsigned attachment;
    byte pad2[0x2860 - 0x266C];
    unsigned equipment;
    byte pad3[0x2898 - 0x2864];
    unsigned accessory;
    byte pad4[0x3140 - 0x289C];
    unsigned viewModel;
    byte pad5[0x3A92 - 0x3144];
    bool enabled;
    byte pad6[0x403C - 0x3A93];
    unsigned extra[2];
};

extern "C" int g_State_142331238;
extern "C" void QueueEntity_14071B5E0(unsigned*, int);
extern "C" void ProcessPlayer_140620530(Player*);
extern "C" void ProcessInventory_14066DA90(void*);

FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = static_cast<u16>(handle);
    return ClientHandles::g_ClientEntList_141F33F58[index].serial == (handle >> 16) ? reinterpret_cast<Entity*>(ClientHandles::g_ClientEntList_141F33F58[index].entity) : nullptr;
}

FORCEINLINE void Queue(unsigned handle, int mode)
{
    if (g_State_142331238 != 20)
        QueueEntity_14071B5E0(&handle, mode);
}

FORCEINLINE void Process(unsigned handle, int mode)
{
    if (handle != ~0u)
    {
        Entity* entity = Resolve(handle);
        if (!entity || !entity->ready)
            Queue(handle, mode);
    }
}
}

// @decomp va=0x14066df40 symbol=Player_ProcessDependents status=cleaned name=C_Player::vfunc_130 subsys=client_entities
extern "C" void Player_ProcessDependents(Player* player)
{
    if (!player || !player->vtable->isActive(player) || !player->enabled)
        return;

    player = PointerOps::ThroughSimd(player);
    ProcessPlayer_140620530(player);
    player = PointerOps::ThroughSimd(player);
    Process(player->primary, 2);
    player = PointerOps::ThroughSimd(player);
    ProcessInventory_14066DA90(player->inventory);
    Process(player->equipment, 2);
    Process(player->accessory, 2);
    Process(player->attachment, 2);
    unsigned viewModel = PointerOps::ThroughCarry(player)->viewModel;
    if (viewModel != ~0u)
    {
        const int index = viewModel == ~0u ? 0xffff : static_cast<u16>(viewModel);
        const auto tag = viewModel >> 16;
        if (ClientHandles::g_ClientEntList_141F33F58[index].serial != tag || !ClientHandles::g_ClientEntList_141F33F58[index].entity)
        {
            Entity* entity = Resolve(viewModel);
            if (!entity || !entity->ready)
                Queue(viewModel, 1);
        }
    }
    Queue(player->extra[0], 2);
    Queue(player->extra[1], 2);
}
