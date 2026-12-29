// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Client sound script function registrations
// ---------------------------------------------------------------------------

namespace ClientSoundScriptReg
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

} // namespace ClientSoundScriptReg

using namespace ClientSoundScriptReg;

extern "C"
{
    extern void* g_pClientScriptVM;
    void ScriptParamVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptParamVec_Grow(ParamVec* v, s64 delta);
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409b5120();
    void ScriptAdapter_1409b54d0();
    void ScriptAdapter_1409b5700();
    void ScriptAdapter_1409b5740();
    void ScriptAdapter_1409b58e0();
    void ScriptAdapter_1409b5a80();
    void ScriptAdapter_1409b5c20();
    void ScriptAdapter_1409b5c60();
    void ScriptAdapter_1409b5f00();
    void ScriptAdapter_1409b61a0();
    void ScriptAdapter_1409b61e0();
    void ScriptAdapter_1409b6290();
    void ScriptAdapter_1409b6380();
    void ScriptAdapter_1409b6470();
    void ScriptAdapter_1409b6b60();
    void ScriptAdapter_1409b6c10();
    void ScriptAdapter_1409b6d60();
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

// @decomp va=0x1409a83a0 symbol=RegisterClientSoundFunctions status=cleaned name=RegisterClientSoundFunctions subsys=hud_and_rui
extern "C" void RegisterClientSoundFunctions()
{
    void* vm = g_pClientScriptVM;
    {
        static ScriptFuncBinding s_snd_0;
        s_snd_0.m_nReturnType = 6;
        s_snd_0.m_ParamVec.m_nSize = 0;
        s_snd_0.m_pszDescription = "Returns whether the given alias exists.";
        s_snd_0.m_pParamTypes = nullptr;
        s_snd_0.m_pszScriptName = "DoesAliasExist";
        s_snd_0.m_nParamCount = 0;
        s_snd_0.m_pszFunction = "ScriptDoesAliasExist_Client";
        s_snd_0.m_bIsStatic = 0;
        s_snd_0.m_pszReturnType = nullptr;
        s_snd_0.m_pszArgTypes = nullptr;
        s_snd_0.m_nFlags = 0;
        s_snd_0.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_snd_0.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_snd_0.m_ParamVec, 0x22);
        s_snd_0.m_pAdapter = (void*)&ScriptAdapter_1409b6d60;
        ScriptVM_RegisterBinding(vm, &s_snd_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_snd_1;
        s_snd_1.m_ParamVec.m_nSize = 0;
        s_snd_1.m_pszDescription = "Returns the duration of the given sound.";
        s_snd_1.m_pParamTypes = nullptr;
        s_snd_1.m_pszScriptName = "GetSoundDuration";
        s_snd_1.m_nParamCount = 0;
        s_snd_1.m_pszFunction = "ScriptGetSoundDuration";
        s_snd_1.m_bIsStatic = 0;
        s_snd_1.m_pszReturnType = nullptr;
        s_snd_1.m_pszArgTypes = nullptr;
        s_snd_1.m_nFlags = 0;
        s_snd_1.m_nReturnType = 1;
        s_snd_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_snd_1.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_snd_1.m_ParamVec, 0x22);
        s_snd_1.m_pAdapter = (void*)&ScriptAdapter_1409b6c10;
        ScriptVM_RegisterBinding(vm, &s_snd_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_snd_2;
        s_snd_2.m_ParamVec.m_nSize = 0;
        s_snd_2.m_pszDescription = "Given a sound meter index, gets filtered RMS amplitude of the sound coming from the attached bus.";
        s_snd_2.m_pParamTypes = nullptr;
        s_snd_2.m_pszScriptName = "QuerySoundMeter";
        s_snd_2.m_nParamCount = 0;
        s_snd_2.m_pszFunction = "ScriptSound_QuerySoundMeter";
        s_snd_2.m_bIsStatic = 0;
        s_snd_2.m_pszReturnType = nullptr;
        s_snd_2.m_pszArgTypes = nullptr;
        s_snd_2.m_nFlags = 0;
        s_snd_2.m_nReturnType = 1;
        s_snd_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_snd_2.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_snd_2.m_ParamVec, 0x5);
        s_snd_2.m_pAdapter = (void*)&ScriptAdapter_1409b6b60;
        ScriptVM_RegisterBinding(vm, &s_snd_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_snd_3;
        s_snd_3.m_b28 = 0;
        s_snd_3.m_pszDescription = "Plays given sound on given entity on this client. Returns an object which will signal OnSoundFinished.";
        s_snd_3.m_pszReturnType = "var";
        s_snd_3.m_pszScriptName = "EmitSoundOnEntity";
        s_snd_3.m_pszArgTypes = "entity ent, string soundName";
        s_snd_3.m_pszFunction = "ScriptSound_EmitSoundOnEntity";
        s_snd_3.m_nFlags = 0;
        s_snd_3.m_pAdapter = (void*)&ScriptAdapter_1409b5120;
        ScriptVM_RegisterBinding(vm, &s_snd_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_4;
        s_snd_4.m_pszReturnType = "var";
        s_snd_4.m_pszDescription = "Plays given sound on given entity on this client, delayed (negative timeOffset) or seeked (positive timeOffset.) Returns a handle object which will signal OnSoundFinished.";
        s_snd_4.m_pszFunction = "ScriptSound_EmitSoundOnEntityWithTimeOffset<false>";
        s_snd_4.m_pszArgTypes = "entity ent, string soundName, float timeOffset";
        s_snd_4.m_b28 = 0;
        s_snd_4.m_pszScriptName = "EmitSoundOnEntityWithTimeOffset";
        s_snd_4.m_pAdapter = (void*)&ScriptAdapter_1409b54d0;
        s_snd_4.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_5;
        s_snd_5.m_pszReturnType = "var";
        s_snd_5.m_pszDescription = "Plays given sound on given entity on this client, seeked. Returns a handle object which will signal OnSoundFinished.";
        s_snd_5.m_pszFunction = "ScriptSound_EmitSoundOnEntityWithTimeOffset<false>";
        s_snd_5.m_pszArgTypes = "entity ent, string soundName, float seekTime";
        s_snd_5.m_b28 = 0;
        s_snd_5.m_pszScriptName = "EmitSoundOnEntityWithSeek";
        s_snd_5.m_pAdapter = (void*)&ScriptAdapter_1409b54d0;
        s_snd_5.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_6;
        s_snd_6.m_pszReturnType = "var";
        s_snd_6.m_pszDescription = "Plays given sound on given entity on this client, delayed. Returns a handle object which will signal OnSoundFinished.";
        s_snd_6.m_b28 = 0;
        s_snd_6.m_pszArgTypes = "entity ent, string soundName, float delayTime";
        s_snd_6.m_nFlags = 0;
        s_snd_6.m_pszScriptName = "EmitSoundOnEntityAfterDelay";
        s_snd_6.m_pszFunction = "ScriptSound_EmitSoundOnEntityWithTimeOffset<true>";
        s_snd_6.m_pAdapter = (void*)&ScriptAdapter_1409b5700;
        ScriptVM_RegisterBinding(vm, &s_snd_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_7;
        s_snd_7.m_pszArgTypes = "entity ent, string soundName";
        s_snd_7.m_pszDescription = "Stops any sound on given entity on this client with the given name.";
        s_snd_7.m_pszReturnType = "void";
        s_snd_7.m_pszScriptName = "StopSoundOnEntityByName";
        s_snd_7.m_pszFunction = "ScriptSound_StopSoundOnEntityByName";
        s_snd_7.m_b28 = 0;
        s_snd_7.m_pAdapter = (void*)&ScriptAdapter_1409b5740;
        s_snd_7.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_8;
        s_snd_8.m_pszReturnType = "void";
        s_snd_8.m_pszDescription = "Stops any sound on given entity on this client with the given name. (transition to StopSoundOnEntityByName)";
        s_snd_8.m_pszArgTypes = "entity ent, string soundName";
        s_snd_8.m_pszScriptName = "StopSoundOnEntity";
        s_snd_8.m_pszFunction = "ScriptSound_StopSoundOnEntityByName";
        s_snd_8.m_b28 = 0;
        s_snd_8.m_pAdapter = (void*)&ScriptAdapter_1409b5740;
        s_snd_8.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_9;
        s_snd_9.m_pszReturnType = "void";
        s_snd_9.m_pszDescription = "Pauses any sound on given entity on this client with the given name.";
        s_snd_9.m_pszArgTypes = "entity ent, string soundName";
        s_snd_9.m_pszScriptName = "PauseSoundOnEntity";
        s_snd_9.m_b28 = 0;
        s_snd_9.m_pszFunction = "ScriptSound_PauseSoundOnEntityByName";
        s_snd_9.m_nFlags = 0;
        s_snd_9.m_pAdapter = (void*)&ScriptAdapter_1409b58e0;
        ScriptVM_RegisterBinding(vm, &s_snd_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_10;
        s_snd_10.m_pszReturnType = "void";
        s_snd_10.m_pszDescription = "Resumes (unpauses) any sound on given entity on this client with the given name.";
        s_snd_10.m_pszArgTypes = "entity ent, string soundName";
        s_snd_10.m_pszScriptName = "ResumeSoundOnEntity";
        s_snd_10.m_b28 = 0;
        s_snd_10.m_pszFunction = "ScriptSound_ResumeSoundOnEntityByName";
        s_snd_10.m_nFlags = 0;
        s_snd_10.m_pAdapter = (void*)&ScriptAdapter_1409b5a80;
        ScriptVM_RegisterBinding(vm, &s_snd_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_11;
        s_snd_11.m_pszReturnType = "void";
        s_snd_11.m_pszDescription = "Fades out any sound on given entity on this client with the given name.";
        s_snd_11.m_pszArgTypes = "entity ent, string soundName, float fadeTime";
        s_snd_11.m_pszScriptName = "FadeOutSoundOnEntityByName";
        s_snd_11.m_pszFunction = "ScriptSound_FadeOutSoundOnEntityByName";
        s_snd_11.m_b28 = 0;
        s_snd_11.m_pAdapter = (void*)&ScriptAdapter_1409b5c20;
        s_snd_11.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_11, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_12;
        s_snd_12.m_pszReturnType = "void";
        s_snd_12.m_pszDescription = "Fades out any sound on given entity on this client with the given name (transition to FadeOutSoundOnEntityByName).";
        s_snd_12.m_pszArgTypes = "entity ent, string soundName, float fadeTime";
        s_snd_12.m_pszScriptName = "FadeOutSoundOnEntity";
        s_snd_12.m_pszFunction = "ScriptSound_FadeOutSoundOnEntityByName";
        s_snd_12.m_b28 = 0;
        s_snd_12.m_pAdapter = (void*)&ScriptAdapter_1409b5c20;
        s_snd_12.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_12, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_13;
        s_snd_13.m_pszReturnType = "var";
        s_snd_13.m_pszDescription = "Plays given sound at given position on this client (Associated with given team). Returns an object which will signal OnSoundFinished.";
        s_snd_13.m_b28 = 0;
        s_snd_13.m_pszArgTypes = "int teamNumber, vector position, string soundName";
        s_snd_13.m_nFlags = 0;
        s_snd_13.m_pszScriptName = "EmitSoundAtPosition";
        s_snd_13.m_pszFunction = "ScriptSound_EmitSoundAtPosition";
        s_snd_13.m_pAdapter = (void*)&ScriptAdapter_1409b5c60;
        ScriptVM_RegisterBinding(vm, &s_snd_13, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_14;
        s_snd_14.m_pszReturnType = "var";
        s_snd_14.m_pszDescription = "Plays given sound at given position on this client (Associated with given team,) delayed (negative timeOffset) or seeked (positive timeOffset.) Returns a handle object which will signal OnSoundFinished.";
        s_snd_14.m_pszFunction = "ScriptSound_EmitSoundAtPositionWithTimeOffset<false>";
        s_snd_14.m_pszArgTypes = "int teamNumber, vector position, string soundName, float timeOffset";
        s_snd_14.m_b28 = 0;
        s_snd_14.m_pszScriptName = "EmitSoundAtPositionWithTimeOffset";
        s_snd_14.m_pAdapter = (void*)&ScriptAdapter_1409b5f00;
        s_snd_14.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_14, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_15;
        s_snd_15.m_pszReturnType = "var";
        s_snd_15.m_pszDescription = "Plays given sound at given position on this client (Associated with given team,) seeked. Returns an object which will signal OnSoundFinished.";
        s_snd_15.m_pszFunction = "ScriptSound_EmitSoundAtPositionWithTimeOffset<false>";
        s_snd_15.m_pszArgTypes = "int teamNumber, vector position, string soundName, float seekTime";
        s_snd_15.m_b28 = 0;
        s_snd_15.m_pszScriptName = "EmitSoundAtPositionWithSeek";
        s_snd_15.m_pAdapter = (void*)&ScriptAdapter_1409b5f00;
        s_snd_15.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_snd_15, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_16;
        s_snd_16.m_pszReturnType = "var";
        s_snd_16.m_pszDescription = "Plays given sound at given position on this client (Associated with given team,) delayed. Returns an object which will signal OnSoundFinished.";
        s_snd_16.m_b28 = 0;
        s_snd_16.m_pszArgTypes = "int teamNumber, vector position, string soundName, float delayTime";
        s_snd_16.m_nFlags = 0;
        s_snd_16.m_pszScriptName = "EmitSoundAtPositionAfterDelay";
        s_snd_16.m_pszFunction = "ScriptSound_EmitSoundAtPositionWithTimeOffset<true>";
        s_snd_16.m_pAdapter = (void*)&ScriptAdapter_1409b61a0;
        ScriptVM_RegisterBinding(vm, &s_snd_16, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_17;
        s_snd_17.m_b28 = 0;
        s_snd_17.m_pszDescription = "Returns true if the sound associated with the given signal handle is still playing.";
        s_snd_17.m_nFlags = 0;
        s_snd_17.m_pszReturnType = "bool";
        s_snd_17.m_pszArgTypes = "var soundSignalingHandle";
        s_snd_17.m_pszScriptName = "IsSoundStillPlaying";
        s_snd_17.m_pszFunction = "ScriptSound_IsSoundStillPlaying";
        s_snd_17.m_pAdapter = (void*)&ScriptAdapter_1409b61e0;
        ScriptVM_RegisterBinding(vm, &s_snd_17, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_18;
        s_snd_18.m_pszReturnType = "void";
        s_snd_18.m_pszDescription = "Stops the playing sound (if any) associated with the given signaling object.";
        s_snd_18.m_pszArgTypes = "var activeSoundHandle";
        s_snd_18.m_pszScriptName = "StopSound";
        s_snd_18.m_b28 = 0;
        s_snd_18.m_pszFunction = "ScriptSound_StopSound";
        s_snd_18.m_nFlags = 0;
        s_snd_18.m_pAdapter = (void*)&ScriptAdapter_1409b6290;
        ScriptVM_RegisterBinding(vm, &s_snd_18, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_19;
        s_snd_19.m_pszReturnType = "void";
        s_snd_19.m_pszDescription = "Stops the playing sound (if any) associated with the given signaling object using STOPNOW, which ignores fade out.";
        s_snd_19.m_pszArgTypes = "var activeSoundHandle";
        s_snd_19.m_pszScriptName = "StopSoundImmediately";
        s_snd_19.m_b28 = 0;
        s_snd_19.m_pszFunction = "ScriptSound_StopSoundImmediately";
        s_snd_19.m_nFlags = 0;
        s_snd_19.m_pAdapter = (void*)&ScriptAdapter_1409b6380;
        ScriptVM_RegisterBinding(vm, &s_snd_19, 0, true, false);
    }
    {
        static ScriptFuncBinding s_snd_20;
        s_snd_20.m_pszReturnType = "void";
        s_snd_20.m_pszDescription = "Tags the playing sound to not stop when we do a kill replay transition. Call on handle returned by EmitSound...()";
        s_snd_20.m_pszArgTypes = "var activeSoundHandle";
        s_snd_20.m_pszScriptName = "SetPlayThroughKillReplay";
        s_snd_20.m_b28 = 0;
        s_snd_20.m_pszFunction = "ScriptSound_SetPlayThroughKillReplay";
        s_snd_20.m_nFlags = 0;
        s_snd_20.m_pAdapter = (void*)&ScriptAdapter_1409b6470;
        ScriptVM_RegisterBinding(vm, &s_snd_20, 0, true, false);
    }
}
