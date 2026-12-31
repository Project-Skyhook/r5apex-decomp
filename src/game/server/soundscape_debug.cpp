#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace SoundscapeTrig
{
struct GlobalVars
{
    byte pad00[0x34];
    s32 maxClients; // +0x34
    byte pad38[0x40];
    byte* pEdicts;  // +0x78
};

struct EngineServer
{
    void** vtbl;
};

struct DebugOverlay
{
    void** vtbl;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x5d8];
    u8 m_nDebugOverlays; // +0x5e0
    byte pad5E1[0x56b];
    s32 m_iSoundscape;   // +0xb4c
    byte padB50[0x50f0];
    s32 m_iActiveIdx;    // +0x5c40
    byte pad5C44[0x6bc];
    s32 m_iState6300;    // +0x6300
};

extern "C" EngineServer* g_pEngineServer_14D4EC388;
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" DebugOverlay* g_pDebugOverlay_14D4ECC50;
extern "C" const Vector* GetAbsOrigin_140B38600(BaseEntity* ent);
extern "C" void BaseDrawDebugOverlays_140CE57B0(BaseEntity* self);

using IsDedicatedFn = bool (*)(EngineServer*);
using EyePosFn = const Vector* (*)(BaseEntity*, Vector*);
using LineFn = void (*)(DebugOverlay*, const Vector*, const Vector*, s32, s32, s32, bool, float);
} // namespace SoundscapeTrig

// @decomp va=0x140e08cf0 size=211 symbol=CEnvSoundscapeTriggerable_DrawDebugGeometryOverlays_140E08CF0 status=cleaned name=CEnvSoundscapeTriggerable::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvSoundscapeTriggerable_DrawDebugGeometryOverlays_140E08CF0(
    SoundscapeTrig::BaseEntity* self)
{
    using namespace SoundscapeTrig;
    if ((self->m_nDebugOverlays & 0x2c) &&
        !reinterpret_cast<IsDedicatedFn>(g_pEngineServer_14D4EC388->vtbl[0x18 / 8])(g_pEngineServer_14D4EC388))
    {
        BaseEntity* player = nullptr;
        if (g_pGlobals_14D4EC368->maxClients >= 1)
        {
            player = *reinterpret_cast<BaseEntity**>(g_pGlobals_14D4EC368->pEdicts + 0x3c048);
            if (!player || player->m_iState6300 == 2)
                goto done;
        }
        if (PointerOps::ThroughCarry(player) && player->m_iActiveIdx != self->m_iSoundscape)
        {
            Vector eyePos;
            const Vector* end = reinterpret_cast<EyePosFn>(player->vtbl[0x540 / 8])(player, &eyePos);
            const Vector* start = GetAbsOrigin_140B38600(self);
            _ReadWriteBarrier();
            if (g_pDebugOverlay_14D4ECC50)
            {
                reinterpret_cast<LineFn>(g_pDebugOverlay_14D4ECC50->vtbl[0x28 / 8])(
                    g_pDebugOverlay_14D4ECC50, start, end, 255, 0, 255, false, 0.0f);
            }
        }
    }
done:
    BaseDrawDebugOverlays_140CE57B0(self);
}
