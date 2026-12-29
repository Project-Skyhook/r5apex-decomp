// Source Engine: Server grapple attached animation helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GrapplePlayer_f9c
{
    struct Vtbl
    {
        void* pad[93];
        bool (*IsPlayer)(GrapplePlayer_f9c*);
    }* methods;
    byte pad[0x58 - 8];
    short edictIndex;
    byte pad1[0x633c - 0x5a];
    unsigned hProxy;
    byte pad2[0x6780 - 0x6340];
    bool grappleAttached;
    byte pad3[0x67b8 - 0x6781];
    bool grappleActive;
    byte pad4[0x6914 - 0x67b9];
    int currentAnim;
    bool animPlaying;
};

struct GrappleProxy_f9c
{
    byte pad[0x68];
    const char* modelName;
};

struct GrappleEntInfo_f9c
{
    GrappleProxy_f9c* entity;
    unsigned serial;
    byte pad[36];
};

struct GrappleGlobals_f9c
{
    byte pad[0x78];
    short* edictFlags;
};

extern "C" GrappleEntInfo_f9c g_ServerEntList_14241F1A8[];
extern "C" GrappleGlobals_f9c* g_Globals_14D4EC368;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int LookupSequence_140B48740(GrappleProxy_f9c*, const char*);
extern "C" void PlayGrappleSeq_140F9C840(GrapplePlayer_f9c*, int, int);
} // namespace

// @decomp va=0x140f9cb50 symbol=PlayGrappleAttachedAnimation_140F9CB50 status=cleaned name=sub_140f9cb50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayGrappleAttachedAnimation_140F9CB50(GrapplePlayer_f9c* player, const char* name)
{
    if (!player || !player->methods->IsPlayer(player))
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Given entity is not a player\n");
    if (!name || !*name)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): No animation given\n");
    u32 h = player->hProxy;
    GrappleProxy_f9c* proxy = (h != ~0u && g_ServerEntList_14241F1A8[u16(h)].serial == (h >> 16))
        ? g_ServerEntList_14241F1A8[u16(h)].entity
        : nullptr;
    if (!proxy)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): No predicted first person proxy on player\n");
    int sequence = LookupSequence_140B48740(proxy, name);
    if (sequence <= -1)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Animation sequence '%s' not found on model '%s'\n", name, proxy->modelName);
    if (player->currentAnim && player->currentAnim != 5)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player is already playing an animation\n");
    if (!player->grappleActive)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player's grapple is not active\n");
    if (!player->grappleAttached)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player's grapple is not attached\n");
    PlayGrappleSeq_140F9C840(player, sequence, -1);
    if (player->edictIndex != -1)
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + 32 + player->edictIndex, 0x200);
    player->animPlaying = true;
}
