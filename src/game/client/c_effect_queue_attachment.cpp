// @decomp-flags /GA
#include "effect_queue.h"
#include "mathlib/vector.h"
#include "tier0/index_bits.h"
#include <windows.h>

using namespace ClientEffects;

namespace
{
struct EffectEntity
{
    byte reserved[8];
    int entIndex;
};

extern "C" CRITICAL_SECTION g_EffectLock_16432BFC8;
extern "C" void Effect_ApplyCmd10_1407FB590(int handle, int index, const EffectEntity* ent,
    int attachType, int attachment, const Vector* offset);
}

// @decomp va=0x1407fb800 symbol=Effect_QueueSetCPAttach10 status=cleaned name=QueueControlPointAttachment subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCPAttach10(s32 handle, s32 cpIdx, const EffectEntity* ent, s32 attachType, s32 attachment, const Vector* offset)
{
    EnterCriticalSection(&g_EffectLock_16432BFC8);
    if (handle != -1)
    {
        const u32 idx = IndexOps::ThroughSimd<u32>(static_cast<u16>(handle));
        if (idx < 0x4b0 && g_EffectSlots_1647CCFD0[idx].handle == handle)
        {
            if (static_cast<u32>(cpIdx) <= 0x3f)
            {
                if (static_cast<u32>(attachType) <= 0x37)
                {
                    if (g_Count_1647C4F30 >= 0x200)
                        FlushEffects_1407FB960();
                    if (g_Deferred_16432AAC4 && g_Setting_1422E44C8->value)
                    {
                        EffectCmd& cmd = g_Commands_1647C4F38[g_Count_1647C4F30++];
                        cmd.handle = handle;
                        cmd.type = 10;
                        cmd.controlPoint = cpIdx;
                        cmd.attachType = attachType;
                        cmd.attachment = attachment;
                        cmd.entIndex = ent ? ent->entIndex : -1;
                        cmd.offsetX = offset->x;
                        cmd.offsetY = offset->y;
                        cmd.offsetZ = offset->z;
                    }
                    else
                    {
                        Effect_ApplyCmd10_1407FB590(handle, cpIdx, ent, attachType, attachment, offset);
                    }
                }
                else
                {
                    DevWarning_8ddb70("Invalid attach type '%d'.", attachType);
                }
            }
            else
            {
                DevWarning_8ddb70("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            DevWarning_8ddb70("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock_16432BFC8);
}
