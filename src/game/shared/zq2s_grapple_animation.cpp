#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    struct Table
    {
        void* pad[93];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad1[0x633c - 0x5a];
    unsigned proxy;
    byte pad2[0x6780 - 0x6340];
    bool attached;
    byte pad3[0x67b8 - 0x6781];
    bool active;
    byte pad4[0x6914 - 0x67b9];
    int animation;
    bool playing;
    int sequence, nextSequence;
};
struct Proxy
{
    byte pad[0x58];
    short index;
    byte pad1[0xfc - 0x5a];
    bool enabled;
    byte pad2[0x4c4 - 0xfd];
    int flags;
    byte pad3[0xb60 - 0x4c8];
    byte layers[0xdc0 - 0xb60];
    bool animated;
};
struct EntityInfo
{
    Proxy* entity;
    unsigned serial;
    byte pad[36];
};
struct Globals
{
    byte pad[0x78];
    short* flags;
};
extern "C" EntityInfo g_Entities_14241F1A8[];
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void ResetAnimation_140B468C0(Proxy*);
extern "C" void ResetLayers_140C2F740(void*);
extern "C" void* GetModel_140B38A40(Proxy*);
extern "C" int FindGroup_140B4F470(Proxy*, const char*);
extern "C" void SetGroup_140B4F520(Proxy*, int, int);
extern "C" void Update_140BF5750(Player*);
extern "C" void Restore_140BF7F30(Player*);

static FORCEINLINE void Dirty(short index)
{
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}
static FORCEINLINE Proxy* Resolve(const unsigned& handle)
{
    unsigned copy;
    copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (copy == 0xffffffff)
        return nullptr;
    unsigned index = u16(handle);
    auto& info = g_Entities_14241F1A8[index];
    return info.serial == handle >> 16 ? info.entity : nullptr;
}
}

// @decomp va=0x140f9cd60 symbol=StopGrappleAnimation_140F9CD60 status=cleaned name=StopGrappleAnimation subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopGrappleAnimation_140F9CD60(Player* player)
{
    if (player->animation != 5)
        return;
    Dirty(player->index);
    player->animation = 0;
    _ReadWriteBarrier();

    Proxy* proxy = Resolve(player->proxy);
    if (proxy->animated)
        ResetAnimation_140B468C0(proxy);
    if (proxy->enabled)
    {
        Dirty(proxy->index);
        proxy->enabled = false;
    }
    if (proxy->flags)
    {
        Dirty(proxy->index);
        proxy->flags = 0;
    }
    ResetLayers_140C2F740(proxy->layers);
    if (GetModel_140B38A40(proxy))
    {
        int normal = FindGroup_140B4F470(proxy, "glove_default");
        if (normal >= 0)
        {
            int animated = FindGroup_140B4F470(proxy, "glove_animated");
            if (animated >= 0)
            {
                SetGroup_140B4F520(proxy, normal, 1);
                SetGroup_140B4F520(proxy, animated, 0);
            }
        }
    }
    Update_140BF5750(player);
    if (player->active && player->playing)
        Restore_140BF7F30(player);
    Dirty(player->index);
    player->sequence = -1;
    _ReadWriteBarrier();
    Dirty(player->index);
    player->nextSequence = -1;
}
