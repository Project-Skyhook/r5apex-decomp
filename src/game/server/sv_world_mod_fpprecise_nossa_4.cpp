// CBaseGrenade::AdjustThinkTimes (vfunc 303) implementation.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"

extern "C" u8 g_Global_14D4EC368[];

struct CGlobalVars_Gr
{
    u8 _pad0[68];
    float interval_per_tick; // 68 (0x44)
};

struct ThinkCtx_Gr
{
    u8 _pad0[24];
    int m_nNextThinkTick;    // 24
    int m_nLastThinkTick;    // 28
};

struct CBaseGrenade_V303Vtbl
{
    u8 _pad0[360];
    void (*NetworkStateChanged)(void* self, void* field); // 360 (0x168)
};

struct CBaseGrenade_V303
{
    CBaseGrenade_V303Vtbl* vtbl;
    u8 _pad0[140 - 8];
    int m_nLastThinkTick;    // 140
    u8 _pad90[152 - 144];
    ThinkCtx_Gr* m_pThinkCtx; // 152
    u8 _padA0[176 - 160];
    int m_nThinkCtxCount;    // 176
    u8 _padB4[196 - 180];
    int m_nNextThinkTick;    // 196
    u8 _padC8[9156 - 200];
    int m_nDetonateTick;     // 9156
    float m_flDetonateTime;  // 9160
};

// @decomp va=0x140faa820 symbol=CBaseGrenade_AdjustThinkTimes status=cleaned name=CBaseGrenade::vfunc_303 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CBaseGrenade_AdjustThinkTimes(CBaseGrenade_V303* self, float deltaTime)
{
    CGlobalVars_Gr* gp = *reinterpret_cast<CGlobalVars_Gr**>(g_Global_14D4EC368);
    self->m_flDetonateTime += deltaTime;
    int ticks = static_cast<int>(deltaTime / gp->interval_per_tick + 0.5f);

    if (self->m_nDetonateTick > 0)
        self->m_nDetonateTick += ticks;

    if (self->m_nLastThinkTick >= 0)
        self->m_nLastThinkTick += ticks;

    if (self->m_nNextThinkTick >= 0)
    {
        int newTick = self->m_nNextThinkTick + ticks;
        if (self->m_nNextThinkTick != newTick)
        {
            self->vtbl->NetworkStateChanged(self, &self->m_nNextThinkTick);
            self->m_nNextThinkTick = newTick;
        }
    }

    for (int i = 0; i < self->m_nThinkCtxCount; ++i)
    {
        if (self->m_pThinkCtx[i].m_nLastThinkTick >= 0)
            self->m_pThinkCtx[i].m_nLastThinkTick += ticks;
        if (self->m_pThinkCtx[i].m_nNextThinkTick >= 0)
            self->m_pThinkCtx[i].m_nNextThinkTick += ticks;
    }
}
