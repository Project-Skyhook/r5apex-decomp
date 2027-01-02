#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <windows.h>

namespace
{
struct EffectInstance
{
    u8 pad00[0x7a0];
    u8 flags;
};

// Each effect slot spans five 64-bit words. The first holds its handle,
// and the last holds the instance pointer.
union SlotWord
{
    s32 handle;
    EffectInstance* inst;
};
static_assert(sizeof(SlotWord) == 8, "Effect slot word size");

struct EffectCmd
{
    s32 handle;          // +0x00
    s32 type;            // +0x04
    s32 entIndex;        // +0x08
    u32 pad0C;
    union {
        s32 i10;
        f32 f10;
        struct {
            u8 b10;
            u8 b11;
        };
    };                   // +0x10
    union {
        u8 b14;
        f32 f14;
    };                   // +0x14
    union {
        s32 i18;
        f32 f18;
    };                   // +0x18
    f32 f1c;             // +0x1c
    s32 attachType;      // +0x20
    s32 attachment;      // +0x24
    u8 pad28[0x18];
};
static_assert(sizeof(EffectCmd) == 0x40, "EffectCmd size");

struct EffectConVar
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

extern CRITICAL_SECTION g_EffectLock_16432BFC8;     // 0x16432bfc8
extern SlotWord g_EffectSlots_1647CCFD0[0x4b0 * 5];   // 0x1647ccfd0
extern s32 g_EffectCmdCount_1647C4F30;              // 0x1647c4f30
extern EffectCmd g_EffectCmdQueue_1647C4F38[0x200]; // 0x1647c4f38
extern u8 g_EffectDeferred_16432AAC4;               // 0x16432aac4
extern EffectConVar* g_EffectConVar_1422E44C8;      // 0x1422e44c8

extern "C" void Effect_FlushCmdQueue_1407FB960(); // 0x1407fb960
}

// @decomp va=0x1407faad0 symbol=Effect_QueueMode2 status=cleaned name=Effect_QueueMode2 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueMode2(s32 handle)
{
    EnterCriticalSection(&g_EffectLock_16432BFC8);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        u64 offset, slot;
        if (idx >= 0x4b0)
            goto invalid;
        offset = u64(idx) * 5;
        slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset));

        if (g_EffectSlots_1647CCFD0[slot].handle == handle)
        {
            if (g_EffectCmdCount_1647C4F30 >= 0x200)
                Effect_FlushCmdQueue_1407FB960();
            if (g_EffectDeferred_16432AAC4 && g_EffectConVar_1422E44C8->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue_1647C4F38[g_EffectCmdCount_1647C4F30++];
                cmd.handle = handle;
                cmd.type = 4;
                cmd.i10 = 0x800;
                cmd.i18 = 2;
            }
            else if (g_EffectSlots_1647CCFD0[offset].handle == handle)
            {
                EffectInstance* inst = g_EffectSlots_1647CCFD0[offset + 4].inst;
                if (inst)
                {
                    inst->flags &= ~1;
                    inst->flags |= 2;
                }
            }
        }
        else
        {
invalid:
            DevWarning_8ddb70("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock_16432BFC8);
}
