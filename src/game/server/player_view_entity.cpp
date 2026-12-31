// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace PlayerView
{
struct EngineServer
{
    void** vtbl;
};

struct Player
{
    void** vtbl;
    byte pad08[0x50];
    s16 m_iEdict;     // +0x58
    byte pad5A[0x6226];
    s32 m_iState6280; // +0x6280
};

struct PlayerRef { Player* pointer; };
struct ErrorBuf
{
    byte data[0x120];
};

extern "C" EngineServer* g_pEngineServer_14D4EC388;
extern "C" void* g_pScriptVM_14D4EA680;
extern "C" void* StudioLog_CtorFormat_140222110(void** self, const char* fmt, ...);
extern "C" void Miles_SetScriptError_141057610(void* vm, const char* msg);
extern "C" void DevWarning_1408DDB70(const char* fmt, ...);
extern "C" void Player_ExitSpectatorUI_140DBC6C0(Player* self);
extern "C" void SetViewEntityImpl_140DD4540(Player* self, Player* target, bool flag);

using IsPlayerFn = bool (*)(Player*);
using GetReplayTimeFn = float (*)(EngineServer*, s32);
} // namespace PlayerView

// @decomp va=0x140dd4720 size=210 symbol=SetPlayerViewEntity_140DD4720 status=cleaned name=sub_140dd4720 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerViewEntity_140DD4720(
    PlayerView::Player* selfInput, PlayerView::PlayerRef targetArg, bool flag)
{
    auto* self = PointerOps::ThroughCarry(selfInput);
    using namespace PlayerView;
    Player* target = targetArg.pointer;
    if (!target)
    {
        ErrorBuf buf;
        Miles_SetScriptError_141057610(g_pScriptVM_14D4EA680, static_cast<const char*>(StudioLog_CtorFormat_140222110(reinterpret_cast<void**>(&buf), "invalid entity specified\n")) + 9);
        return;
    }
    if (target != self && reinterpret_cast<IsPlayerFn>(target->vtbl[0x2e8 / 8])(target))
    {
        const s16 edict = self->m_iEdict;
        s32 idx = 0;
        if (edict != -1)
            idx = edict;
        if (reinterpret_cast<GetReplayTimeFn>(g_pEngineServer_14D4EC388->vtbl[0x1b0 / 8])(
                g_pEngineServer_14D4EC388, idx) == 0.0f)
        {
            DevWarning_1408DDB70("Cannot set a player as a view player if not watching a replay.");
            return;
        }
    }
    s32 st = self->m_iState6280;
    if (st == 5 || st == 6 || st == 2)
        Player_ExitSpectatorUI_140DBC6C0(self);
    SetViewEntityImpl_140DD4540(self, target, flag);
}
