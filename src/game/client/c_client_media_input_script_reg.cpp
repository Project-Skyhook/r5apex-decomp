// @decomp-flags /GA
// @decomp-remove-flags /GT
// Media, video, DOF, gamepad, button-pair, pakfile, and class script bindings.
#include "tier0/platform.h"
#include <emmintrin.h>

// ===========================================================================
namespace BinkScriptReg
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
} // namespace BinkScriptReg
namespace BinkScriptReg
{

extern "C"
{
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_LinkVideoChannelToMaterial();
    void Adapter_VideoChannelIsFinished();
    void Adapter_VideoChannelIsPaused();
    void Adapter_VideoChannelIsLooping();
    void Adapter_VideoChannelIsPlaying();
    void Adapter_VideoChannelHasVideoAssigned();
    void Adapter_ResumeVideoOnChannel();
    void Adapter_PauseVideoOnChannel();
    void Adapter_StopVideoOnAllChannels();
    void Adapter_StopVideoOnChannel();
    void Adapter_StartVideoOnChannel();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14077fec0 symbol=RegisterBinkScriptFunctions status=cleaned name=RegisterBinkScriptFunctions subsys=client_entities
extern "C" void RegisterBinkScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Start a video on a Bink channel";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszArgTypes = "int channelId, asset videoFile, bool isLooping, float startTimeDelay";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_nReturnType = 0;
        s_binding_0.m_pszScriptName = "StartVideoOnChannel";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszFunction = "Script_StartVideoOnChannel";
        s_binding_0.m_pszReturnType = "void";
        s_binding_0.m_nFlags = 0;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 4);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        Script_AddParam(s_binding_0.m_ParamVec, 0x22);
        Script_AddParam(s_binding_0.m_ParamVec, 0x6);
        Script_AddParam(s_binding_0.m_ParamVec, 0x1);
        s_binding_0.m_pAdapter = (void*)&Adapter_StartVideoOnChannel;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Stop a video on a Bink channel";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "StopVideoOnChannel";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_pszFunction = "Script_StopVideoOnChannel";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        s_binding_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_1.m_ParamVec, 1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x5);
        s_binding_1.m_pAdapter = (void*)&Adapter_StopVideoOnChannel;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Stop videos on all Bink channels";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "StopVideoOnAllChannels";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_pszFunction = "Script_StopVideoOnAllChannels";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pAdapter = (void*)&Adapter_StopVideoOnAllChannels;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Pause a video on a Bink channel";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "PauseVideoOnChannel";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_pszFunction = "Script_PauseVideoOnChannel";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        s_binding_3.m_pAdapter = (void*)&Adapter_PauseVideoOnChannel;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszDescription = "Resume a paused video on a Bink channel";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszScriptName = "ResumeVideoOnChannel";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_pszFunction = "Script_ResumeVideoOnChannel";
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pszReturnType = nullptr;
        s_binding_4.m_pszArgTypes = nullptr;
        s_binding_4.m_nFlags = 0;
        s_binding_4.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_4.m_ParamVec, 1);
        Script_AddParam(s_binding_4.m_ParamVec, 0x5);
        s_binding_4.m_pAdapter = (void*)&Adapter_ResumeVideoOnChannel;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Is a video currently assigned to this channel.";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "VideoChannelHasVideoAssigned";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_pszFunction = "Script_VideoChannelHasVideoAssigned";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = nullptr;
        s_binding_5.m_pszArgTypes = nullptr;
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_nReturnType = 6;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 1);
        Script_AddParam(s_binding_5.m_ParamVec, 0x5);
        s_binding_5.m_pAdapter = (void*)&Adapter_VideoChannelHasVideoAssigned;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Is a video currently playing on this channel (false if no video assigned / stopped).";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "VideoChannelIsPlaying";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_pszFunction = "Script_VideoChannelIsPlaying";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pszReturnType = nullptr;
        s_binding_6.m_pszArgTypes = nullptr;
        s_binding_6.m_nFlags = 0;
        s_binding_6.m_nReturnType = 6;
        s_binding_6.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_6.m_ParamVec, 1);
        Script_AddParam(s_binding_6.m_ParamVec, 0x5);
        s_binding_6.m_pAdapter = (void*)&Adapter_VideoChannelIsPlaying;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Is the video on this channel set to loop (false if no video assigned / stopped).";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszScriptName = "VideoChannelIsLooping";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_pszFunction = "Script_VideoChannelIsLooping";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pszReturnType = nullptr;
        s_binding_7.m_pszArgTypes = nullptr;
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_nReturnType = 6;
        s_binding_7.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_7.m_ParamVec, 1);
        Script_AddParam(s_binding_7.m_ParamVec, 0x5);
        s_binding_7.m_pAdapter = (void*)&Adapter_VideoChannelIsLooping;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_8;
        s_binding_8.m_ParamVec.m_nSize = 0;
        s_binding_8.m_pszDescription = "Is the video on this channel paused (false if no video assigned / stopped).";
        s_binding_8.m_pParamTypes = nullptr;
        s_binding_8.m_pszScriptName = "VideoChannelIsPaused";
        s_binding_8.m_nParamCount = 0;
        s_binding_8.m_pszFunction = "Script_VideoChannelIsPaused";
        s_binding_8.m_bIsStatic = 0;
        s_binding_8.m_pszReturnType = nullptr;
        s_binding_8.m_pszArgTypes = nullptr;
        s_binding_8.m_nFlags = 0;
        s_binding_8.m_nReturnType = 6;
        s_binding_8.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_8.m_ParamVec, 1);
        Script_AddParam(s_binding_8.m_ParamVec, 0x5);
        s_binding_8.m_pAdapter = (void*)&Adapter_VideoChannelIsPaused;
        Script_RegisterFunc(vm, &s_binding_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_9;
        s_binding_9.m_ParamVec.m_nSize = 0;
        s_binding_9.m_pszDescription = "Is the video finished playing (false if no video assigned / stopped). Also false for looping videos.";
        s_binding_9.m_pParamTypes = nullptr;
        s_binding_9.m_pszScriptName = "VideoChannelIsFinished";
        s_binding_9.m_nParamCount = 0;
        s_binding_9.m_pszFunction = "Script_VideoChannelIsFinished";
        s_binding_9.m_bIsStatic = 0;
        s_binding_9.m_pszReturnType = nullptr;
        s_binding_9.m_pszArgTypes = nullptr;
        s_binding_9.m_nFlags = 0;
        s_binding_9.m_nReturnType = 6;
        s_binding_9.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_9.m_ParamVec, 1);
        Script_AddParam(s_binding_9.m_ParamVec, 0x5);
        s_binding_9.m_pAdapter = (void*)&Adapter_VideoChannelIsFinished;
        Script_RegisterFunc(vm, &s_binding_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_10;
        s_binding_10.m_ParamVec.m_nSize = 0;
        s_binding_10.m_pszDescription = "Link a Bink channel to a material that allows video.";
        s_binding_10.m_pParamTypes = nullptr;
        s_binding_10.m_pszArgTypes = "int channelId, asset materialName";
        s_binding_10.m_nParamCount = 0;
        s_binding_10.m_nReturnType = 0;
        s_binding_10.m_pszScriptName = "LinkVideoChannelToMaterial";
        s_binding_10.m_pszFunction = "Script_LinkVideoChannelToMaterial";
        s_binding_10.m_bIsStatic = 0;
        s_binding_10.m_pszReturnType = "void";
        s_binding_10.m_nFlags = 0;
        s_binding_10.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_10.m_ParamVec, 2);
        Script_AddParam(s_binding_10.m_ParamVec, 0x5);
        Script_AddParam(s_binding_10.m_ParamVec, 0x22);
        s_binding_10.m_pAdapter = (void*)&Adapter_LinkVideoChannelToMaterial;
        Script_RegisterFunc(vm, &s_binding_10, 0, false, false);
    }
}
} // namespace BinkScriptReg

// ===========================================================================
namespace VideoScriptReg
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
} // namespace VideoScriptReg
namespace VideoScriptReg
{

extern "C"
{
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptBinding_Deduce_1407a20b0(ScriptFuncBinding* b);
    void ScriptBinding_Deduce_1407a22c0(ScriptFuncBinding* b);
    void Adapter_IsPlayingVideo();
    void Adapter_IsAnyVideoVisible();
    void Adapter_StopVideos();
    void Adapter_ShowVideos();
    void Adapter_HideVideos();
    void Adapter_UnpauseVideos();
    void Adapter_PauseVideos();
    void Adapter_PlayVideoScaled();
    void Adapter_PlayVideo();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x140752bc0 symbol=RegisterVideoScriptFunctions status=cleaned name=RegisterVideoScriptFunctions subsys=client_entities
extern "C" void RegisterVideoScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_pszDescription = "Play a video";
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszScriptName = "PlayVideo";
        s_binding_0.m_pszFunction = "Script_PlayVideo";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        ScriptBinding_Deduce_1407a20b0(&s_binding_0);
        s_binding_0.m_pAdapter = (void*)&Adapter_PlayVideo;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Plays a video at position using coordinates scaled relative to the base screen resolution";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "PlayVideoScaled";
        s_binding_1.m_pszFunction = "Script_PlayVideoScaled";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        ScriptBinding_Deduce_1407a22c0(&s_binding_1);
        s_binding_1.m_pAdapter = (void*)&Adapter_PlayVideoScaled;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Pause all VGUI videos";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "PauseVideos";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_pszFunction = "Script_PauseVideos";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_2.m_ParamVec, 1);
        Script_AddParam(s_binding_2.m_ParamVec, 0x5);
        s_binding_2.m_pAdapter = (void*)&Adapter_PauseVideos;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Unpause all VGUI videos";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "UnpauseVideos";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_pszFunction = "Script_UnpauseVideos";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        s_binding_3.m_pAdapter = (void*)&Adapter_UnpauseVideos;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszDescription = "Hide all VGUI videos";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszScriptName = "HideVideos";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_pszFunction = "Script_HideVideos";
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pszReturnType = nullptr;
        s_binding_4.m_pszArgTypes = nullptr;
        s_binding_4.m_nFlags = 0;
        s_binding_4.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_4.m_ParamVec, 1);
        Script_AddParam(s_binding_4.m_ParamVec, 0x5);
        s_binding_4.m_pAdapter = (void*)&Adapter_HideVideos;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Unhide all VGUI videos";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "ShowVideos";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_nReturnType = 0;
        s_binding_5.m_pszFunction = "Script_ShowVideos";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = nullptr;
        s_binding_5.m_pszArgTypes = nullptr;
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 1);
        Script_AddParam(s_binding_5.m_ParamVec, 0x5);
        s_binding_5.m_pAdapter = (void*)&Adapter_ShowVideos;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Stop video currently playing";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "StopVideos";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_nReturnType = 0;
        s_binding_6.m_pszFunction = "Script_StopVideos";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pszReturnType = nullptr;
        s_binding_6.m_pszArgTypes = nullptr;
        s_binding_6.m_nFlags = 0;
        s_binding_6.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_6.m_ParamVec, 1);
        Script_AddParam(s_binding_6.m_ParamVec, 0x5);
        s_binding_6.m_pAdapter = (void*)&Adapter_StopVideos;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Returns true if there is a video currently playing";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszScriptName = "IsAnyVideoVisible";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_pszFunction = "Script_IsAnyVideoVisible";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pAdapter = (void*)&Adapter_IsAnyVideoVisible;
        s_binding_7.m_pszReturnType = nullptr;
        s_binding_7.m_pszArgTypes = nullptr;
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_nReturnType = 6;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_8;
        s_binding_8.m_ParamVec.m_nSize = 0;
        s_binding_8.m_pszDescription = "Returns true if there is a video currently playing with the given filename";
        s_binding_8.m_pParamTypes = nullptr;
        s_binding_8.m_pszScriptName = "IsPlayingVideo";
        s_binding_8.m_nParamCount = 0;
        s_binding_8.m_pszFunction = "Script_IsPlayingVideo";
        s_binding_8.m_bIsStatic = 0;
        s_binding_8.m_pszReturnType = nullptr;
        s_binding_8.m_pszArgTypes = nullptr;
        s_binding_8.m_nFlags = 0;
        s_binding_8.m_nReturnType = 6;
        s_binding_8.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_8.m_ParamVec, 1);
        Script_AddParam(s_binding_8.m_ParamVec, 0x22);
        s_binding_8.m_pAdapter = (void*)&Adapter_IsPlayingVideo;
        Script_RegisterFunc(vm, &s_binding_8, 0, false, false);
    }
}
} // namespace VideoScriptReg

// ===========================================================================
namespace DoFScriptReg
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
} // namespace DoFScriptReg
namespace DoFScriptReg
{

extern "C"
{
    extern void* g_pScriptVM;
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_DoF_LerpFarDepthToDefault();
    void Adapter_DoF_SetFarDepthToDefault();
    void Adapter_DoF_LerpNearDepthToDefault();
    void Adapter_DoF_SetNearDepthToDefault();
    void Adapter_DoF_LerpFarDepth();
    void Adapter_DoF_SetFarDepth();
    void Adapter_DoF_LerpNearDepth();
    void Adapter_DoF_SetNearDepth();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14062e8c0 symbol=RegisterDoFScriptFunctions status=cleaned name=RegisterDoFScriptFunctions subsys=client_entities
extern "C" void RegisterDoFScriptFunctions()
{
    void* vm = g_pScriptVM;
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Overrides the near DoF parameters immediately.";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "DoF_SetNearDepth";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_nReturnType = 0;
        s_binding_0.m_pszFunction = "ScriptDoFSetNearDepthTarget";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 2);
        Script_AddParam(s_binding_0.m_ParamVec, 0x1);
        Script_AddParam(s_binding_0.m_ParamVec, 0x1);
        s_binding_0.m_pAdapter = (void*)&Adapter_DoF_SetNearDepth;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Overrides the near DoF parameters over a period of time.";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "DoF_LerpNearDepth";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_pszFunction = "ScriptDoFLerpNearDepthTarget";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        s_binding_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_1.m_ParamVec, 3);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        s_binding_1.m_pAdapter = (void*)&Adapter_DoF_LerpNearDepth;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Overrides the far DoF parameters immediately.";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "DoF_SetFarDepth";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_pszFunction = "ScriptDoFSetFarDepthTarget";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_2.m_ParamVec, 2);
        Script_AddParam(s_binding_2.m_ParamVec, 0x1);
        Script_AddParam(s_binding_2.m_ParamVec, 0x1);
        s_binding_2.m_pAdapter = (void*)&Adapter_DoF_SetFarDepth;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Overrides the far DoF parameters over a period of time.";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "DoF_LerpFarDepth";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_pszFunction = "ScriptDoFLerpFarDepthTarget";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 3);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        s_binding_3.m_pAdapter = (void*)&Adapter_DoF_LerpFarDepth;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszDescription = "Restores the near DoF parameters to their defaults immediately.";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszScriptName = "DoF_SetNearDepthToDefault";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_pszFunction = "ScriptDoFSetNearDepthToDefault";
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pAdapter = (void*)&Adapter_DoF_SetNearDepthToDefault;
        s_binding_4.m_pszReturnType = nullptr;
        s_binding_4.m_pszArgTypes = nullptr;
        s_binding_4.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Restores the near DoF parameters to their defaults over a period of time.";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "DoF_LerpNearDepthToDefault";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_nReturnType = 0;
        s_binding_5.m_pszFunction = "ScriptDoFLerpNearDepthToDefault";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = nullptr;
        s_binding_5.m_pszArgTypes = nullptr;
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 1);
        Script_AddParam(s_binding_5.m_ParamVec, 0x1);
        s_binding_5.m_pAdapter = (void*)&Adapter_DoF_LerpNearDepthToDefault;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Restores the far DoF parameters to their defaults immediately.";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "DoF_SetFarDepthToDefault";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_nReturnType = 0;
        s_binding_6.m_pszFunction = "ScriptDoFSetFarDepthToDefault";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pAdapter = (void*)&Adapter_DoF_SetFarDepthToDefault;
        s_binding_6.m_pszReturnType = nullptr;
        s_binding_6.m_pszArgTypes = nullptr;
        s_binding_6.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Restores the far DoF parameters to their defaults over a period of time.";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszScriptName = "DoF_LerpFarDepthToDefault";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_nReturnType = 0;
        s_binding_7.m_pszFunction = "ScriptDoFLerpFarDepthToDefault";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pszReturnType = nullptr;
        s_binding_7.m_pszArgTypes = nullptr;
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_7.m_ParamVec, 1);
        Script_AddParam(s_binding_7.m_ParamVec, 0x1);
        s_binding_7.m_pAdapter = (void*)&Adapter_DoF_LerpFarDepthToDefault;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
}
} // namespace DoFScriptReg

// ===========================================================================
namespace ButtonPairScriptReg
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
} // namespace ButtonPairScriptReg
namespace ButtonPairScriptReg
{

extern "C"
{
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_ActivateOffhandWeaponByIndex();
    void Adapter_WeaponModCommand_Toggle();
    void Adapter_WeaponModCommand_Remove();
    void Adapter_WeaponModCommand_Add();
    void Adapter_PingCommandExecuteEnemySpotted();
    void Adapter_PingCommandExecuteUsePrompt();
    void Adapter_PingCommandExecuteQueued();
    void Adapter_PingCommandQueueTrace();
    void Adapter_LinkButtonPair();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x140702d30 symbol=RegisterButtonPairScriptFunctions status=cleaned name=RegisterButtonPairScriptFunctions subsys=client_entities
extern "C" void RegisterButtonPairScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Links a pair of buttons to an output";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "LinkButtonPair";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_nReturnType = 0;
        s_binding_0.m_pszFunction = "Script_LinkButtonPair";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 3);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        Script_AddParam(s_binding_0.m_ParamVec, 0x5);
        s_binding_0.m_pAdapter = (void*)&Adapter_LinkButtonPair;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszScriptName = "PingCommandQueueTrace";
        s_binding_1.m_pszDescription = "";
        s_binding_1.m_pszFunction = "Script_PingCommandQueueTrace";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pAdapter = (void*)&Adapter_PingCommandQueueTrace;
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = "void";
        s_binding_1.m_pszArgTypes = "";
        s_binding_1.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_pszDescription = "";
        s_binding_2.m_pszArgTypes = "int pingType, int userTicketId";
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszScriptName = "PingCommandExecuteQueued";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszFunction = "Script_PingCommandExecuteQueued";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pszReturnType = "void";
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_2.m_ParamVec, 2);
        Script_AddParam(s_binding_2.m_ParamVec, 0x5);
        Script_AddParam(s_binding_2.m_ParamVec, 0x5);
        s_binding_2.m_pAdapter = (void*)&Adapter_PingCommandExecuteQueued;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_pszDescription = "";
        s_binding_3.m_pszArgTypes = "int pingType, vector pingOrigin, entity pingEnt, int userTicketId";
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszScriptName = "PingCommandExecuteUsePrompt";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszFunction = "Script_PingCommandExecuteUsePrompt";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = "void";
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 4);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        Script_AddParam(s_binding_3.m_ParamVec, 0x3);
        Script_AddParam(s_binding_3.m_ParamVec, 0xd);
        Script_AddParam(s_binding_3.m_ParamVec, 0x5);
        s_binding_3.m_pAdapter = (void*)&Adapter_PingCommandExecuteUsePrompt;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_pszDescription = "";
        s_binding_4.m_pszArgTypes = "entity ent, int userTicketId";
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszScriptName = "PingCommandExecuteEnemySpotted";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszFunction = "Script_PingCommandExecuteEnemySpotted";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pszReturnType = "void";
        s_binding_4.m_nFlags = 0;
        s_binding_4.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_4.m_ParamVec, 2);
        Script_AddParam(s_binding_4.m_ParamVec, 0xd);
        Script_AddParam(s_binding_4.m_ParamVec, 0x5);
        s_binding_4.m_pAdapter = (void*)&Adapter_PingCommandExecuteEnemySpotted;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Adds a mod to a weapon in the local player's inventory.";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "WeaponModCommand_Add";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_nReturnType = 0;
        s_binding_5.m_pszFunction = "Script_WeaponModCommand_Add";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = "void";
        s_binding_5.m_pszArgTypes = "entity weapon, string modName";
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 2);
        Script_AddParam(s_binding_5.m_ParamVec, 0xd);
        Script_AddParam(s_binding_5.m_ParamVec, 0x22);
        s_binding_5.m_pAdapter = (void*)&Adapter_WeaponModCommand_Add;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Removes a mod from a weapon in the local player's inventory.";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "WeaponModCommand_Remove";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_nReturnType = 0;
        s_binding_6.m_pszFunction = "Script_WeaponModCommand_Remove";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pszReturnType = "void";
        s_binding_6.m_pszArgTypes = "entity weapon, string modName";
        s_binding_6.m_nFlags = 0;
        s_binding_6.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_6.m_ParamVec, 2);
        Script_AddParam(s_binding_6.m_ParamVec, 0xd);
        Script_AddParam(s_binding_6.m_ParamVec, 0x22);
        s_binding_6.m_pAdapter = (void*)&Adapter_WeaponModCommand_Remove;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Toggles a mod on the active weapon.";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszArgTypes = "string modName";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_nReturnType = 0;
        s_binding_7.m_pszScriptName = "WeaponModCommand_Toggle";
        s_binding_7.m_pszFunction = "Script_WeaponModCommand_Toggle";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pszReturnType = "void";
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_7.m_ParamVec, 1);
        Script_AddParam(s_binding_7.m_ParamVec, 0x22);
        s_binding_7.m_pAdapter = (void*)&Adapter_WeaponModCommand_Toggle;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_8;
        s_binding_8.m_ParamVec.m_nSize = 0;
        s_binding_8.m_pszDescription = "Activates the specified offhand weapon.";
        s_binding_8.m_pParamTypes = nullptr;
        s_binding_8.m_pszArgTypes = "int offhandIndex";
        s_binding_8.m_nParamCount = 0;
        s_binding_8.m_nReturnType = 0;
        s_binding_8.m_pszScriptName = "ActivateOffhandWeaponByIndex";
        s_binding_8.m_pszFunction = "Script_ActivateOffhandWeaponByIndex";
        s_binding_8.m_bIsStatic = 0;
        s_binding_8.m_pszReturnType = "void";
        s_binding_8.m_nFlags = 0;
        s_binding_8.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_8.m_ParamVec, 1);
        Script_AddParam(s_binding_8.m_ParamVec, 0x5);
        s_binding_8.m_pAdapter = (void*)&Adapter_ActivateOffhandWeaponByIndex;
        Script_RegisterFunc(vm, &s_binding_8, 0, false, false);
    }
}
} // namespace ButtonPairScriptReg

// ===========================================================================
namespace GamepadScriptReg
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
} // namespace GamepadScriptReg
namespace GamepadScriptReg
{

extern "C"
{
    void ScriptReg_Begin_1409908b0(void* vm);
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptReg_End_1402b75d0(void* vm);
    void Adapter_ShortenNumber();
    void Adapter_ShouldUserSeeEULAForEU();
    void Adapter_UnbindAllGamepad();
    void Adapter_IsGamepadEnabled();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14077fa50 symbol=RegisterGamepadScriptFunctions status=cleaned name=RegisterGamepadScriptFunctions subsys=client_entities
extern "C" void RegisterGamepadScriptFunctions(void* vm)
{
    ScriptReg_Begin_1409908b0(vm);
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_nReturnType = 6;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Checks if gamepad is enabled (either through convar or playlist)";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "IsGamepadEnabled";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_pszFunction = "Script_IsGamepadEnabled";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pAdapter = (void*)&Adapter_IsGamepadEnabled;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Unbinds all gamepad buttons";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "UnbindAllGamepad";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_pszFunction = "Script_UnbindAllGamepad";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pAdapter = (void*)&Adapter_UnbindAllGamepad;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Checks if the current user should receive the EU version of the EULA or not";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "ShouldUserSeeEULAForEU";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_pszFunction = "Script_ShouldUserSeeEULAForEU";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pAdapter = (void*)&Adapter_ShouldUserSeeEULAForEU;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_nReturnType = 6;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Shortens a number and make it pretty for display. Localizes for commas vs dot notation";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "ShortenNumber";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_pszFunction = "Script_ShortenNumber";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_nReturnType = 34;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x22);
        s_binding_3.m_pAdapter = (void*)&Adapter_ShortenNumber;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    ScriptReg_End_1402b75d0(vm);
}
} // namespace GamepadScriptReg

// ===========================================================================
namespace PakFileScriptReg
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
} // namespace PakFileScriptReg
namespace PakFileScriptReg
{

extern "C"
{
    extern void* g_pScriptVM;
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterConst(void* vm, const char* name, s32 val);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_ClientPakFile_Unload();
    void Adapter_ClientPakFile_RequestAsyncLoad();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x1406408c0 symbol=RegisterPakFileScriptFunctions status=cleaned name=RegisterPakFileScriptFunctions subsys=client_entities
extern "C" void RegisterPakFileScriptFunctions()
{
    void* vm = g_pScriptVM;
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_nReturnType = 5;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Start async load of an asset pakfile. Return the file handle or -1 if it fails. ClientCodeCallback_PakRequestFinished is called with the file status when load succeeds or fails.";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszArgTypes = "string rpakPath";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_pszScriptName = "ClientPakFile_RequestAsyncLoad";
        s_binding_0.m_pszFunction = "ClientPakFile_RequestAsyncLoad";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = "int";
        s_binding_0.m_nFlags = 0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 1);
        Script_AddParam(s_binding_0.m_ParamVec, 0x22);
        s_binding_0.m_pAdapter = (void*)&Adapter_ClientPakFile_RequestAsyncLoad;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Unload a loaded asset pakfile. Returns an error code or PAK_STATUS_FREED on success.";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszArgTypes = "int pakId";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_pszScriptName = "ClientPakFile_Unload";
        s_binding_1.m_pszFunction = "ClientPakFile_Unload";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = "int";
        s_binding_1.m_nFlags = 0;
        s_binding_1.m_nReturnType = 5;
        s_binding_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_1.m_ParamVec, 1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x5);
        s_binding_1.m_pAdapter = (void*)&Adapter_ClientPakFile_Unload;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
        Script_RegisterConst(vm, "PAK_STATUS_FREED", 0);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_PENDING", 1);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_REPAK_RUNNING", 2);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_REPAK_DONE", 3);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_STARTING", 4);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_PAKHDR", 5);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_PATCH_INIT", 6);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_PATCH_EDIT_STREAM", 7);
        Script_RegisterConst(vm, "PAK_STATUS_LOAD_ASSETS", 8);
        Script_RegisterConst(vm, "PAK_STATUS_LOADED", 9);
        Script_RegisterConst(vm, "PAK_STATUS_UNLOAD_PENDING", 10);
        Script_RegisterConst(vm, "PAK_STATUS_FREE_PENDING", 11);
        Script_RegisterConst(vm, "PAK_STATUS_CANCELING", 12);
        Script_RegisterConst(vm, "PAK_STATUS_ERROR", 13);
        Script_RegisterConst(vm, "PAK_STATUS_INVALID_PAKHANDLE", 14);
        Script_RegisterConst(vm, "PAK_STATUS_BUSY", 15);
    }
}
} // namespace PakFileScriptReg

// ===========================================================================
namespace ClientClassScriptReg
{

struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void ParamVec_Init_140317430(void* vec, s64 cap);
extern "C" void ParamVec_Grow_1401e9c50(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(s64 n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(s64 n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

void ParamTypeVec::Reserve(s64 n) { ParamVec_Init_140317430(this, n); }
void ParamTypeVec::Grow(s64 num) { ParamVec_Grow_1401e9c50(this, num); }

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;
    const char*  m_pszFunction;
    const char*  m_pszDescription;
    const char*  m_pszReturnType;
    const char*  m_pszArgTypes;
    u8           m_b28;
    u8           m_bIsStatic;
    u8           pad_2a[2];
    s32          m_nFlags;
    const char*  m_pParamTypes;
    s32          m_nParamCount;
    s32          m_nReturnType;
    ParamTypeVec m_ParamVec;
    void*        m_pAdapter;

    FORCEINLINE ScriptFuncBinding()
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

} // namespace ClientClassScriptReg

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientClassScriptReg
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity(nAllocationRequested);
        m_nSize += num;
    }

    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector(1);
        new (&m_pMemory[idx]) T();
        return idx;
    }
};

struct ScriptClassDesc
{
    const char*                   m_pszScriptName;
    const char*                   m_pszClassName;
    const char*                   m_pszDescription;
    ScriptClassDesc*              m_pBaseClass;
    CUtlVector<ScriptFuncBinding> m_Functions;
    CUtlVector<ScriptFuncBinding> m_ManualFunctions;
    u8                            m_pad60[0x10];
    void*                         m_pNext;
};

extern "C" bool g_reg_16A292860;
extern "C" bool g_reg_16A2A97DC;
extern "C" ScriptClassDesc g_class_141F1F350;
extern "C" ScriptClassDesc g_class_141F29760;
extern "C" ScriptClassDesc g_base_141F257B0;
extern "C" ScriptClassDesc g_base_141F2E810;
extern "C" void Adapter_14069CB80();
extern "C" void Adapter_1406A5F50();
extern "C" void Adapter_1406A5FB0();

} // namespace ClientClassScriptReg
namespace ClientClassScriptReg
{

// @decomp va=0x140694aa0 symbol=Script_Register_C_DynamicProp_ClassFuncs status=cleaned name=Script_Register_C_DynamicProp_ClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Register_C_DynamicProp_ClassFuncs()
{
    if (g_reg_16A2A97DC)
        return;
    g_reg_16A2A97DC = true;
    g_class_141F1F350.m_pszDescription = "Dynamic Prop";
    g_class_141F1F350.m_pszScriptName = "C_DynamicProp";
    g_class_141F1F350.m_pszClassName = "C_DynamicProp";
    g_class_141F1F350.m_pBaseClass = &g_base_141F2E810;
    g_class_141F1F350.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_141F1F350.m_Functions.m_pMemory[g_class_141F1F350.m_Functions.AddToTail()];
        b.m_pszDescription = "Sets the entity used for weapon hand IK";
        b.m_pszScriptName = "SetIKWeapon";
        b.m_pszFunction = "Script_SetIKWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_14069CB80;
    }
}

// @decomp va=0x140640130 symbol=Script_Register_C_NPC_SentryTurret_ClassFuncs status=cleaned name=Script_Register_C_NPC_SentryTurret_ClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Register_C_NPC_SentryTurret_ClassFuncs()
{
    if (g_reg_16A292860)
        return;
    g_reg_16A292860 = true;
    g_class_141F29760.m_pszDescription = "Turret";
    g_class_141F29760.m_pszScriptName = "C_NPC_SentryTurret";
    g_class_141F29760.m_pszClassName = "C_NPC_SentryTurret";
    g_class_141F29760.m_pBaseClass = &g_base_141F257B0;
    g_class_141F29760.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_141F29760.m_Functions.m_pMemory[g_class_141F29760.m_Functions.AddToTail()];
        b.m_pszDescription = "Gets the turret's current state. Enum values under TURRET_***";
        b.m_pszScriptName = "GetTurretState";
        b.m_pszFunction = "GetTurretState";
        b.m_pAdapter = (void*)&Adapter_1406A5FB0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = g_class_141F29760.m_Functions.m_pMemory[g_class_141F29760.m_Functions.AddToTail()];
        b.m_pszDescription = "Gets the turret's control panel set on the server";
        b.m_pszScriptName = "GetControlPanel";
        b.m_pszFunction = "GetControlPanel";
        b.m_pAdapter = (void*)&Adapter_1406A5F50;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
}
} // namespace ClientClassScriptReg

// ===========================================================================
namespace ClientCommonInputReg
{
struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};
struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};
struct SQObject
{
    u32   m_Type;
    s32   m_Pad04;
    union { s64 m_Raw64; s32 m_nInt; SQRefCounted* m_pRef; };
};
struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable;
    u8       pad4050[0x98];
    SQObject m_Consts;
};
struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState;
    u8             pad68[0x10];
    u32            m_nTop;
    u8             pad7c[0x0c];
    SQObject*      m_pStack;
};
struct CSquirrelVM
{
    void* pad00;
    SQVM* m_hVM; // +0x08
};

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;
    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;
    const char* m_pszFunction;
    const char* m_pszDescription;
    const char* m_pszReturnType;
    const char* m_pszArgTypes;
    u8          m_b28;
    u8          m_bIsStatic;
    u8          pad_2a[2];
    s32         m_nFlags;
    const char* m_pParamTypes;
    s32         m_nParamCount;
    s32         m_nReturnType;
    ParamVec    m_ParamVec;
    void*       m_pAdapter;
    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};
struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};
} // namespace ClientCommonInputReg

namespace ClientCommonInputReg
{

extern "C"
{
    SQString* SQ_CreateString(void* pTable, const char* s, s32 len);
    void SQ_NewSlot(SQVM* v, s32 idx);
    void UtlMem_Init(ParamVec* v, int nGrow, s64 nInit);
    void ScriptVec_Reserve(ParamVec* v, int n);
    void ScriptVec_Grow(ParamVec* v, s64 num);
    void Script_RegisterFunc(CSquirrelVM* vm, void* b, u32 r8, bool r9, bool bFlag);
    extern CSquirrelVM* g_W12M_VM_14D4D9700;
    void RegisterInputScriptSubFuncs(CSquirrelVM* vm);
    void Adapter_SetInMenuForButtonCallbacks();
    void Adapter_RegisterButtonPressedCallback();
    void Adapter_DeregisterButtonPressedCallback();
    void Adapter_RegisterButtonReleasedCallback();
    void Adapter_DeregisterButtonReleasedCallback();
    void Adapter_RegisterMenuButtonPressedCallback();
    void Adapter_RegisterMenuButtonReleasedCallback();
    void Adapter_RegisterStickMovedCallback();
    void Adapter_DeregisterStickMovedCallback();
    void Adapter_RegisterConCommandTriggeredCallback();
    void Adapter_DeregisterConCommandTriggeredCallback();
    void Adapter_HudInput_PushContext();
    void Adapter_HudInput_PopContext();
    void Adapter_GetKeyCodeForBinding();
    void Adapter_GetKeyHeldBinding();
    void Adapter_GetKeyTappedBinding();
    void Adapter_InputGetAxis();
    void Adapter_InputIsButtonDown();
    void Adapter_RegisterNetworkedVariable();
    void Adapter_GetNetworkedVariableIndex();
    void Adapter_RegisterNetworkedVariableChangeCallback_bool();
    void Adapter_RegisterNetworkedVariableChangeCallback_int();
    void Adapter_RegisterNetworkedVariableChangeCallback_float();
    void Adapter_RegisterNetworkedVariableChangeCallback_time();
    void Adapter_RegisterNetworkedVariableChangeCallback_ent();
    void Adapter_GetGlobalNetEnt();
    void Adapter_GetGlobalNetTime();
    void Adapter_GetGlobalNetFloat();
    void Adapter_GetGlobalNetInt();
    void Adapter_GetGlobalNetBool();
}

void ParamVec::Reserve(int n) { ScriptVec_Reserve(this, n); }
void ParamVec::Grow(s64 num) { ScriptVec_Grow(this, num); }
FORCEINLINE ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    UtlMem_Init(&m_ParamVec, 0, 0);
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000) ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000) { SQRefCounted* pOld = dst.m_pRef; dst = src; if (!--pOld->m_nRefCount) pOld->Release(); }
    else { dst = src; }
}
FORCEINLINE void PushObj(SQVM* v, const SQObject& obj) { u32 idx = v->m_nTop; v->m_nTop = idx + 1; AssignObj(v->m_pStack[idx], obj); }
FORCEINLINE void PushStringInline(SQVM* v, const char* s)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQ_CreateString(ss->m_pStringTable, s, -1);
    SQObject obj; obj.m_Type = 0x08000010; obj.m_Pad04 = 0; obj.m_pRef = str; str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount; PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount) obj.m_pRef->Release();
}
FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj; obj.m_Type = 0x05000002; obj.m_Pad04 = 0; obj.m_Raw64 = 0; obj.m_nInt = val; PushObj(v, obj);
}
FORCEINLINE void RegConst(SQVM* v, const char* name, s32 val) { PushStringInline(v, name); PushIntInline(v, val); SQ_NewSlot(v, -3); }
FORCEINLINE void SQPopInline(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

// @decomp va=0x14088b690 symbol=RegisterCommonScriptFuncsAndConsts_14088B690 status=cleaned name=RegisterCommonScriptFuncsAndConsts subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterCommonScriptFuncsAndConsts_14088B690(CSquirrelVM* vm, bool bExtra)
{
    SQVM* v = vm->m_hVM;
    PushObj(v, v->m_pSharedState->m_Consts);
    RegConst(v, "SNDC_GLOBAL", 0);
    RegConst(v, "SNDC_PLAYER_GLOBAL", 1);
    RegConst(v, "SNDC_PLAYER_EXCLUSIVE", 2);
    RegConst(v, "SNDC_TITAN_SOUL", 3);
    RegConst(v, "SNDC_DEATH_BOX", 4);
    RegConst(v, "SNVT_BOOL", 0);
    RegConst(v, "SNVT_INT", 1);
    RegConst(v, "SNVT_UNSIGNED_INT", 2);
    RegConst(v, "SNVT_BIG_INT", 3);
    RegConst(v, "SNVT_FLOAT_RANGE", 4);
    RegConst(v, "SNVT_FLOAT_RANGE_OVER_TIME", 5);
    RegConst(v, "SNVT_TIME", 6);
    RegConst(v, "SNVT_ENTITY", 7);
    SQPopInline(v);
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_b28 = 0;
        s_bind_0.m_pszDescription = "Registers a named networked variable.";
        s_bind_0.m_pszReturnType = "void";
        s_bind_0.m_pszArgTypes = "string name, int SNDC_category, int SNVT_type, var defaultValue = 0, float rangemin = 0, float rangemax = 0";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pszScriptName = "RegisterNetworkedVariable";
        s_bind_0.m_pszFunction = "Script_RegisterNetworkedVariable";
        s_bind_0.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariable;
        Script_RegisterFunc(vm, &s_bind_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_b28 = 0;
        s_bind_1.m_pszDescription = "Gets the internal index used to reference a scripted network variable. For use with FX_PATTACH_SCRIPT_NETWORK_VAR.";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_pszReturnType = "int";
        s_bind_1.m_pszArgTypes = "string name";
        s_bind_1.m_pszScriptName = "GetNetworkedVariableIndex";
        s_bind_1.m_pszFunction = "Script_GetNetworkedVariableIndex";
        s_bind_1.m_pAdapter = (void*)&Adapter_GetNetworkedVariableIndex;
        Script_RegisterFunc(vm, &s_bind_1, 0, true, false);
    }
    if (!bExtra)
    {
        {
            static ScriptFuncBinding s_bind_2;
            s_bind_2.m_pszReturnType = "void";
            s_bind_2.m_pszArgTypes = "string name, void functionref( entity ent, bool oldval, bool newval, bool actuallyChanged )";
            s_bind_2.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not the default. In these cases, \"actuallyChanged\" will be false.";
            s_bind_2.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_bool";
            s_bind_2.m_b28 = 0;
            s_bind_2.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_BOOL>";
            s_bind_2.m_nFlags = 0;
            s_bind_2.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_bool;
            Script_RegisterFunc(vm, &s_bind_2, 0, true, false);
        }
        {
            static ScriptFuncBinding s_bind_3;
            s_bind_3.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not the default. In these cases, \"actuallyChanged\" will be false.";
            s_bind_3.m_pszArgTypes = "string name, void functionref( entity ent, int oldval, int newval, bool actuallyChanged )";
            s_bind_3.m_pszReturnType = "void";
            s_bind_3.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_int";
            s_bind_3.m_b28 = 0;
            s_bind_3.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_INT>";
            s_bind_3.m_nFlags = 0;
            s_bind_3.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_int;
            Script_RegisterFunc(vm, &s_bind_3, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_4;
            s_bind_4.m_pszReturnType = "void";
            s_bind_4.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_float";
            s_bind_4.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries. In these cases, \"actuallyChanged\" will be false.";
            s_bind_4.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_FLOAT_RANGE>";
            s_bind_4.m_pszArgTypes = "string name, void functionref( entity ent, float oldval, float newval, bool actuallyChanged )";
            s_bind_4.m_b28 = 0;
            s_bind_4.m_nFlags = 0;
            s_bind_4.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_float;
            Script_RegisterFunc(vm, &s_bind_4, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_5;
            s_bind_5.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries. In these cases, \"actuallyChanged\" will be false.";
            s_bind_5.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_time";
            s_bind_5.m_pszReturnType = "void";
            s_bind_5.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_TIME>";
            s_bind_5.m_pszArgTypes = "string name, void functionref( entity ent, float oldval, float newval, bool actuallyChanged )";
            s_bind_5.m_b28 = 0;
            s_bind_5.m_nFlags = 0;
            s_bind_5.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_time;
            Script_RegisterFunc(vm, &s_bind_5, 0, true, false);
        }
        {
            static ScriptFuncBindingDyn s_bind_6;
            s_bind_6.m_pszReturnType = "void";
            s_bind_6.m_pszDescription = "Registers a function to be called on the client when the networked variable changes. If the variable is on an entity, the function will also be called when the owning entity is created/destroyed and at kill replay boundaries if its value is not null. In these cases, \"actuallyChanged\" will be false.";
            s_bind_6.m_b28 = 0;
            s_bind_6.m_pszArgTypes = "string name, void functionref( entity ent, entity oldval, entity newval, bool actuallyChanged )";
            s_bind_6.m_nFlags = 0;
            s_bind_6.m_pszScriptName = "RegisterNetworkedVariableChangeCallback_ent";
            s_bind_6.m_pszFunction = "Script_RegisterNetworkedVariableChangeCallback<SNVT_ENTITY>";
            s_bind_6.m_pAdapter = (void*)&Adapter_RegisterNetworkedVariableChangeCallback_ent;
            Script_RegisterFunc(vm, &s_bind_6, 0, true, false);
        }
    }
    {
        static ScriptFuncBindingDyn s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Gets a global bool network variable (see RegisterNetworkedVariable)";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "GetGlobalNetBool";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_pszFunction = "Script_GetGlobalNetBool_Client";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 6;
        s_bind_7.m_ParamVec.SetCount(1);
        s_bind_7.m_ParamVec.AddToTail(34);
        s_bind_7.m_pAdapter = (void*)&Adapter_GetGlobalNetBool;
        Script_RegisterFunc(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Gets an global int network variable (see RegisterNetworkedVariable)";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "GetGlobalNetInt";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_pszFunction = "Script_GetGlobalNetInt_Client";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 5;
        s_bind_8.m_ParamVec.SetCount(1);
        s_bind_8.m_ParamVec.AddToTail(34);
        s_bind_8.m_pAdapter = (void*)&Adapter_GetGlobalNetInt;
        Script_RegisterFunc(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Gets a global float network variable (see RegisterNetworkedVariable)";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "GetGlobalNetFloat";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszFunction = "Script_GetGlobalNetFloat_Client";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 1;
        s_bind_9.m_ParamVec.SetCount(1);
        s_bind_9.m_ParamVec.AddToTail(34);
        s_bind_9.m_pAdapter = (void*)&Adapter_GetGlobalNetFloat;
        Script_RegisterFunc(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Gets a global time (float) network variable (see RegisterNetworkedVariable)";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "GetGlobalNetTime";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Script_GetGlobalNetTime_Client";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 1;
        s_bind_10.m_ParamVec.SetCount(1);
        s_bind_10.m_ParamVec.AddToTail(34);
        s_bind_10.m_pAdapter = (void*)&Adapter_GetGlobalNetTime;
        Script_RegisterFunc(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Gets a global entity network variable (see RegisterNetworkedVariable)";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GetGlobalNetEnt";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Script_GetGlobalNetEnt_Client";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 13;
        s_bind_11.m_ParamVec.SetCount(1);
        s_bind_11.m_ParamVec.AddToTail(34);
        s_bind_11.m_pAdapter = (void*)&Adapter_GetGlobalNetEnt;
        Script_RegisterFunc(vm, &s_bind_11, 0, false, false);
    }
}

// @decomp va=0x140784ed0 symbol=RegisterInputScriptFuncs_140784ED0 status=cleaned name=RegisterInputScriptFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterInputScriptFuncs_140784ED0(CSquirrelVM* vm)
{
    RegisterInputScriptSubFuncs(vm);
    {
        static ScriptFuncBinding s_in_0;
        s_in_0.m_nReturnType = 6;
        s_in_0.m_ParamVec.m_Size = 0;
        s_in_0.m_pszDescription = "Given button id (ex: BUTTON_A), returns true if button is down.";
        s_in_0.m_pParamTypes = nullptr;
        s_in_0.m_pszScriptName = "InputIsButtonDown";
        s_in_0.m_nParamCount = 0;
        s_in_0.m_pszFunction = "ScriptInputIsButtonDown";
        s_in_0.m_bIsStatic = 0;
        s_in_0.m_pszReturnType = nullptr;
        s_in_0.m_pszArgTypes = nullptr;
        s_in_0.m_nFlags = 0;
        s_in_0.m_ParamVec.SetCount(1);
        s_in_0.m_ParamVec.AddToTail(5);
        s_in_0.m_pAdapter = (void*)&Adapter_InputIsButtonDown;
        Script_RegisterFunc(vm, &s_in_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_1;
        s_in_1.m_ParamVec.m_Size = 0;
        s_in_1.m_pszDescription = "Given axis id (ex: ANALOG_LEFT_X) returns the value of the axis, in the (-1,1) range.";
        s_in_1.m_pParamTypes = nullptr;
        s_in_1.m_pszScriptName = "InputGetAxis";
        s_in_1.m_nParamCount = 0;
        s_in_1.m_pszFunction = "ScriptInputGetAxis";
        s_in_1.m_bIsStatic = 0;
        s_in_1.m_pszReturnType = nullptr;
        s_in_1.m_pszArgTypes = nullptr;
        s_in_1.m_nFlags = 0;
        s_in_1.m_nReturnType = 1;
        s_in_1.m_ParamVec.SetCount(1);
        s_in_1.m_ParamVec.AddToTail(5);
        s_in_1.m_pAdapter = (void*)&Adapter_InputGetAxis;
        Script_RegisterFunc(vm, &s_in_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_2;
        s_in_2.m_ParamVec.m_Size = 0;
        s_in_2.m_pParamTypes = ".b";
        s_in_2.m_pszDescription = "";
        s_in_2.m_pszArgTypes = "inMenu";
        *(u64*)&s_in_2.m_nParamCount = 0;
        s_in_2.m_pszScriptName = "SetInMenuForButtonCallbacks";
        s_in_2.m_pszFunction = "SetInMenuForButtonCallbacks";
        s_in_2.m_bIsStatic = 0;
        s_in_2.m_pszReturnType = "void";
        s_in_2.m_nFlags = 0;
        s_in_2.m_pAdapter = (void*)&Adapter_SetInMenuForButtonCallbacks;
        Script_RegisterFunc(vm, &s_in_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_3;
        s_in_3.m_pszDescription = "";
        s_in_3.m_pszScriptName = "RegisterButtonPressedCallback";
        s_in_3.m_pszFunction = "RegisterButtonPressedCallback";
        s_in_3.m_ParamVec.m_Size = 0;
        s_in_3.m_pParamTypes = ".ic";
        *(u64*)&s_in_3.m_nParamCount = 0;
        s_in_3.m_bIsStatic = 0;
        s_in_3.m_pszReturnType = "void";
        s_in_3.m_pszArgTypes = "buttonID, callback";
        s_in_3.m_nFlags = 0;
        s_in_3.m_pAdapter = (void*)&Adapter_RegisterButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_4;
        s_in_4.m_pszDescription = "";
        s_in_4.m_pszScriptName = "DeregisterButtonPressedCallback";
        s_in_4.m_pszFunction = "DeregisterButtonPressedCallback";
        s_in_4.m_ParamVec.m_Size = 0;
        s_in_4.m_pParamTypes = ".ic";
        *(u64*)&s_in_4.m_nParamCount = 0;
        s_in_4.m_bIsStatic = 0;
        s_in_4.m_pszReturnType = "void";
        s_in_4.m_pszArgTypes = "buttonID, callback";
        s_in_4.m_nFlags = 0;
        s_in_4.m_pAdapter = (void*)&Adapter_DeregisterButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_5;
        s_in_5.m_pszDescription = "";
        s_in_5.m_pszScriptName = "RegisterButtonReleasedCallback";
        s_in_5.m_pszFunction = "RegisterButtonReleasedCallback";
        s_in_5.m_ParamVec.m_Size = 0;
        s_in_5.m_pParamTypes = ".ic";
        *(u64*)&s_in_5.m_nParamCount = 0;
        s_in_5.m_bIsStatic = 0;
        s_in_5.m_pszReturnType = "void";
        s_in_5.m_pszArgTypes = "buttonID, callback";
        s_in_5.m_nFlags = 0;
        s_in_5.m_pAdapter = (void*)&Adapter_RegisterButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_6;
        s_in_6.m_pszDescription = "";
        s_in_6.m_pszScriptName = "DeregisterButtonReleasedCallback";
        s_in_6.m_pszFunction = "DeregisterButtonReleasedCallback";
        s_in_6.m_ParamVec.m_Size = 0;
        s_in_6.m_pParamTypes = ".ic";
        *(u64*)&s_in_6.m_nParamCount = 0;
        s_in_6.m_bIsStatic = 0;
        s_in_6.m_pszReturnType = "void";
        s_in_6.m_pszArgTypes = "buttonID, callback";
        s_in_6.m_nFlags = 0;
        s_in_6.m_pAdapter = (void*)&Adapter_DeregisterButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_7;
        s_in_7.m_pszDescription = "";
        s_in_7.m_pszScriptName = "RegisterMenuButtonPressedCallback";
        s_in_7.m_pszFunction = "RegisterMenuButtonPressedCallback";
        s_in_7.m_ParamVec.m_Size = 0;
        s_in_7.m_pParamTypes = ".ic";
        *(u64*)&s_in_7.m_nParamCount = 0;
        s_in_7.m_bIsStatic = 0;
        s_in_7.m_pszReturnType = "void";
        s_in_7.m_pszArgTypes = "buttonID, callback";
        s_in_7.m_nFlags = 0;
        s_in_7.m_pAdapter = (void*)&Adapter_RegisterMenuButtonPressedCallback;
        Script_RegisterFunc(vm, &s_in_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_8;
        s_in_8.m_pszDescription = "";
        s_in_8.m_pszScriptName = "RegisterMenuButtonReleasedCallback";
        s_in_8.m_pszFunction = "RegisterMenuButtonReleasedCallback";
        s_in_8.m_ParamVec.m_Size = 0;
        s_in_8.m_pParamTypes = ".ic";
        *(u64*)&s_in_8.m_nParamCount = 0;
        s_in_8.m_bIsStatic = 0;
        s_in_8.m_pszReturnType = "void";
        s_in_8.m_pszArgTypes = "buttonID, callback";
        s_in_8.m_nFlags = 0;
        s_in_8.m_pAdapter = (void*)&Adapter_RegisterMenuButtonReleasedCallback;
        Script_RegisterFunc(vm, &s_in_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_9;
        s_in_9.m_pszDescription = "";
        s_in_9.m_pszScriptName = "RegisterStickMovedCallback";
        s_in_9.m_pszFunction = "RegisterStickMovedCallback";
        s_in_9.m_ParamVec.m_Size = 0;
        s_in_9.m_pParamTypes = ".ic";
        *(u64*)&s_in_9.m_nParamCount = 0;
        s_in_9.m_bIsStatic = 0;
        s_in_9.m_pszReturnType = "void";
        s_in_9.m_pszArgTypes = "axisID, callback";
        s_in_9.m_nFlags = 0;
        s_in_9.m_pAdapter = (void*)&Adapter_RegisterStickMovedCallback;
        Script_RegisterFunc(vm, &s_in_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_10;
        s_in_10.m_pszDescription = "";
        s_in_10.m_pszScriptName = "DeregisterStickMovedCallback";
        s_in_10.m_pszFunction = "DeregisterStickMovedCallback";
        s_in_10.m_ParamVec.m_Size = 0;
        s_in_10.m_pParamTypes = ".ic";
        *(u64*)&s_in_10.m_nParamCount = 0;
        s_in_10.m_bIsStatic = 0;
        s_in_10.m_pszReturnType = "void";
        s_in_10.m_pszArgTypes = "axisID, callback";
        s_in_10.m_nFlags = 0;
        s_in_10.m_pAdapter = (void*)&Adapter_DeregisterStickMovedCallback;
        Script_RegisterFunc(vm, &s_in_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_in_11;
        s_in_11.m_ParamVec.m_Size = 0;
        s_in_11.m_pszDescription = "Returns the TAPPED binding for a given key (like BUTTON_A)";
        s_in_11.m_pParamTypes = nullptr;
        s_in_11.m_pszScriptName = "GetKeyTappedBinding";
        s_in_11.m_nParamCount = 0;
        s_in_11.m_pszFunction = "Script_GetKeyTappedBinding";
        s_in_11.m_bIsStatic = 0;
        s_in_11.m_pszReturnType = nullptr;
        s_in_11.m_pszArgTypes = nullptr;
        s_in_11.m_nFlags = 0;
        s_in_11.m_nReturnType = 34;
        s_in_11.m_ParamVec.SetCount(1);
        s_in_11.m_ParamVec.AddToTail(5);
        s_in_11.m_pAdapter = (void*)&Adapter_GetKeyTappedBinding;
        Script_RegisterFunc(vm, &s_in_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_12;
        s_in_12.m_ParamVec.m_Size = 0;
        s_in_12.m_pszDescription = "Returns the HELD binding for a given key (like BUTTON_A)";
        s_in_12.m_pParamTypes = nullptr;
        s_in_12.m_pszScriptName = "GetKeyHeldBinding";
        s_in_12.m_nParamCount = 0;
        s_in_12.m_pszFunction = "Script_GetKeyHeldBinding";
        s_in_12.m_bIsStatic = 0;
        s_in_12.m_pszReturnType = nullptr;
        s_in_12.m_pszArgTypes = nullptr;
        s_in_12.m_nFlags = 0;
        s_in_12.m_nReturnType = 34;
        s_in_12.m_ParamVec.SetCount(1);
        s_in_12.m_ParamVec.AddToTail(5);
        s_in_12.m_pAdapter = (void*)&Adapter_GetKeyHeldBinding;
        Script_RegisterFunc(vm, &s_in_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_in_13;
        s_in_13.m_ParamVec.m_Size = 0;
        s_in_13.m_pszDescription = "Returns the keycode for given binding";
        s_in_13.m_pParamTypes = nullptr;
        s_in_13.m_pszScriptName = "GetKeyCodeForBinding";
        s_in_13.m_nParamCount = 0;
        s_in_13.m_pszFunction = "Script_GetKeyCodeForBinding";
        s_in_13.m_bIsStatic = 0;
        s_in_13.m_pszReturnType = nullptr;
        s_in_13.m_pszArgTypes = nullptr;
        s_in_13.m_nFlags = 0;
        s_in_13.m_nReturnType = 5;
        s_in_13.m_ParamVec.SetCount(1);
        s_in_13.m_ParamVec.AddToTail(34);
        s_in_13.m_pAdapter = (void*)&Adapter_GetKeyCodeForBinding;
        Script_RegisterFunc(vm, &s_in_13, 0, false, false);
    }
    if (vm == g_W12M_VM_14D4D9700)
    {
        {
            static ScriptFuncBinding s_in_14;
            s_in_14.m_pszDescription = "";
            s_in_14.m_pszScriptName = "RegisterConCommandTriggeredCallback";
            s_in_14.m_pszFunction = "RegisterConCommandTriggeredCallback";
            s_in_14.m_ParamVec.m_Size = 0;
            s_in_14.m_pParamTypes = ".sc";
            *(u64*)&s_in_14.m_nParamCount = 0;
            s_in_14.m_bIsStatic = 0;
            s_in_14.m_pszReturnType = "void";
            s_in_14.m_pszArgTypes = "commandName, callback";
            s_in_14.m_nFlags = 0;
            s_in_14.m_pAdapter = (void*)&Adapter_RegisterConCommandTriggeredCallback;
            Script_RegisterFunc(vm, &s_in_14, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_15;
            s_in_15.m_pszDescription = "";
            s_in_15.m_pszScriptName = "DeregisterConCommandTriggeredCallback";
            s_in_15.m_pszFunction = "DeregisterConCommandTriggeredCallback";
            s_in_15.m_ParamVec.m_Size = 0;
            s_in_15.m_pParamTypes = ".sc";
            *(u64*)&s_in_15.m_nParamCount = 0;
            s_in_15.m_bIsStatic = 0;
            s_in_15.m_pszReturnType = "void";
            s_in_15.m_pszArgTypes = "commandName, callback";
            s_in_15.m_nFlags = 0;
            s_in_15.m_pAdapter = (void*)&Adapter_DeregisterConCommandTriggeredCallback;
            Script_RegisterFunc(vm, &s_in_15, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_16;
            s_in_16.m_pszReturnType = "void";
            s_in_16.m_pszDescription = "Pushes an input context onto the stack to handle input events for hud elements. Only the context on the top of the stack will be used for input events.";
            s_in_16.m_b28 = 0;
            s_in_16.m_pszArgTypes = "HudInputContext context";
            s_in_16.m_nFlags = 0;
            s_in_16.m_pszScriptName = "HudInput_PushContext";
            s_in_16.m_pszFunction = "Script_HudInput_PushContext";
            s_in_16.m_pAdapter = (void*)&Adapter_HudInput_PushContext;
            Script_RegisterFunc(vm, &s_in_16, 0, true, false);
        }
        {
            static ScriptFuncBinding s_in_17;
            s_in_17.m_ParamVec.m_Size = 0;
            s_in_17.m_pszDescription = "Pops a context off the stack to handle input events for hud elements. Only the context on the top of the stack will be used for input events.";
            s_in_17.m_pParamTypes = nullptr;
            s_in_17.m_pszScriptName = "HudInput_PopContext";
            *(u64*)&s_in_17.m_nParamCount = 0;
            s_in_17.m_pszFunction = "Script_HudInput_PopContext";
            s_in_17.m_bIsStatic = 0;
            s_in_17.m_pszReturnType = nullptr;
            s_in_17.m_pszArgTypes = nullptr;
            s_in_17.m_nFlags = 0;
            s_in_17.m_pAdapter = (void*)&Adapter_HudInput_PopContext;
            Script_RegisterFunc(vm, &s_in_17, 0, false, false);
        }
    }
    SQVM* v = vm->m_hVM;
    PushObj(v, v->m_pSharedState->m_Consts);
    RegConst(v, "HIF_ALLOW_AUTOSPRINT_FORWARD", 1);
    RegConst(v, "HIF_BLOCK_WAYPOINT_FOCUS", 2);
    SQPopInline(v);
}
} // namespace ClientCommonInputReg
