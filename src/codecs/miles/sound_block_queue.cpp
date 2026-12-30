#include "tier0/platform.h"

extern "C" void* g_SoundQueue_1655B96A8;
extern "C" void WriteQueue_140468CA0(void*, const void*, size_t);

// @decomp va=0x140952bb0 symbol=QueueSoundBlock_140952BB0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void QueueSoundBlock_140952BB0(void*, const void* data)
{
    WriteQueue_140468CA0(g_SoundQueue_1655B96A8, data, 0x200);
}
