#include "tier0/pointer_bits.h"
// CBaseHelicopter::Activate / RotorWashThink setup (vfunc 491) implementation.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" int sub_140B5CCB0(void* self, const char* context);
extern "C" int sub_140B5CD50(void* self, const char* context);
extern "C" void sub_140B5CEC0(void* self, float nextThink, const char* context);
extern "C" void sub_140B5D0B0(void* self, bool hasThink);

extern "C" u8 g_Global_140D2D4C0[];
extern "C" u8 g_Global_140D88B40[];
extern "C" u8 g_Global_140D88B4C[];
extern "C" u8 g_Global_14D4EC368[];

struct CGlobalVars_Heli
{
    u8 _pad0[0x10];
    float curtime;            // 0x10 (16)
    u8 _pad14[0x44 - 0x14];
    float interval_per_tick;  // 0x44 (68)
};

struct ThinkContext
{
    void* m_pfnThink;         // 0x00
    u8 _pad08[0x18 - 0x08];
    int m_nNextThinkTick;     // 0x18 (24)
    u32 _pad1C;
};

struct CBaseHelicopter_V491
{
    u8 _pad0[0x38];
    void* m_pfnThink;         // 0x0038
    u8 _pad40[0x98 - 0x40];
    ThinkContext* m_aThinkFunctions; // 0x0098
    u8 _padA0[0x490 - 0xA0];
    void* m_pfnTouch;         // 0x0490
    u8 _pad498[0x672C - 0x498];
    float m_defaultDesiredSpeed; // 0x672C
    u8 _pad6730[0x6774 - 0x6730];
    float m_flGoalSpeed;      // 0x6774
};

// @decomp va=0x140d2f1b0 symbol=CBaseHelicopter_vfunc_491 status=cleaned name=CBaseHelicopter::vfunc_491 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_vfunc_491(CBaseHelicopter_V491* self)
{
    self->m_flGoalSpeed = self->m_defaultDesiredSpeed;
    self->m_pfnThink = g_Global_140D88B4C;
    self->m_pfnTouch = g_Global_140D88B40;

    CGlobalVars_Heli* gp = *reinterpret_cast<CGlobalVars_Heli**>(g_Global_14D4EC368);
    sub_140B5CEC0(self, gp->curtime + 0.1f, nullptr);

    gp = *reinterpret_cast<CGlobalVars_Heli**>(g_Global_14D4EC368);
    float curTime = gp->curtime;
    int ctxIdx = sub_140B5CCB0(self, "RotorWashThink");
    if (ctxIdx == -1)
    {
        ctxIdx = sub_140B5CD50(self, "RotorWashThink");
        gp = *reinterpret_cast<CGlobalVars_Heli**>(g_Global_14D4EC368);
    }

    ThinkContext* ctx = PointerOps::ThroughSimd(self)->m_aThinkFunctions;
    size_t ctxOff = static_cast<size_t>(ctxIdx) * sizeof(ThinkContext);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(ctx) + ctxOff) = g_Global_140D2D4C0;
    if (curTime != 0.0f)
    {
        int ticks;
        if (curTime == -1.0f)
            ticks = -1;
        else
            ticks = static_cast<int>(curTime / PointerOps::ThroughCarry(gp)->interval_per_tick + 0.5f);
        *reinterpret_cast<int*>(ctxOff + reinterpret_cast<u8*>(PointerOps::ThroughSimd(self)->m_aThinkFunctions) + 0x18) = ticks;
        sub_140B5D0B0(self, ticks != -1);
    }
}
