// @decomp-ltcg

#include "game/server/event_queue.h"
#include "mathlib/vector.h"

using namespace ServerEventQueue;

static DECOMP_NOINLINE void CancelEvents_140D0E990(void* context, Entity* caller)
{
    _addcarry_u64(0, 0, reinterpret_cast<u64>(caller), reinterpret_cast<u64*>(&caller));
    ServerEventQueue::CancelForCaller(caller);
}

namespace
{
struct GlobalVarsPlayer
{
    u8 pad_00[0x10];
    float curtime;
    u8 pad_14[0x20];
    s32 maxClients;         // +0x34
    u8 pad_38[0x40];
    u8* edictBase;          // +0x78
};
}

extern "C" GlobalVarsPlayer* g_pGlobals_14d4ec368;
extern "C" s32 g_activeClientIdx_14d4ecbf4;

template <bool checkPlayer = true, typename Action>
static FORCEINLINE void WithActivePlayer(Action action)
{
    s32 idx = g_activeClientIdx_14d4ecbf4 + 1;
    if (idx <= 0)
        return;
    GlobalVarsPlayer* g = g_pGlobals_14d4ec368;
    u8* player = nullptr;
    if (idx <= g->maxClients)
    {
        if (static_cast<s16>(idx) == -1)
            return;
        player = *reinterpret_cast<u8**>(g->edictBase + static_cast<s64>(static_cast<s16>(idx)) * 8 + 0x3c040);
        if (!player || *reinterpret_cast<s32*>(player + 0x6300) == 2)
            return;
    }
    _ReadWriteBarrier();
    if (!player)
        return;
    if (!checkPlayer || reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(player))[0x2e8 / 8])(player))
        action(player);
}

// @decomp va=0x140d000b0 size=119 symbol=Ent_CancelLocalPlayerEvents_140D000B0 status=cleaned name=sub_140d000b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_CancelLocalPlayerEvents_140D000B0()
{
    WithActivePlayer([](u8* player) {
        CancelEvents_140D0E990(nullptr, reinterpret_cast<Entity*>(player));
    });
}

// @decomp va=0x140d31670 size=130 symbol=ClampLocalPlayerTime_140D31670 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClampLocalPlayerTime_140D31670()
{
    WithActivePlayer([](u8* player) {
        float& timer = *reinterpret_cast<float*>(player + 0x6c2c);
        float now = g_pGlobals_14d4ec368->curtime;
        timer = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(timer), _mm_set_ss(now)));
    });
}

extern "C" void GetEyePos_140BF78F0(u8*, Vector*);
extern "C" void ApplyViewEffect_140E03E70(const Vector*, float, float);

// @decomp va=0x140e05e20 size=112 symbol=TriggerLocalPlayerViewEffect_140E05E20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerLocalPlayerViewEffect_140E05E20()
{
    WithActivePlayer<false>([](u8* player) {
        Vector pos;
        GetEyePos_140BF78F0(player, &pos);
        ApplyViewEffect_140E03E70(&pos, 750.0f, 100.0f);
    });
}
