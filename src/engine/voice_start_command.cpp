#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
extern "C" {
    extern int g_VoiceState_14180A128;
    extern ConVar* g_VoiceOutput_1417395B8;
    extern ConVar* g_VoiceInput_141737308;
    bool Voice_RecordStart_1402A2700(const char*, const char*, const char*);
}
}

// @decomp va=0x14023d130 symbol=Voice_StartCommand status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Voice_StartCommand()
{
    ConVarRef vox("voice_vox");
    if (vox.variable->value || g_VoiceState_14180A128 != 8)
        return;
    const bool output = g_VoiceOutput_1417395B8->value != 0;
    Voice_RecordStart_1402A2700(!output ? nullptr : "voice_micdata.wav",
                                !output ? nullptr : "voice_decompressed.wav",
                                !g_VoiceInput_141737308->value ? nullptr : "voice_input.wav");
}
