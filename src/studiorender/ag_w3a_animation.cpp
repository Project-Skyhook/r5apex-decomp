// Source Engine: Particle effect flag command queueing and animation active-state check.
#include "tier0/platform.h"
#include <windows.h>

struct EffectSlot_W3A
{
    s32 handle;     // +0x00
    u8 pad04[0x24];
};
static_assert(sizeof(EffectSlot_W3A) == 0x28, "EffectSlot_W3A size");

struct EffectCmd_W3A
{
    s32 handle;     // +0x00
    s32 type;       // +0x04
    u8 pad08[0x0c];
    u8 b14;         // +0x14
    u8 pad15[0x2b];
};
static_assert(sizeof(EffectCmd_W3A) == 0x40, "EffectCmd_W3A size");

struct EffectConVar_W3A
{
    u8 pad00[0x6c];
    s32 intVal;     // +0x6c
};

extern CRITICAL_SECTION g_EffectLock;         // 0x16432bfc8
extern EffectSlot_W3A g_EffectSlots[0x4b0];   // 0x1647ccfd0
extern s32 g_EffectCmdCount;                  // 0x1647c4f30
extern EffectCmd_W3A g_EffectCmdQueue[0x200]; // 0x1647c4f38
extern u8 g_EffectDeferred;                   // 0x16432aac4
extern EffectConVar_W3A* g_EffectConVar;      // 0x1422e44c8

extern "C" {
    void Effect_FlushCmdQueue();              // 0x1407fb960
    void Effect_Warn(const char* fmt, ...);   // 0x1408ddb70
    void Effect_ApplyCmd3(s32 handle, u8 flag); // 0x1407fa4b0
}

// Queues or immediately applies an effect flag toggle command (type 3).
// @decomp va=0x1407fa590 symbol=Effect_QueueSetFlag3 status=cleaned name=sub_1407fa590 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFlag3(s32 handle, u8 flag)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        s32 idx = handle & 0xffff;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd_W3A* cmd = &g_EffectCmdQueue[g_EffectCmdCount++];
                cmd->handle = handle;
                cmd->type = 3;
                cmd->b14 = flag;
            }
            else
            {
                Effect_ApplyCmd3(handle, flag);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

struct AnimFlagObj_W3A
{
    u8 pad00[0x754];
    u8 flag754; // +0x754
    u8 pad755[3];
    u32 count;  // +0x758
};

// Returns true when no active items remain and the pending flag is cleared.
// @decomp va=0x1407dace0 symbol=Anim_IsEmpty_1407DACE0 status=cleaned name=sub_1407dace0 subsys=animation
extern "C" DECOMP_NOINLINE bool Anim_IsEmpty_1407DACE0(const AnimFlagObj_W3A* self)
{
    u8 active = (self->count > 0) ? 0 : self->flag754;
    return !active;
}
