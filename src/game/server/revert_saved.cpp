// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include <intrin.h>
#include <stddef.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace RevertSavedInput
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime;    // +0x10
    byte pad14[0x20];
    s32 maxClients;   // +0x34
    byte pad38[0x40];
    byte* pEdicts;    // +0x78
};

struct IEngineServer
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual bool IsMultiplayer() = 0; // +0x18
};

struct Player
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;      // +0x234
    byte pad238[0x5ba8];
    void** m_pNetVtbl;   // +0x5de0
    byte pad5DE8[0x74];
    u8 m_bFlag5E5C;      // +0x5e5c
    byte pad5E5D[0x4a3];
    s32 m_iState6300;    // +0x6300
};

struct RevertSaved
{
    byte pad00[0x38];
    void* m_pfnThink;    // +0x38
    byte pad40[0xa0];
    u32 m_Color;
    byte padE4[0xa2c];
    float m_flDuration;  // +0xb10
    float m_flHoldTime;  // +0xb14
    float m_flLoadTime;  // +0xb18
};

extern "C" GlobalVars* gpGlobals_14D4EC368;
extern "C" IEngineServer* g_pEngineServer_14D4EC388;
extern "C" void ScreenFade_140E38170(void* output, float hold, float load);
extern "C" void SetNextThink_140B5CEC0(RevertSaved* self, float time, const char* ctx);
extern "C" void* Player_EngineCmdB8_SEO2();

using NotifyFn = void (*)(void*, void*);

static FORCEINLINE void BeginReload(RevertSaved* self)
{
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + self->m_flDuration, nullptr);
    self->m_pfnThink = reinterpret_cast<void*>(&Player_EngineCmdB8_SEO2);
    if (g_pEngineServer_14D4EC388->IsMultiplayer())
        return;

    Player* player = nullptr;
    if (gpGlobals_14D4EC368->maxClients >= 1)
    {
        player = *reinterpret_cast<Player**>(gpGlobals_14D4EC368->pEdicts + 0x3c048);
        if (!player || player->m_iState6300 == 2)
            return;
    }
    if (!(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(player)))))
        return;

    if (player->m_bFlag5E5C != 1)
    {
        reinterpret_cast<NotifyFn>(player->m_pNetVtbl[0])(&player->m_pNetVtbl, &player->m_bFlag5E5C);
        player->m_bFlag5E5C = 1;
    }

    u32* flags = &player->m_fEffects;
    u32 newFlags = *flags | 0x8010u;
    if (*flags != newFlags)
    {
        Player* owner = reinterpret_cast<Player*>(reinterpret_cast<u8*>(flags) - offsetof(Player, m_fEffects));
        reinterpret_cast<NotifyFn>(owner->vtbl[0x6f8 / 8])(owner, flags);
        *flags = newFlags;
    }
}
} // namespace RevertSavedInput

// @decomp va=0x140dc8a60 size=247 symbol=CRevertSaved_InputReload_140DC8A60 status=cleaned name=CRevertSaved::vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CRevertSaved_InputReload_140DC8A60(RevertSavedInput::RevertSaved* self, s32, s32, s32, u8 flags)
{
    using namespace RevertSavedInput;
    if (!(flags & 1))
        return;

    ScreenFade_140E38170(&self->m_Color, self->m_flHoldTime, self->m_flLoadTime);
    BeginReload(self);
}

// @decomp va=0x140dc8b60 size=244 symbol=CRevertSaved_StartFade_140DC8B60 status=cleaned name=CRevertSaved::StartFade subsys=server_and_world
extern "C" DECOMP_NOINLINE void CRevertSaved_StartFade_140DC8B60(RevertSavedInput::RevertSaved* self)
{
    using namespace RevertSavedInput;
    u32 color = self->m_Color;
    ScreenFade_140E38170(&color, self->m_flHoldTime, self->m_flLoadTime);
    BeginReload(self);
}
