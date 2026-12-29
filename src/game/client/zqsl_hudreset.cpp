#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NPC { byte pad[0x1754]; float times[3]; };
struct Player
{
    struct Methods
    {
        void* pad[0x528/8];
        bool (*IsNPC)(Player*);
        void* pad2[3];
        NPC* (*GetNPC)(Player*);
    }* methods;
    byte pad[0x50];
    u32 flags;
    byte pad2[0x730-0x5c];
    bool excluded;
    byte pad3[0x9e8-0x731];
    u64 mask;
    byte pad4[0x1340-0x9f0];
    float times[3];

    FORCEINLINE bool Eligible() { return !(flags & 1) && (mask & 1); }
};
struct Node { Player* player; u16 previous, next; u32 unused; };
extern "C" Player** g_Others_14231EB30;
extern "C" int g_NumOthers_14231EB48;
extern "C" Node* g_Nodes_14233F328;
extern "C" u16 g_First_14233F340;
extern "C" Player** g_Decoys_164C7C8E0;
extern "C" s64 g_NumDecoys_164C7C8F8;
struct Entity
{
    struct Table { void* slots[170]; Player* (*GetPlayer)(Entity*); }* methods;
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[24];
};
struct Globals
{
    byte pad[0x34];
    int maxPlayers;
};
extern "C" Slot g_Entities_141F33F58[];
extern "C" Globals* g_Globals_14171F448;
static FORCEINLINE Player* GetPlayer(s64 i, int n, Slot* forward, Slot* reverse, int limit)
{
    if (i < 1 || n > limit)
        return nullptr;
    Slot* slot;
    if (i <= -2)
        slot = reinterpret_cast<Slot*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)reverse)));
    else if (i < 0)
        return nullptr;
    else
        slot = forward;
    auto* handle = slot->handle;
    if (!handle)
        return nullptr;
    auto* entity = handle->methods->GetEntity(handle);
    return entity ? entity->methods->GetPlayer(entity) : nullptr;
}


}

// @decomp va=0x14096d280 symbol=ResetHudTimes_14096D280 status=cleaned name=Hud__ResetTimes subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResetHudTimes_14096D280()
{
    Player* players[128];
    int count = 0;
    int i = 1;
    int limit = g_Globals_14171F448->maxPlayers;
    if (i <= limit)
    {
        Slot* forward = &g_Entities_141F33F58[1];
        Slot* reverse = &g_Entities_141F33F58[16381];
        s64 index = i;
        do
        {
            Player* player = GetPlayer(index, i, forward, reverse, limit);
            if (player && player->Eligible())
            {
                if (s64(count) >= 128)
                    break;
                players[count++] = player;
            }
        } while (++i, index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index + 1)), --reverse, ++forward, i <= (limit = g_Globals_14171F448->maxPlayers));
    }

    Player** others = g_NumOthers_14231EB48 > 0 ? g_Others_14231EB30 : nullptr;
    int n = g_NumOthers_14231EB48 < 128 - count ? g_NumOthers_14231EB48 : 128 - count;
    for (int j = 0; j < n; ++j)
        if (others[j]->Eligible())
            players[count++] = others[j];
    for (u16 j = g_First_14233F340; j != 0xffff && s64(count) < 128; j = g_Nodes_14233F328[j].next)
    {
        Player* player = g_Nodes_14233F328[j].player;
        if (player->mask & 1)
            players[count++] = player;
    }
    // Decoy registration supplies non-null entries for the mask test.
    u64 decoys;
    _addcarry_u64(0, 0, g_NumDecoys_164C7C8F8, &decoys);
    for (int j = 0; j < int(decoys) && s64(count) < 128; ++j)
    {
        Player* player = g_Decoys_164C7C8E0[j];
        if (player && ((player->flags & 1) || player->excluded))
            continue;
        if (player->mask & 1)
            players[count++] = player;
    }
    for (int j = 0; j < count; ++j)
    {
        Player* player = players[j];
        if (player->methods->IsNPC(player))
        {
            NPC* npc = player->methods->GetNPC(player);
            npc->times[2] = npc->times[1] = npc->times[0] = -1000.0f;
        }
        else
            player->times[2] = player->times[1] = player->times[0] = -1000.0f;
    }
}
