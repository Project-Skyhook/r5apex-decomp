// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10BinkReg
{
struct ParamVec
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
    ~ParamVec();
};
struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60
    ~ScriptFuncBinding();
};
} // namespace W10BinkReg
using namespace W10BinkReg;

extern "C"
{
    void w10bk_vec_ensure(ParamVec* v, s32 count);
    void w10bk_vec_grow(ParamVec* v, s64 delta);
    void w10bk_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10bk_ad_1407ae6b0();
    void w10bk_ad_1407ae710();
    void w10bk_ad_1407ae7a0();
    void w10bk_ad_1407ae830();
    void w10bk_ad_1407ae8c0();
    void w10bk_ad_1407ae950();
    void w10bk_ad_1407ae9e0();
    void w10bk_ad_1407aea60();
    void w10bk_ad_1407aeae0();
    void w10bk_ad_1407aeb30();
    void w10bk_ad_1407aebb0();
}

static __forceinline void w10bk_add_param(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        w10bk_vec_grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14077fec0 symbol=RegisterBinkScriptFunctions status=matched name=RegisterBinkScriptFunctions subsys=client_entities
extern "C" void RegisterBinkScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_w10bk_0;
        s_w10bk_0.m_ParamVec.m_nCountAndGrow = 1;
        s_w10bk_0.m_ParamVec.m_nSize = 0;
        s_w10bk_0.m_pszDescription = "Start a video on a Bink channel";
        s_w10bk_0.m_pParamTypes = nullptr;
        s_w10bk_0.m_pszArgTypes = "int channelId, asset videoFile, bool isLooping, float startTimeDelay";
        s_w10bk_0.m_nParamCount = 0;
        s_w10bk_0.m_nReturnType = 0;
        s_w10bk_0.m_pszScriptName = "StartVideoOnChannel";
        s_w10bk_0.m_bIsStatic = 0;
        s_w10bk_0.m_pszFunction = "Script_StartVideoOnChannel";
        s_w10bk_0.m_pszReturnType = "void";
        s_w10bk_0.m_nFlags = 0;
        w10bk_vec_ensure(&s_w10bk_0.m_ParamVec, 4);
        w10bk_add_param(s_w10bk_0.m_ParamVec, 0x5);
        w10bk_add_param(s_w10bk_0.m_ParamVec, 0x22);
        w10bk_add_param(s_w10bk_0.m_ParamVec, 0x6);
        w10bk_add_param(s_w10bk_0.m_ParamVec, 0x1);
        s_w10bk_0.m_pAdapter = (void*)&w10bk_ad_1407aebb0;
        w10bk_reg_guts(vm, &s_w10bk_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_1;
        s_w10bk_1.m_ParamVec.m_nSize = 0;
        s_w10bk_1.m_pszDescription = "Stop a video on a Bink channel";
        s_w10bk_1.m_pParamTypes = nullptr;
        s_w10bk_1.m_pszScriptName = "StopVideoOnChannel";
        s_w10bk_1.m_nParamCount = 0;
        s_w10bk_1.m_nReturnType = 0;
        s_w10bk_1.m_pszFunction = "Script_StopVideoOnChannel";
        s_w10bk_1.m_bIsStatic = 0;
        s_w10bk_1.m_pszReturnType = nullptr;
        s_w10bk_1.m_pszArgTypes = nullptr;
        s_w10bk_1.m_nFlags = 0;
        s_w10bk_1.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_1.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_1.m_ParamVec, 0x5);
        s_w10bk_1.m_pAdapter = (void*)&w10bk_ad_1407aeb30;
        w10bk_reg_guts(vm, &s_w10bk_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_2;
        s_w10bk_2.m_ParamVec.m_nSize = 0;
        s_w10bk_2.m_pszDescription = "Stop videos on all Bink channels";
        s_w10bk_2.m_pParamTypes = nullptr;
        s_w10bk_2.m_pszScriptName = "StopVideoOnAllChannels";
        s_w10bk_2.m_nParamCount = 0;
        s_w10bk_2.m_nReturnType = 0;
        s_w10bk_2.m_pszFunction = "Script_StopVideoOnAllChannels";
        s_w10bk_2.m_bIsStatic = 0;
        s_w10bk_2.m_pAdapter = (void*)&w10bk_ad_1407aeae0;
        s_w10bk_2.m_pszReturnType = nullptr;
        s_w10bk_2.m_pszArgTypes = nullptr;
        s_w10bk_2.m_nFlags = 0;
        w10bk_reg_guts(vm, &s_w10bk_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_3;
        s_w10bk_3.m_ParamVec.m_nSize = 0;
        s_w10bk_3.m_pszDescription = "Pause a video on a Bink channel";
        s_w10bk_3.m_pParamTypes = nullptr;
        s_w10bk_3.m_pszScriptName = "PauseVideoOnChannel";
        s_w10bk_3.m_nParamCount = 0;
        s_w10bk_3.m_nReturnType = 0;
        s_w10bk_3.m_pszFunction = "Script_PauseVideoOnChannel";
        s_w10bk_3.m_bIsStatic = 0;
        s_w10bk_3.m_pszReturnType = nullptr;
        s_w10bk_3.m_pszArgTypes = nullptr;
        s_w10bk_3.m_nFlags = 0;
        s_w10bk_3.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_3.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_3.m_ParamVec, 0x5);
        s_w10bk_3.m_pAdapter = (void*)&w10bk_ad_1407aea60;
        w10bk_reg_guts(vm, &s_w10bk_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_4;
        s_w10bk_4.m_ParamVec.m_nSize = 0;
        s_w10bk_4.m_pszDescription = "Resume a paused video on a Bink channel";
        s_w10bk_4.m_pParamTypes = nullptr;
        s_w10bk_4.m_pszScriptName = "ResumeVideoOnChannel";
        s_w10bk_4.m_nParamCount = 0;
        s_w10bk_4.m_nReturnType = 0;
        s_w10bk_4.m_pszFunction = "Script_ResumeVideoOnChannel";
        s_w10bk_4.m_bIsStatic = 0;
        s_w10bk_4.m_pszReturnType = nullptr;
        s_w10bk_4.m_pszArgTypes = nullptr;
        s_w10bk_4.m_nFlags = 0;
        s_w10bk_4.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_4.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_4.m_ParamVec, 0x5);
        s_w10bk_4.m_pAdapter = (void*)&w10bk_ad_1407ae9e0;
        w10bk_reg_guts(vm, &s_w10bk_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_5;
        s_w10bk_5.m_ParamVec.m_nSize = 0;
        s_w10bk_5.m_pszDescription = "Is a video currently assigned to this channel.";
        s_w10bk_5.m_pParamTypes = nullptr;
        s_w10bk_5.m_pszScriptName = "VideoChannelHasVideoAssigned";
        s_w10bk_5.m_nParamCount = 0;
        s_w10bk_5.m_pszFunction = "Script_VideoChannelHasVideoAssigned";
        s_w10bk_5.m_bIsStatic = 0;
        s_w10bk_5.m_pszReturnType = nullptr;
        s_w10bk_5.m_pszArgTypes = nullptr;
        s_w10bk_5.m_nFlags = 0;
        s_w10bk_5.m_nReturnType = 6;
        s_w10bk_5.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_5.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_5.m_ParamVec, 0x5);
        s_w10bk_5.m_pAdapter = (void*)&w10bk_ad_1407ae950;
        w10bk_reg_guts(vm, &s_w10bk_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_6;
        s_w10bk_6.m_ParamVec.m_nSize = 0;
        s_w10bk_6.m_pszDescription = "Is a video currently playing on this channel (false if no video assigned / stopped).";
        s_w10bk_6.m_pParamTypes = nullptr;
        s_w10bk_6.m_pszScriptName = "VideoChannelIsPlaying";
        s_w10bk_6.m_nParamCount = 0;
        s_w10bk_6.m_pszFunction = "Script_VideoChannelIsPlaying";
        s_w10bk_6.m_bIsStatic = 0;
        s_w10bk_6.m_pszReturnType = nullptr;
        s_w10bk_6.m_pszArgTypes = nullptr;
        s_w10bk_6.m_nFlags = 0;
        s_w10bk_6.m_nReturnType = 6;
        s_w10bk_6.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_6.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_6.m_ParamVec, 0x5);
        s_w10bk_6.m_pAdapter = (void*)&w10bk_ad_1407ae8c0;
        w10bk_reg_guts(vm, &s_w10bk_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_7;
        s_w10bk_7.m_ParamVec.m_nSize = 0;
        s_w10bk_7.m_pszDescription = "Is the video on this channel set to loop (false if no video assigned / stopped).";
        s_w10bk_7.m_pParamTypes = nullptr;
        s_w10bk_7.m_pszScriptName = "VideoChannelIsLooping";
        s_w10bk_7.m_nParamCount = 0;
        s_w10bk_7.m_pszFunction = "Script_VideoChannelIsLooping";
        s_w10bk_7.m_bIsStatic = 0;
        s_w10bk_7.m_pszReturnType = nullptr;
        s_w10bk_7.m_pszArgTypes = nullptr;
        s_w10bk_7.m_nFlags = 0;
        s_w10bk_7.m_nReturnType = 6;
        s_w10bk_7.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_7.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_7.m_ParamVec, 0x5);
        s_w10bk_7.m_pAdapter = (void*)&w10bk_ad_1407ae830;
        w10bk_reg_guts(vm, &s_w10bk_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_8;
        s_w10bk_8.m_ParamVec.m_nSize = 0;
        s_w10bk_8.m_pszDescription = "Is the video on this channel paused (false if no video assigned / stopped).";
        s_w10bk_8.m_pParamTypes = nullptr;
        s_w10bk_8.m_pszScriptName = "VideoChannelIsPaused";
        s_w10bk_8.m_nParamCount = 0;
        s_w10bk_8.m_pszFunction = "Script_VideoChannelIsPaused";
        s_w10bk_8.m_bIsStatic = 0;
        s_w10bk_8.m_pszReturnType = nullptr;
        s_w10bk_8.m_pszArgTypes = nullptr;
        s_w10bk_8.m_nFlags = 0;
        s_w10bk_8.m_nReturnType = 6;
        s_w10bk_8.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_8.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_8.m_ParamVec, 0x5);
        s_w10bk_8.m_pAdapter = (void*)&w10bk_ad_1407ae7a0;
        w10bk_reg_guts(vm, &s_w10bk_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_9;
        s_w10bk_9.m_ParamVec.m_nSize = 0;
        s_w10bk_9.m_pszDescription = "Is the video finished playing (false if no video assigned / stopped). Also false for looping videos.";
        s_w10bk_9.m_pParamTypes = nullptr;
        s_w10bk_9.m_pszScriptName = "VideoChannelIsFinished";
        s_w10bk_9.m_nParamCount = 0;
        s_w10bk_9.m_pszFunction = "Script_VideoChannelIsFinished";
        s_w10bk_9.m_bIsStatic = 0;
        s_w10bk_9.m_pszReturnType = nullptr;
        s_w10bk_9.m_pszArgTypes = nullptr;
        s_w10bk_9.m_nFlags = 0;
        s_w10bk_9.m_nReturnType = 6;
        s_w10bk_9.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_9.m_ParamVec, 1);
        w10bk_add_param(s_w10bk_9.m_ParamVec, 0x5);
        s_w10bk_9.m_pAdapter = (void*)&w10bk_ad_1407ae710;
        w10bk_reg_guts(vm, &s_w10bk_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10bk_10;
        s_w10bk_10.m_ParamVec.m_nSize = 0;
        s_w10bk_10.m_pszDescription = "Link a Bink channel to a material that allows video.";
        s_w10bk_10.m_pParamTypes = nullptr;
        s_w10bk_10.m_pszArgTypes = "int channelId, asset materialName";
        s_w10bk_10.m_nParamCount = 0;
        s_w10bk_10.m_nReturnType = 0;
        s_w10bk_10.m_pszScriptName = "LinkVideoChannelToMaterial";
        s_w10bk_10.m_pszFunction = "Script_LinkVideoChannelToMaterial";
        s_w10bk_10.m_bIsStatic = 0;
        s_w10bk_10.m_pszReturnType = "void";
        s_w10bk_10.m_nFlags = 0;
        s_w10bk_10.m_ParamVec.m_nCountAndGrow = 1;
        w10bk_vec_ensure(&s_w10bk_10.m_ParamVec, 2);
        w10bk_add_param(s_w10bk_10.m_ParamVec, 0x5);
        w10bk_add_param(s_w10bk_10.m_ParamVec, 0x22);
        s_w10bk_10.m_pAdapter = (void*)&w10bk_ad_1407ae6b0;
        w10bk_reg_guts(vm, &s_w10bk_10, 0, false, false);
    }
}
