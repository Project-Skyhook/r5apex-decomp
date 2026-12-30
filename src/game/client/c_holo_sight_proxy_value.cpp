#include "tier0/platform.h"

namespace
{
struct Player
{
    byte reserved[0x730];
    bool inactive;
    byte gap[0x1790 - 0x731];
    float start, end;
};
struct Slot
{
    Player* player;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_Slots_141F33F58[];
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" volatile Handle g_PlayerHandle_14172E9CC;
extern "C" float GetValue_140865D90(Player*);
extern "C" void SetValue_1406E7A50(void*, float);
}

// @decomp va=0x14073c4e0 symbol=UpdatePlayerValue_14073C4E0 status=cleaned name=UpdatePlayerValue subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePlayerValue_14073C4E0(void* self)
{
    const u32 handle = g_PlayerHandle_14172E9CC.raw;
    if (handle == ~0u)
        return;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    if (slot.serial != g_PlayerHandle_14172E9CC.parts.serial)
        return;
    if (slot.player)
        SetValue_1406E7A50(self, GetValue_140865D90(slot.player));
}
