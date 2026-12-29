#include "tier0/platform.h"
#include <intrin.h>

extern "C" s32 sub_140B5CCB0(void* self, const char* name);
extern "C" s32 sub_140B5CD50(void* self, const char* name);
extern "C" void sub_140B5D0B0(void* self, u8 hasThink);

extern "C" u8 g_Global_140E30920[];
extern "C" u8 g_Global_14D4EC368[];

struct CGlobalVars_TW
{
    u8 _pad00[0x10];
    float curtime;          // 0x10
    u8 _pad14[0x30];
    float interval_per_tick; // 0x44
};

struct ThinkFunc_TW
{
    void* pfnThink;
    u8 _pad08[0x10];
    s32 nNextThinkTick; // 0x18
    u8 _pad1C[0x04];
};

struct CTriggerWind_TW
{
    void** vtbl;
    u8 _pad08[0x90];
    ThinkFunc_TW* m_aThinkFunctions; // 0x98
    u8 _padA0[0x318];
    void* m_pPhysics;                // 0x3B8
    u8 _pad3C0[0x750];
    u8 m_bFlag;                      // 0xB10
};

#pragma float_control(precise, on, push)
// @decomp va=0x140e30820 symbol=CTriggerWind_Activate status=cleaned name=CTriggerWind::vfunc_275 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerWind_Activate(CTriggerWind_TW* self)
{
    if (self->m_bFlag)
    {
        typedef void(__fastcall* RemoveFn)(CTriggerWind_TW*, u8*);
        reinterpret_cast<RemoveFn>(self->vtbl[0x8A0 / sizeof(void*)])(self, &self->m_bFlag);
        self->m_bFlag = 0;
        _ReadWriteBarrier();

        void* phys = self->m_pPhysics;
        if (phys)
        {
            typedef void(__fastcall* WakeFn)(void*, u8);
            void** pvtbl = *reinterpret_cast<void***>(phys);
            reinterpret_cast<WakeFn>(pvtbl[0x48 / sizeof(void*)])(phys, 1);
        }
    }

    CGlobalVars_TW* gpGlobals = *reinterpret_cast<CGlobalVars_TW**>(g_Global_14D4EC368);
    float thinkTime = gpGlobals->curtime + 0.1f;

    s32 ctxIdx = sub_140B5CCB0(self, "WindThinkContext");
    if (ctxIdx == -1)
    {
        ctxIdx = sub_140B5CD50(self, "WindThinkContext");
        gpGlobals = *reinterpret_cast<CGlobalVars_TW**>(g_Global_14D4EC368);
    }

    self->m_aThinkFunctions[ctxIdx].pfnThink = g_Global_140E30920;
    if (thinkTime != 0.0f)
    {
        s32 tick;
        if (thinkTime == -1.0f)
            tick = -1;
        else
            tick = static_cast<s32>((thinkTime / gpGlobals->interval_per_tick) + 0.5f);
        self->m_aThinkFunctions[ctxIdx].nNextThinkTick = tick;
        sub_140B5D0B0(self, tick != -1);
    }
}
#pragma float_control(pop)
