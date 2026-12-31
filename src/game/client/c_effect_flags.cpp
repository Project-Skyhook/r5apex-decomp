// @decomp-flags /d2SSAOptimizer-
#include "effect_queue.h"

using namespace ClientEffects;
extern "C" void SetEffectFlag_140736920(void*, int, u8, int);

// @decomp va=0x1407fb700 symbol=QueueEffectFlag_1407FB700 status=cleaned name=QueueEffectFlag subsys=animation
extern "C" DECOMP_NOINLINE void QueueEffectFlag_1407FB700(int handle, int value, u8 enable)
{
    if (handle == -1)
        return;
    u32 index = u16(handle);
    if (index < 0x4b0 && g_EffectSlots_1647CCFD0[index].handle == handle)
    {
        if (g_Count_1647C4F30 >= 512)
            FlushEffects_1407FB960();
        if (g_Deferred_16432AAC4 && g_Setting_1422E44C8->value)
        {
            EffectCmd& cmd = g_Commands_1647C4F38[g_Count_1647C4F30++];
            cmd.mask = (1 + (enable ^ 1)) << 9;
            cmd.handle = handle;
            cmd.type = 4;
            cmd.value = value;
        }
        else
        {
            int mask = (1 + (enable ^ 1)) << 9;
            EffectSlot& slot = g_EffectSlots_1647CCFD0[index];
            void* instance = slot.handle == handle ? slot.instance : nullptr;
            if (instance)
                SetEffectFlag_140736920(instance, mask, enable, value);
        }
    }
    else
    {
        DevWarning_8ddb70("No existing effect for handle 0x%x.\n", handle);
    }
}
