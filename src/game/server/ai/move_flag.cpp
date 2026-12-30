#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalVarsAI
{
    u8 pad00[0x78];
    u8* edictBase; // +0x78
};

extern "C" GlobalVarsAI* g_pGlobals_14D4EC368;
extern "C" void AI_Motor_PostClear_140F10C10(void* motor);

struct AIEdictEnt
{
    u8 pad00[0x58];
    s16 edictIdx;      // +0x58
    u8 pad5A[0x1d6];
    u32 flags230;      // +0x230
    u32 flags234;      // +0x234
    u8 pad238[0x16c];
    s32 state3A4;      // +0x3a4
    u8 pad3A8[0xa8];
    f32 origin[3];     // +0x450
    u8 pad45C[0x04];
    f32 yaw460;        // +0x460
    u8 pad464[0x56dc];
    s32 classIdx;      // +0x5b40
    u8 pad5B44[0xe4];
    void* motor5C28;   // +0x5c28
    u8 pad5C30[0x84];
    s32 state5CB4;     // +0x5cb4
    u32 flags5CB8;     // +0x5cb8
};

static __forceinline void SetEntState(AIEdictEnt* self, s32 state)
{
    if (self->state3A4 != state)
    {
        if (self->edictIdx != -1)
        {
            u16* pFlags = reinterpret_cast<u16*>(g_pGlobals_14D4EC368->edictBase + static_cast<s64>(self->edictIdx) * 2 + 0x40);
            _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
        }
        self->state3A4 = state;
    }
}

}

// @decomp va=0x140eba380 symbol=CAI_BaseNPC_ClearMoveFlag status=cleaned name=sub_140eba380 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ClearMoveFlag(AIEdictEnt* self)
{
    self = reinterpret_cast<AIEdictEnt*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    SetEntState(self, self->state5CB4);

    if (!(self->flags5CB8 & 0x400))
    {
        u32 cur = self->flags234;
        if (cur & 0x400)
        {
            u32 nv = cur & ~0x400u;
            if (cur != nv)
            {
                void** vt = *reinterpret_cast<void***>(self);
                reinterpret_cast<void(__fastcall*)(void*, u32*)>(vt[0x6f8 / 8])(self, &self->flags234);
                self->flags234 = nv;
            }
        }
    }

    AI_Motor_PostClear_140F10C10(self->motor5C28);
}
