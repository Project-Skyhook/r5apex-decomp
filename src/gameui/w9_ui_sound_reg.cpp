// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// RegisterUISoundFunctions script function registrations
// ---------------------------------------------------------------------------

namespace UISoundScriptReg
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

} // namespace UISoundScriptReg

using namespace UISoundScriptReg;

extern "C"
{
    extern void* g_pUIScriptVM;
    void ScriptParamVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptParamVec_Grow(ParamVec* v, s64 delta);
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409b61e0();
    void ScriptAdapter_1409b6530();
    void ScriptAdapter_1409b6690();
    void ScriptAdapter_1409b67c0();
    void ScriptAdapter_1409b6800();
    void ScriptAdapter_1409b68f0();
    void ScriptAdapter_1409b6a20();
    void ScriptAdapter_1409b6c10();
}

static __forceinline void ScriptParamVec_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptParamVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x1409a9420 symbol=RegisterUISoundFunctions status=cleaned name=RegisterUISoundFunctions subsys=hud_and_rui
extern "C" void RegisterUISoundFunctions()
{
    void* vm = g_pUIScriptVM;
    {
        static ScriptFuncBinding s_b_0;
        s_b_0.m_nReturnType = 1;
        s_b_0.m_ParamVec.m_nSize = 0;
        s_b_0.m_pszDescription = "Returns the duration of the given sound.";
        s_b_0.m_pParamTypes = nullptr;
        s_b_0.m_pszScriptName = "GetSoundDuration";
        s_b_0.m_nParamCount = 0;
        s_b_0.m_pszFunction = "ScriptGetSoundDuration";
        s_b_0.m_bIsStatic = 0;
        s_b_0.m_pszReturnType = nullptr;
        s_b_0.m_pszArgTypes = nullptr;
        s_b_0.m_nFlags = 0;
        s_b_0.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_b_0.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_b_0.m_ParamVec, 0x22);
        s_b_0.m_pAdapter = (void*)&ScriptAdapter_1409b6c10;
        ScriptVM_RegisterBinding(vm, &s_b_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_b_1;
        s_b_1.m_b28 = 0;
        s_b_1.m_pszDescription = "Plays given sound on this client, centered on listener. Returns a handle object which will signal OnSoundFinished.";
        s_b_1.m_pszReturnType = "var";
        s_b_1.m_pszScriptName = "EmitUISound";
        s_b_1.m_pszArgTypes = "string soundName";
        s_b_1.m_pszFunction = "ScriptSound_EmitUISound";
        s_b_1.m_nFlags = 0;
        s_b_1.m_pAdapter = (void*)&ScriptAdapter_1409b6530;
        ScriptVM_RegisterBinding(vm, &s_b_1, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_2;
        s_b_2.m_pszArgTypes = "string soundName";
        s_b_2.m_pszDescription = "Stops any sound played on the listener for this client with the given name.";
        s_b_2.m_pszReturnType = "void";
        s_b_2.m_pszScriptName = "StopUISoundByName";
        s_b_2.m_pszFunction = "ScriptSound_StopUISoundByName";
        s_b_2.m_b28 = 0;
        s_b_2.m_pAdapter = (void*)&ScriptAdapter_1409b6690;
        s_b_2.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_b_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_3;
        s_b_3.m_pszReturnType = "void";
        s_b_3.m_pszDescription = "Stops any sound played on the listener for this client with the given name. (transition to StopUISoundByName)";
        s_b_3.m_pszArgTypes = "string soundName";
        s_b_3.m_pszScriptName = "StopUISound";
        s_b_3.m_pszFunction = "ScriptSound_StopUISoundByName";
        s_b_3.m_b28 = 0;
        s_b_3.m_pAdapter = (void*)&ScriptAdapter_1409b6690;
        s_b_3.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_b_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_4;
        s_b_4.m_pszReturnType = "var";
        s_b_4.m_pszDescription = "Plays given sound on this client, centered on listener. Stops last sound played with PlayUIMusic first.Does nothing if the last call to PlayUIMusic was with the same sound name and it is still playing.";
        s_b_4.m_pszArgTypes = "string soundName";
        s_b_4.m_pszScriptName = "PlayUIMusic";
        s_b_4.m_b28 = 0;
        s_b_4.m_pszFunction = "ScriptSound_PlayUIMusic";
        s_b_4.m_nFlags = 0;
        s_b_4.m_pAdapter = (void*)&ScriptAdapter_1409b67c0;
        ScriptVM_RegisterBinding(vm, &s_b_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_5;
        s_b_5.m_pszReturnType = "var";
        s_b_5.m_pszDescription = "Stops last sound played with PlayUIMusic.";
        s_b_5.m_b28 = 0;
        s_b_5.m_pszArgTypes = "";
        s_b_5.m_nFlags = 0;
        s_b_5.m_pszScriptName = "StopUIMusic";
        s_b_5.m_pszFunction = "ScriptSound_StopUIMusic";
        s_b_5.m_pAdapter = (void*)&ScriptAdapter_1409b6800;
        ScriptVM_RegisterBinding(vm, &s_b_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_6;
        s_b_6.m_pszReturnType = "void";
        s_b_6.m_pszDescription = "Pauses any sound played on the listener for this client with the given name.";
        s_b_6.m_pszArgTypes = "string soundName";
        s_b_6.m_pszScriptName = "PauseUISoundByName";
        s_b_6.m_b28 = 0;
        s_b_6.m_pszFunction = "ScriptSound_PauseUISoundByName";
        s_b_6.m_nFlags = 0;
        s_b_6.m_pAdapter = (void*)&ScriptAdapter_1409b68f0;
        ScriptVM_RegisterBinding(vm, &s_b_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_7;
        s_b_7.m_pszReturnType = "void";
        s_b_7.m_pszDescription = "Resumes any paused sound played on the listener for this client with the given name.";
        s_b_7.m_pszArgTypes = "string soundName";
        s_b_7.m_pszScriptName = "ResumeUISoundByName";
        s_b_7.m_b28 = 0;
        s_b_7.m_pszFunction = "ScriptSound_ResumeUISoundByName";
        s_b_7.m_nFlags = 0;
        s_b_7.m_pAdapter = (void*)&ScriptAdapter_1409b6a20;
        ScriptVM_RegisterBinding(vm, &s_b_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_8;
        s_b_8.m_b28 = 0;
        s_b_8.m_pszDescription = "Returns true if the sound associated with the given signal handle is still playing.";
        s_b_8.m_nFlags = 0;
        s_b_8.m_pszReturnType = "bool";
        s_b_8.m_pszArgTypes = "var soundSignalingHandle";
        s_b_8.m_pszScriptName = "IsUISoundStillPlaying";
        s_b_8.m_pszFunction = "ScriptSound_IsSoundStillPlaying";
        s_b_8.m_pAdapter = (void*)&ScriptAdapter_1409b61e0;
        ScriptVM_RegisterBinding(vm, &s_b_8, 0, true, false);
    }
}
