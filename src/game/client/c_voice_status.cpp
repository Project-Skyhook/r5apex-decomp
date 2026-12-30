#include "tier0/platform.h"

struct VoiceManager;
extern "C" VoiceManager* g_VoiceManager_14D4D9708;
extern "C" void ReadVoiceMask_14090C570(void*, void*);

extern "C" void SendVoiceState_14090C320(VoiceManager*, bool);

// @decomp va=0x14090c2a0 symbol=ClientVoiceMask_14090C2A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientVoiceMask_14090C2A0(void* message)
{
    if (g_VoiceManager_14D4D9708)
        ReadVoiceMask_14090C570(message, message);
}

// @decomp va=0x14090c2c0 symbol=ClientRequestVoiceState_14090C2C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientRequestVoiceState_14090C2C0()
{
    if (g_VoiceManager_14D4D9708)
        SendVoiceState_14090C320(g_VoiceManager_14D4D9708, true);
}
