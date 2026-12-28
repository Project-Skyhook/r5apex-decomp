// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10VideoReg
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
} // namespace W10VideoReg
using namespace W10VideoReg;

extern "C"
{
    void w10vd_vec_ensure(ParamVec* v, s32 count);
    void w10vd_vec_grow(ParamVec* v, s64 delta);
    void w10vd_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10vd_deduce_1407a20b0(ScriptFuncBinding* b);
    void w10vd_deduce_1407a22c0(ScriptFuncBinding* b);
    void w10vd_ad_1407b2490();
    void w10vd_ad_1407b24f0();
    void w10vd_ad_1407b2540();
    void w10vd_ad_1407b25b0();
    void w10vd_ad_1407b2620();
    void w10vd_ad_1407b2690();
    void w10vd_ad_1407b2700();
    void w10vd_ad_1407b2770();
    void w10vd_ad_1407b28b0();
}

static __forceinline void w10vd_add_param(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        w10vd_vec_grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x140752bc0 symbol=RegisterVideoScriptFunctions status=matched name=RegisterVideoScriptFunctions subsys=client_entities
extern "C" void RegisterVideoScriptFunctions(void* vm)
{
    {
        static ScriptFuncBinding s_w10vd_0;
        s_w10vd_0.m_pszDescription = "Play a video";
        s_w10vd_0.m_ParamVec.m_nSize = 0;
        s_w10vd_0.m_pszScriptName = "PlayVideo";
        s_w10vd_0.m_pszFunction = "Script_PlayVideo";
        s_w10vd_0.m_pParamTypes = nullptr;
        s_w10vd_0.m_nParamCount = 0;
        s_w10vd_0.m_bIsStatic = 0;
        s_w10vd_0.m_pszReturnType = nullptr;
        s_w10vd_0.m_pszArgTypes = nullptr;
        s_w10vd_0.m_nFlags = 0;
        w10vd_deduce_1407a20b0(&s_w10vd_0);
        s_w10vd_0.m_pAdapter = (void*)&w10vd_ad_1407b28b0;
        w10vd_reg_guts(vm, &s_w10vd_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_1;
        s_w10vd_1.m_ParamVec.m_nSize = 0;
        s_w10vd_1.m_pszDescription = "Plays a video at position using coordinates scaled relative to the base screen resolution";
        s_w10vd_1.m_pParamTypes = nullptr;
        s_w10vd_1.m_pszScriptName = "PlayVideoScaled";
        s_w10vd_1.m_pszFunction = "Script_PlayVideoScaled";
        s_w10vd_1.m_nParamCount = 0;
        s_w10vd_1.m_bIsStatic = 0;
        s_w10vd_1.m_pszReturnType = nullptr;
        s_w10vd_1.m_pszArgTypes = nullptr;
        s_w10vd_1.m_nFlags = 0;
        w10vd_deduce_1407a22c0(&s_w10vd_1);
        s_w10vd_1.m_pAdapter = (void*)&w10vd_ad_1407b2770;
        w10vd_reg_guts(vm, &s_w10vd_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_2;
        s_w10vd_2.m_ParamVec.m_nSize = 0;
        s_w10vd_2.m_pszDescription = "Pause all VGUI videos";
        s_w10vd_2.m_pParamTypes = nullptr;
        s_w10vd_2.m_pszScriptName = "PauseVideos";
        s_w10vd_2.m_nParamCount = 0;
        s_w10vd_2.m_nReturnType = 0;
        s_w10vd_2.m_pszFunction = "Script_PauseVideos";
        s_w10vd_2.m_bIsStatic = 0;
        s_w10vd_2.m_pszReturnType = nullptr;
        s_w10vd_2.m_pszArgTypes = nullptr;
        s_w10vd_2.m_nFlags = 0;
        s_w10vd_2.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_2.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_2.m_ParamVec, 0x5);
        s_w10vd_2.m_pAdapter = (void*)&w10vd_ad_1407b2700;
        w10vd_reg_guts(vm, &s_w10vd_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_3;
        s_w10vd_3.m_ParamVec.m_nSize = 0;
        s_w10vd_3.m_pszDescription = "Unpause all VGUI videos";
        s_w10vd_3.m_pParamTypes = nullptr;
        s_w10vd_3.m_pszScriptName = "UnpauseVideos";
        s_w10vd_3.m_nParamCount = 0;
        s_w10vd_3.m_nReturnType = 0;
        s_w10vd_3.m_pszFunction = "Script_UnpauseVideos";
        s_w10vd_3.m_bIsStatic = 0;
        s_w10vd_3.m_pszReturnType = nullptr;
        s_w10vd_3.m_pszArgTypes = nullptr;
        s_w10vd_3.m_nFlags = 0;
        s_w10vd_3.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_3.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_3.m_ParamVec, 0x5);
        s_w10vd_3.m_pAdapter = (void*)&w10vd_ad_1407b2690;
        w10vd_reg_guts(vm, &s_w10vd_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_4;
        s_w10vd_4.m_ParamVec.m_nSize = 0;
        s_w10vd_4.m_pszDescription = "Hide all VGUI videos";
        s_w10vd_4.m_pParamTypes = nullptr;
        s_w10vd_4.m_pszScriptName = "HideVideos";
        s_w10vd_4.m_nParamCount = 0;
        s_w10vd_4.m_nReturnType = 0;
        s_w10vd_4.m_pszFunction = "Script_HideVideos";
        s_w10vd_4.m_bIsStatic = 0;
        s_w10vd_4.m_pszReturnType = nullptr;
        s_w10vd_4.m_pszArgTypes = nullptr;
        s_w10vd_4.m_nFlags = 0;
        s_w10vd_4.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_4.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_4.m_ParamVec, 0x5);
        s_w10vd_4.m_pAdapter = (void*)&w10vd_ad_1407b2620;
        w10vd_reg_guts(vm, &s_w10vd_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_5;
        s_w10vd_5.m_ParamVec.m_nSize = 0;
        s_w10vd_5.m_pszDescription = "Unhide all VGUI videos";
        s_w10vd_5.m_pParamTypes = nullptr;
        s_w10vd_5.m_pszScriptName = "ShowVideos";
        s_w10vd_5.m_nParamCount = 0;
        s_w10vd_5.m_nReturnType = 0;
        s_w10vd_5.m_pszFunction = "Script_ShowVideos";
        s_w10vd_5.m_bIsStatic = 0;
        s_w10vd_5.m_pszReturnType = nullptr;
        s_w10vd_5.m_pszArgTypes = nullptr;
        s_w10vd_5.m_nFlags = 0;
        s_w10vd_5.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_5.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_5.m_ParamVec, 0x5);
        s_w10vd_5.m_pAdapter = (void*)&w10vd_ad_1407b25b0;
        w10vd_reg_guts(vm, &s_w10vd_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_6;
        s_w10vd_6.m_ParamVec.m_nSize = 0;
        s_w10vd_6.m_pszDescription = "Stop video currently playing";
        s_w10vd_6.m_pParamTypes = nullptr;
        s_w10vd_6.m_pszScriptName = "StopVideos";
        s_w10vd_6.m_nParamCount = 0;
        s_w10vd_6.m_nReturnType = 0;
        s_w10vd_6.m_pszFunction = "Script_StopVideos";
        s_w10vd_6.m_bIsStatic = 0;
        s_w10vd_6.m_pszReturnType = nullptr;
        s_w10vd_6.m_pszArgTypes = nullptr;
        s_w10vd_6.m_nFlags = 0;
        s_w10vd_6.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_6.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_6.m_ParamVec, 0x5);
        s_w10vd_6.m_pAdapter = (void*)&w10vd_ad_1407b2540;
        w10vd_reg_guts(vm, &s_w10vd_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_7;
        s_w10vd_7.m_ParamVec.m_nSize = 0;
        s_w10vd_7.m_pszDescription = "Returns true if there is a video currently playing";
        s_w10vd_7.m_pParamTypes = nullptr;
        s_w10vd_7.m_pszScriptName = "IsAnyVideoVisible";
        s_w10vd_7.m_nParamCount = 0;
        s_w10vd_7.m_pszFunction = "Script_IsAnyVideoVisible";
        s_w10vd_7.m_bIsStatic = 0;
        s_w10vd_7.m_pAdapter = (void*)&w10vd_ad_1407b24f0;
        s_w10vd_7.m_pszReturnType = nullptr;
        s_w10vd_7.m_pszArgTypes = nullptr;
        s_w10vd_7.m_nFlags = 0;
        s_w10vd_7.m_nReturnType = 6;
        w10vd_reg_guts(vm, &s_w10vd_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10vd_8;
        s_w10vd_8.m_ParamVec.m_nSize = 0;
        s_w10vd_8.m_pszDescription = "Returns true if there is a video currently playing with the given filename";
        s_w10vd_8.m_pParamTypes = nullptr;
        s_w10vd_8.m_pszScriptName = "IsPlayingVideo";
        s_w10vd_8.m_nParamCount = 0;
        s_w10vd_8.m_pszFunction = "Script_IsPlayingVideo";
        s_w10vd_8.m_bIsStatic = 0;
        s_w10vd_8.m_pszReturnType = nullptr;
        s_w10vd_8.m_pszArgTypes = nullptr;
        s_w10vd_8.m_nFlags = 0;
        s_w10vd_8.m_nReturnType = 6;
        s_w10vd_8.m_ParamVec.m_nCountAndGrow = 1;
        w10vd_vec_ensure(&s_w10vd_8.m_ParamVec, 1);
        w10vd_add_param(s_w10vd_8.m_ParamVec, 0x22);
        s_w10vd_8.m_pAdapter = (void*)&w10vd_ad_1407b2490;
        w10vd_reg_guts(vm, &s_w10vd_8, 0, false, false);
    }
}
