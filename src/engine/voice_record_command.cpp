#include <intrin.h>
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct CmdArgs
{
    u8 pad00[0x04];
    s32 argc;            // +0x04
    u8 pad08[0x408];
    const char* argv[2]; // +0x410 (argv[1] at +0x418)
};

struct ConVarObj
{
    u8 pad00[0x38];
    u32 flags;           // +0x38
    u8 pad3c[0x1c];
    const char* str;     // +0x58
    u8 pad60[0x0c];
    s32 intVal;          // +0x6c
};

extern "C" s32 g_VoiceState_14180A128;
extern "C" bool g_Recording_14B3836A4;
extern "C" bool g_Playing_14B383396;
extern "C" ConVarObj* g_pVoiceCvarA_1417395B8;
extern "C" ConVarObj* g_pVoiceCvarB_141737308;
extern "C" void CloseVoiceInput_140230750();
extern "C" void Voice_RecordStop_1402A2940();
extern "C" void Voice_RecordStart_1402A2700(const char*, const char*, const char*);
}

static FORCEINLINE bool VoiceCommandEquals(const char* command, const char* value)
{
    return Compare_140466D30(command, value) == 0;
}

// @decomp va=0x14023d2f0 symbol=Engine_CmdVoiceRecordToFile status=cleaned name=Engine_CmdVoiceRecordToFile subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdVoiceRecordToFile(const CmdArgs* args)
{
    if (g_VoiceState_14180A128 != 8)
        return;
    bool enable = false;
    if (args->argc == 2 && VoiceCommandEquals(args->argv[1], "on"))
        enable = true;
    if (g_Recording_14B3836A4 && !g_Playing_14B383396 && !enable)
    {
        CloseVoiceInput_140230750();
        Voice_RecordStop_1402A2940();
        return;
    }
    if (enable == 1 && (!g_Recording_14B3836A4 || g_Playing_14B383396))
    {
        const int output = g_pVoiceCvarA_1417395B8->intVal;
        const int input = g_pVoiceCvarB_141737308->intVal;
        Voice_RecordStart_1402A2700(
            !output ? nullptr : "voice_micdata.wav",
            !output ? nullptr : "voice_decompressed.wav",
            !input ? nullptr : "voice_input.wav");
    }
}
