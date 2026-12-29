// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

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
using namespace VideoScriptReg;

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
