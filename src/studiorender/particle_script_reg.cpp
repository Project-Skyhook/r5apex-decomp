// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier1/utl_int_memory.h"
#include "tier0/platform.h"

namespace W10ParticleReg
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

extern "C" void w10pr_paramvec_init(void* v, s32 a2, s32 a3);
struct ParamVecCtor
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
    FORCEINLINE ParamVecCtor()
    {
        w10pr_paramvec_init(this, 0, 0);
        m_nSize = 0;
    }
    ~ParamVecCtor();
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

struct ScriptFuncBindingCtor
{
    const char*  m_pszScriptName;  // +0x00
    const char*  m_pszFunction;    // +0x08
    const char*  m_pszDescription; // +0x10
    const char*  m_pszReturnType;  // +0x18
    const char*  m_pszArgTypes;    // +0x20
    u8           m_b28;            // +0x28
    u8           m_bIsStatic;      // +0x29
    u8           pad_2a[2];
    s32          m_nFlags;         // +0x2c
    const char*  m_pParamTypes;    // +0x30
    s32          m_nParamCount;    // +0x38
    s32          m_nReturnType;    // +0x3c
    ParamVecCtor m_ParamVec;       // +0x40
    void*        m_pAdapter;       // +0x60
    FORCEINLINE ScriptFuncBindingCtor()
    {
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
    ~ScriptFuncBindingCtor();
};

struct CSquirrelVM
{
    void* m_pad00;
    void* m_hVM;
};

} // namespace W10ParticleReg
using namespace W10ParticleReg;

extern "C"
{
    void w10pr_reg_guts(CSquirrelVM* vm, void* b, s32 a3, bool a4, bool a5);
    void w10pr_reg_fx_enums(void* hvm);
    void w10pr_special_init_140842d50(void* b);
    void w10pr_ad_140848ae0();
    void w10pr_ad_140848b60();
    void w10pr_ad_140848bf0();
    void w10pr_ad_140848cd0();
    void w10pr_ad_140848d50();
    void w10pr_ad_140848de0();
    void w10pr_ad_140848e60();
    void w10pr_ad_140848ee0();
    void w10pr_ad_140848f30();
    void w10pr_ad_140848f80();
    void w10pr_ad_140849020();
    void w10pr_ad_140849090();
    void w10pr_ad_140849100();
    void w10pr_ad_140849150();
    void w10pr_ad_1408491d0();
    void w10pr_ad_140849270();
    void w10pr_ad_1408492d0();
    void w10pr_ad_140849350();
    void w10pr_ad_1408493b0();
    void w10pr_ad_140849410();
    void w10pr_ad_140849470();
    void w10pr_ad_1408494e0();
    void w10pr_ad_140849540();
    void w10pr_ad_1408495a0();
    void w10pr_ad_140849610();
    void w10pr_ad_140849680();
    void w10pr_ad_1408496e0();
    void w10pr_ad_140849810();
    void w10pr_ad_140849920();
    void w10pr_ad_1408499b0();
    void w10pr_ad_140849a60();
    void w10pr_ad_140849b00();
    void w10pr_ad_140849be0();
}

template<typename Vec>
static __forceinline void w10pr_add_param(Vec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        UtlMem4_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// Registers client particle system script functions (PrecacheParticleSystem, StartParticleEffect*, etc.)
// and invokes RegisterFXAttachEnums (w10pr_reg_fx_enums) to populate FX_PATTACH_* constants.
// @decomp va=0x1407fdbc0 symbol=RegisterParticleScriptFunctions status=cleaned name=RegisterParticleScriptFunctions subsys=animation
extern "C" void RegisterParticleScriptFunctions(CSquirrelVM* vm)
{
    {
        static ScriptFuncBinding s_pr_0;
        s_pr_0.m_nReturnType = 5;
        s_pr_0.m_ParamVec.m_nSize = 0;
        s_pr_0.m_pszDescription = "Precache an effect and returns the particleSystemIndex associated with it.";
        s_pr_0.m_pParamTypes = nullptr;
        s_pr_0.m_pszScriptName = "PrecacheParticleSystem";
        s_pr_0.m_nParamCount = 0;
        s_pr_0.m_pszFunction = "Client_Script_PrecacheParticleSystem";
        s_pr_0.m_bIsStatic = 0;
        s_pr_0.m_pszReturnType = "int";
        s_pr_0.m_pszArgTypes = "asset";
        s_pr_0.m_nFlags = 0;
        s_pr_0.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_0.m_ParamVec, 1);
        w10pr_add_param(s_pr_0.m_ParamVec, 34);
        s_pr_0.m_pAdapter = (void*)&w10pr_ad_140849be0;
        w10pr_reg_guts(vm, &s_pr_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_1;
        s_pr_1.m_ParamVec.m_nSize = 0;
        s_pr_1.m_pszDescription = "Returns an associated particleSystemIndex, or 0 if none exists.";
        s_pr_1.m_pParamTypes = nullptr;
        s_pr_1.m_pszScriptName = "GetParticleSystemIndex";
        s_pr_1.m_nParamCount = 0;
        s_pr_1.m_pszFunction = "Client_Script_GetParticleSystemIndex";
        s_pr_1.m_bIsStatic = 0;
        s_pr_1.m_pszReturnType = "int";
        s_pr_1.m_pszArgTypes = "asset";
        s_pr_1.m_nFlags = 0;
        s_pr_1.m_nReturnType = 5;
        s_pr_1.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_1.m_ParamVec, 1);
        w10pr_add_param(s_pr_1.m_ParamVec, 34);
        s_pr_1.m_pAdapter = (void*)&w10pr_ad_140849b00;
        w10pr_reg_guts(vm, &s_pr_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_2;
        s_pr_2.m_ParamVec.m_nSize = 0;
        s_pr_2.m_pszDescription = "For development/debugging. Given ( particleSystemIndex ), returns the name of the given particle system, or an empty string if none exists.";
        s_pr_2.m_pParamTypes = nullptr;
        s_pr_2.m_pszScriptName = "GetParticleSystemName";
        s_pr_2.m_nParamCount = 0;
        s_pr_2.m_pszFunction = "Client_Script_GetParticleSystemName";
        s_pr_2.m_bIsStatic = 0;
        s_pr_2.m_pszReturnType = "asset";
        s_pr_2.m_pszArgTypes = "int";
        s_pr_2.m_nFlags = 0;
        s_pr_2.m_nReturnType = 34;
        s_pr_2.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_2.m_ParamVec, 1);
        w10pr_add_param(s_pr_2.m_ParamVec, 5);
        s_pr_2.m_pAdapter = (void*)&w10pr_ad_140849a60;
        w10pr_reg_guts(vm, &s_pr_2, 0, false, false);
    }
    w10pr_reg_fx_enums(vm->m_hVM);
    {
        static ScriptFuncBinding s_pr_3;
        s_pr_3.m_ParamVec.m_nSize = 0;
        s_pr_3.m_pszDescription = "Given ( particleSystemIndex, origin, angles ), creates a new effect in the world at the given position/orientation, and returns a handle to it.";
        s_pr_3.m_pParamTypes = nullptr;
        s_pr_3.m_pszScriptName = "StartParticleEffectInWorldWithHandle";
        s_pr_3.m_nParamCount = 0;
        s_pr_3.m_pszFunction = "Script_StartParticleEffectInWorldWithHandle";
        s_pr_3.m_bIsStatic = 0;
        s_pr_3.m_pszReturnType = nullptr;
        s_pr_3.m_pszArgTypes = nullptr;
        s_pr_3.m_nFlags = 0;
        s_pr_3.m_nReturnType = 5;
        s_pr_3.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_3.m_ParamVec, 3);
        w10pr_add_param(s_pr_3.m_ParamVec, 5);
        w10pr_add_param(s_pr_3.m_ParamVec, 3);
        w10pr_add_param(s_pr_3.m_ParamVec, 3);
        s_pr_3.m_pAdapter = (void*)&w10pr_ad_1408499b0;
        w10pr_reg_guts(vm, &s_pr_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_4;
        s_pr_4.m_ParamVec.m_nSize = 0;
        s_pr_4.m_pszDescription = "Given ( particleSystemIndex, origin, angles ), creates a new effect in the world at the given position/orientation, and don't return a handle.  This allows effects to merge reducing cost...also doesn't waste handles.";
        s_pr_4.m_pParamTypes = nullptr;
        s_pr_4.m_pszScriptName = "StartParticleEffectInWorld";
        s_pr_4.m_nParamCount = 0;
        s_pr_4.m_nReturnType = 0;
        s_pr_4.m_pszFunction = "Script_StartParticleEffectInWorld";
        s_pr_4.m_bIsStatic = 0;
        s_pr_4.m_pszReturnType = nullptr;
        s_pr_4.m_pszArgTypes = nullptr;
        s_pr_4.m_nFlags = 0;
        s_pr_4.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_4.m_ParamVec, 3);
        w10pr_add_param(s_pr_4.m_ParamVec, 5);
        w10pr_add_param(s_pr_4.m_ParamVec, 3);
        w10pr_add_param(s_pr_4.m_ParamVec, 3);
        s_pr_4.m_pAdapter = (void*)&w10pr_ad_140849920;
        w10pr_reg_guts(vm, &s_pr_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_5;
        s_pr_5.m_ParamVec.m_nSize = 0;
        s_pr_5.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex ), creates a new effect owned by the given entity, and returns a handle to it.";
        s_pr_5.m_pParamTypes = nullptr;
        s_pr_5.m_pszScriptName = "StartParticleEffectOnEntity";
        s_pr_5.m_nParamCount = 0;
        s_pr_5.m_pszFunction = "Script_StartParticleEffectOnEntity";
        s_pr_5.m_bIsStatic = 0;
        s_pr_5.m_pszReturnType = nullptr;
        s_pr_5.m_pszArgTypes = nullptr;
        s_pr_5.m_nFlags = 0;
        s_pr_5.m_nReturnType = 5;
        s_pr_5.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_5.m_ParamVec, 4);
        w10pr_add_param(s_pr_5.m_ParamVec, 13);
        w10pr_add_param(s_pr_5.m_ParamVec, 5);
        w10pr_add_param(s_pr_5.m_ParamVec, 5);
        w10pr_add_param(s_pr_5.m_ParamVec, 5);
        s_pr_5.m_pAdapter = (void*)&w10pr_ad_140849810;
        w10pr_reg_guts(vm, &s_pr_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_6;
        s_pr_6.m_ParamVec.m_nSize = 0;
        s_pr_6.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex, position, angles ), creates a new effect owned by the given entity at a position/orientation, and returns a handle to it.";
        s_pr_6.m_pParamTypes = nullptr;
        s_pr_6.m_pszScriptName = "StartParticleEffectOnEntityWithPos";
        s_pr_6.m_nParamCount = 0;
        s_pr_6.m_pszFunction = "Script_StartParticleEffectOnEntityWithPos";
        s_pr_6.m_bIsStatic = 0;
        s_pr_6.m_pszReturnType = nullptr;
        s_pr_6.m_pszArgTypes = nullptr;
        s_pr_6.m_nFlags = 0;
        s_pr_6.m_nReturnType = 5;
        s_pr_6.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_6.m_ParamVec, 6);
        w10pr_add_param(s_pr_6.m_ParamVec, 13);
        w10pr_add_param(s_pr_6.m_ParamVec, 5);
        w10pr_add_param(s_pr_6.m_ParamVec, 5);
        w10pr_add_param(s_pr_6.m_ParamVec, 5);
        w10pr_add_param(s_pr_6.m_ParamVec, 3);
        w10pr_add_param(s_pr_6.m_ParamVec, 3);
        s_pr_6.m_pAdapter = (void*)&w10pr_ad_1408496e0;
        w10pr_reg_guts(vm, &s_pr_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_7;
        s_pr_7.m_ParamVec.m_nSize = 0;
        s_pr_7.m_pszDescription = "Given ( effect, bool isWithCockpit ), sets whether effect renders with cockpit.";
        s_pr_7.m_pParamTypes = nullptr;
        s_pr_7.m_pszScriptName = "EffectSetIsWithCockpit";
        s_pr_7.m_nParamCount = 0;
        s_pr_7.m_nReturnType = 0;
        s_pr_7.m_pszFunction = "Script_EffectSetIsWithCockpit";
        s_pr_7.m_bIsStatic = 0;
        s_pr_7.m_pszReturnType = nullptr;
        s_pr_7.m_pszArgTypes = nullptr;
        s_pr_7.m_nFlags = 0;
        s_pr_7.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_7.m_ParamVec, 2);
        w10pr_add_param(s_pr_7.m_ParamVec, 5);
        w10pr_add_param(s_pr_7.m_ParamVec, 6);
        s_pr_7.m_pAdapter = (void*)&w10pr_ad_140849680;
        w10pr_reg_guts(vm, &s_pr_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_8;
        s_pr_8.m_ParamVec.m_nSize = 0;
        s_pr_8.m_pszDescription = "Given ( effect ), returns true if the given effect is still running.";
        s_pr_8.m_pParamTypes = nullptr;
        s_pr_8.m_pszScriptName = "EffectDoesExist";
        s_pr_8.m_nParamCount = 0;
        s_pr_8.m_pszFunction = "Script_EffectDoesExist";
        s_pr_8.m_bIsStatic = 0;
        s_pr_8.m_pszReturnType = nullptr;
        s_pr_8.m_pszArgTypes = nullptr;
        s_pr_8.m_nFlags = 0;
        s_pr_8.m_nReturnType = 6;
        s_pr_8.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_8.m_ParamVec, 1);
        w10pr_add_param(s_pr_8.m_ParamVec, 5);
        s_pr_8.m_pAdapter = (void*)&w10pr_ad_140849610;
        w10pr_reg_guts(vm, &s_pr_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_9;
        s_pr_9.m_ParamVec.m_nSize = 0;
        s_pr_9.m_pszScriptName = "EffectStop";
        s_pr_9.m_pszDescription = "Given ( effect, doRemoveAllParticlesNow, doPlayEndCap ), kills an effect.";
        s_pr_9.m_pszFunction = "Script_EffectStop";
        s_pr_9.m_pParamTypes = nullptr;
        s_pr_9.m_nParamCount = 0;
        s_pr_9.m_nReturnType = 0;
        s_pr_9.m_bIsStatic = 0;
        s_pr_9.m_pszReturnType = nullptr;
        s_pr_9.m_pszArgTypes = nullptr;
        s_pr_9.m_nFlags = 0;
        s_pr_9.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_9.m_ParamVec, 3);
        w10pr_add_param(s_pr_9.m_ParamVec, 5);
        w10pr_add_param(s_pr_9.m_ParamVec, 6);
        w10pr_add_param(s_pr_9.m_ParamVec, 6);
        s_pr_9.m_pAdapter = (void*)&w10pr_ad_1408495a0;
        w10pr_reg_guts(vm, &s_pr_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_10;
        s_pr_10.m_ParamVec.m_nSize = 0;
        s_pr_10.m_pszDescription = "Given ( effect ), force an effect to hibernate.";
        s_pr_10.m_pParamTypes = nullptr;
        s_pr_10.m_pszScriptName = "EffectSleep";
        s_pr_10.m_nParamCount = 0;
        s_pr_10.m_nReturnType = 0;
        s_pr_10.m_pszFunction = "Script_EffectSleep";
        s_pr_10.m_bIsStatic = 0;
        s_pr_10.m_pszReturnType = nullptr;
        s_pr_10.m_pszArgTypes = nullptr;
        s_pr_10.m_nFlags = 0;
        s_pr_10.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_10.m_ParamVec, 1);
        w10pr_add_param(s_pr_10.m_ParamVec, 5);
        s_pr_10.m_pAdapter = (void*)&w10pr_ad_140849540;
        w10pr_reg_guts(vm, &s_pr_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_11;
        s_pr_11.m_ParamVec.m_nSize = 0;
        s_pr_11.m_pszDescription = "Given ( effect ), resume an effect that was previously put to sleep.";
        s_pr_11.m_pParamTypes = nullptr;
        s_pr_11.m_pszScriptName = "EffectWake";
        s_pr_11.m_nParamCount = 0;
        s_pr_11.m_nReturnType = 0;
        s_pr_11.m_pszFunction = "Script_EffectWake";
        s_pr_11.m_bIsStatic = 0;
        s_pr_11.m_pszReturnType = nullptr;
        s_pr_11.m_pszArgTypes = nullptr;
        s_pr_11.m_nFlags = 0;
        s_pr_11.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_11.m_ParamVec, 1);
        w10pr_add_param(s_pr_11.m_ParamVec, 5);
        s_pr_11.m_pAdapter = (void*)&w10pr_ad_1408494e0;
        w10pr_reg_guts(vm, &s_pr_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_12;
        s_pr_12.m_ParamVec.m_nSize = 0;
        s_pr_12.m_pszDescription = "Given ( effect, seconds ), jump an effect forward in its time.";
        s_pr_12.m_pParamTypes = nullptr;
        s_pr_12.m_pszScriptName = "EffectSkipForwardToTime";
        s_pr_12.m_nParamCount = 0;
        s_pr_12.m_nReturnType = 0;
        s_pr_12.m_pszFunction = "Script_EffectSkipForwardToTime";
        s_pr_12.m_bIsStatic = 0;
        s_pr_12.m_pszReturnType = nullptr;
        s_pr_12.m_pszArgTypes = nullptr;
        s_pr_12.m_nFlags = 0;
        s_pr_12.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_12.m_ParamVec, 2);
        w10pr_add_param(s_pr_12.m_ParamVec, 5);
        w10pr_add_param(s_pr_12.m_ParamVec, 1);
        s_pr_12.m_pAdapter = (void*)&w10pr_ad_140849470;
        w10pr_reg_guts(vm, &s_pr_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_13;
        s_pr_13.m_ParamVec.m_nSize = 0;
        s_pr_13.m_pszDescription = "Given ( effect ), By default all effects get killed on start and end of replay. Call this to set a flag on this effect so it doesn't get killed.";
        s_pr_13.m_pParamTypes = nullptr;
        s_pr_13.m_pszScriptName = "EffectSetDontKillForReplay";
        s_pr_13.m_nParamCount = 0;
        s_pr_13.m_nReturnType = 0;
        s_pr_13.m_pszFunction = "Script_EffectSetDontKillForReplay";
        s_pr_13.m_bIsStatic = 0;
        s_pr_13.m_pszReturnType = nullptr;
        s_pr_13.m_pszArgTypes = nullptr;
        s_pr_13.m_nFlags = 0;
        s_pr_13.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_13.m_ParamVec, 1);
        w10pr_add_param(s_pr_13.m_ParamVec, 5);
        s_pr_13.m_pAdapter = (void*)&w10pr_ad_140849410;
        w10pr_reg_guts(vm, &s_pr_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_14;
        s_pr_14.m_ParamVec.m_nSize = 0;
        s_pr_14.m_pszDescription = "Given ( effect ), Sets this effect to only play for friendly team mates of the owner";
        s_pr_14.m_pParamTypes = nullptr;
        s_pr_14.m_pszScriptName = "EffectSetPlayFriendlyOnly";
        s_pr_14.m_nParamCount = 0;
        s_pr_14.m_nReturnType = 0;
        s_pr_14.m_pszFunction = "Script_EffectSetPlayFriendlyOnly";
        s_pr_14.m_bIsStatic = 0;
        s_pr_14.m_pszReturnType = nullptr;
        s_pr_14.m_pszArgTypes = nullptr;
        s_pr_14.m_nFlags = 0;
        s_pr_14.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_14.m_ParamVec, 1);
        w10pr_add_param(s_pr_14.m_ParamVec, 5);
        s_pr_14.m_pAdapter = (void*)&w10pr_ad_1408493b0;
        w10pr_reg_guts(vm, &s_pr_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_pr_15;
        s_pr_15.m_ParamVec.m_nSize = 0;
        s_pr_15.m_pszDescription = "Given ( effect ), Sets this effect to only play for enemy team mates of the owner";
        s_pr_15.m_pParamTypes = nullptr;
        s_pr_15.m_pszScriptName = "EffectSetPlayEnemyOnly";
        s_pr_15.m_nParamCount = 0;
        s_pr_15.m_nReturnType = 0;
        s_pr_15.m_pszFunction = "Script_EffectSetPlayEnemyOnly";
        s_pr_15.m_bIsStatic = 0;
        s_pr_15.m_pszReturnType = nullptr;
        s_pr_15.m_pszArgTypes = nullptr;
        s_pr_15.m_nFlags = 0;
        s_pr_15.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_15.m_ParamVec, 1);
        w10pr_add_param(s_pr_15.m_ParamVec, 5);
        s_pr_15.m_pAdapter = (void*)&w10pr_ad_140849350;
        w10pr_reg_guts(vm, &s_pr_15, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_16;
        s_pr_16.m_ParamVec.m_nSize = 0;
        s_pr_16.m_pszDescription = "Given ( effect, time, doPauseAfterWarmUp ), Fast forward simulation of the effect and optionally pause the effect after.";
        s_pr_16.m_pParamTypes = nullptr;
        s_pr_16.m_pszScriptName = "EffectSetWarmUpTime";
        s_pr_16.m_nParamCount = 0;
        s_pr_16.m_nReturnType = 0;
        s_pr_16.m_pszFunction = "Script_EffectSetWarmUpTime";
        s_pr_16.m_bIsStatic = 0;
        s_pr_16.m_pszReturnType = nullptr;
        s_pr_16.m_pszArgTypes = nullptr;
        s_pr_16.m_nFlags = 0;
        s_pr_16.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_16.m_ParamVec, 3);
        w10pr_add_param(s_pr_16.m_ParamVec, 5);
        w10pr_add_param(s_pr_16.m_ParamVec, 1);
        w10pr_add_param(s_pr_16.m_ParamVec, 6);
        s_pr_16.m_pAdapter = (void*)&w10pr_ad_1408492d0;
        w10pr_reg_guts(vm, &s_pr_16, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_17;
        s_pr_17.m_ParamVec.m_nSize = 0;
        s_pr_17.m_pszDescription = "Given ( effect ), Continue the simulation of an effect that was paused after warm-up.";
        s_pr_17.m_pParamTypes = nullptr;
        s_pr_17.m_pszScriptName = "EffectUnpauseWarmUp";
        s_pr_17.m_nParamCount = 0;
        s_pr_17.m_nReturnType = 0;
        s_pr_17.m_pszFunction = "Script_EffectUnpauseWarmUp";
        s_pr_17.m_bIsStatic = 0;
        s_pr_17.m_pszReturnType = nullptr;
        s_pr_17.m_pszArgTypes = nullptr;
        s_pr_17.m_nFlags = 0;
        s_pr_17.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_17.m_ParamVec, 1);
        w10pr_add_param(s_pr_17.m_ParamVec, 5);
        s_pr_17.m_pAdapter = (void*)&w10pr_ad_140849270;
        w10pr_reg_guts(vm, &s_pr_17, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_18;
        s_pr_18.m_pszDescription = "Given ( effect, doRemoveAllParticlesNow, doPlayEndCap ), kills an effect.";
        s_pr_18.m_pszScriptName = "EffectStopByEntity";
        s_pr_18.m_ParamVec.m_nSize = 0;
        s_pr_18.m_pszFunction = "Script_EffectStopGiveEntity";
        s_pr_18.m_pParamTypes = nullptr;
        s_pr_18.m_nParamCount = 0;
        s_pr_18.m_nReturnType = 0;
        s_pr_18.m_bIsStatic = 0;
        s_pr_18.m_pszReturnType = nullptr;
        s_pr_18.m_pszArgTypes = nullptr;
        s_pr_18.m_nFlags = 0;
        s_pr_18.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_18.m_ParamVec, 1);
        w10pr_add_param(s_pr_18.m_ParamVec, 13);
        s_pr_18.m_pAdapter = (void*)&w10pr_ad_1408491d0;
        w10pr_reg_guts(vm, &s_pr_18, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_19;
        s_pr_19.m_ParamVec.m_nSize = 0;
        s_pr_19.m_pszDescription = "Given ( entity ), returns the name of the actual effect being played by the particle system.";
        s_pr_19.m_pParamTypes = nullptr;
        s_pr_19.m_pszScriptName = "GetParticleEffectName";
        s_pr_19.m_pszFunction = "GetParticleEffectName";
        s_pr_19.m_nParamCount = 0;
        s_pr_19.m_bIsStatic = 0;
        s_pr_19.m_pszReturnType = nullptr;
        s_pr_19.m_pszArgTypes = nullptr;
        s_pr_19.m_nFlags = 0;
        s_pr_19.m_nReturnType = 34;
        s_pr_19.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_19.m_ParamVec, 1);
        w10pr_add_param(s_pr_19.m_ParamVec, 13);
        s_pr_19.m_pAdapter = (void*)&w10pr_ad_140849150;
        w10pr_reg_guts(vm, &s_pr_19, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_20;
        s_pr_20.m_ParamVec.m_nSize = 0;
        s_pr_20.m_pszDescription = "Stops all client side particle effects";
        s_pr_20.m_pParamTypes = nullptr;
        s_pr_20.m_pszScriptName = "StopAllEffects";
        s_pr_20.m_nParamCount = 0;
        s_pr_20.m_nReturnType = 0;
        s_pr_20.m_pszFunction = "Script_StopAllEffects";
        s_pr_20.m_bIsStatic = 0;
        s_pr_20.m_pszReturnType = nullptr;
        s_pr_20.m_pszArgTypes = nullptr;
        s_pr_20.m_nFlags = 0;
        s_pr_20.m_pAdapter = (void*)&w10pr_ad_140849100;
        w10pr_reg_guts(vm, &s_pr_20, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_21;
        s_pr_21.m_ParamVec.m_nSize = 0;
        s_pr_21.m_pszDescription = "Given ( entity ), the time scrub scenes will sync up with his animations.";
        s_pr_21.m_pParamTypes = nullptr;
        s_pr_21.m_pszScriptName = "Effects_SetTimeScrubSyncEntity";
        s_pr_21.m_nParamCount = 0;
        s_pr_21.m_nReturnType = 0;
        s_pr_21.m_pszFunction = "Script_SetTimeScrubSyncEntity";
        s_pr_21.m_bIsStatic = 0;
        s_pr_21.m_pszReturnType = nullptr;
        s_pr_21.m_pszArgTypes = nullptr;
        s_pr_21.m_nFlags = 0;
        s_pr_21.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_21.m_ParamVec, 1);
        w10pr_add_param(s_pr_21.m_ParamVec, 13);
        s_pr_21.m_pAdapter = (void*)&w10pr_ad_140849090;
        w10pr_reg_guts(vm, &s_pr_21, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_22;
        s_pr_22.m_ParamVec.m_nSize = 0;
        s_pr_22.m_pszDescription = "Given ( sceneName, sceneTime ), records the effects that play for the next *sceneTime* seconds.";
        s_pr_22.m_pParamTypes = nullptr;
        s_pr_22.m_pszScriptName = "Effects_TimeScrubBakeScene";
        s_pr_22.m_nParamCount = 0;
        s_pr_22.m_nReturnType = 0;
        s_pr_22.m_pszFunction = "Script_TimeScrubBakeScene";
        s_pr_22.m_bIsStatic = 0;
        s_pr_22.m_pszReturnType = nullptr;
        s_pr_22.m_pszArgTypes = nullptr;
        s_pr_22.m_nFlags = 0;
        s_pr_22.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_22.m_ParamVec, 2);
        w10pr_add_param(s_pr_22.m_ParamVec, 34);
        w10pr_add_param(s_pr_22.m_ParamVec, 1);
        s_pr_22.m_pAdapter = (void*)&w10pr_ad_140849020;
        w10pr_reg_guts(vm, &s_pr_22, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_23;
        s_pr_23.m_ParamVec.m_nSize = 0;
        s_pr_23.m_pszDescription = "Given ( sceneTime ), sets the time in seconds of the playback effects.";
        s_pr_23.m_pParamTypes = nullptr;
        s_pr_23.m_pszScriptName = "Effects_TimeScrubSetSceneTime";
        s_pr_23.m_nParamCount = 0;
        s_pr_23.m_nReturnType = 0;
        s_pr_23.m_pszFunction = "Script_TimeScrubSetSceneTime";
        s_pr_23.m_bIsStatic = 0;
        s_pr_23.m_pszReturnType = nullptr;
        s_pr_23.m_pszArgTypes = nullptr;
        s_pr_23.m_nFlags = 0;
        s_pr_23.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_23.m_ParamVec, 2);
        w10pr_add_param(s_pr_23.m_ParamVec, 1);
        w10pr_add_param(s_pr_23.m_ParamVec, 1);
        s_pr_23.m_pAdapter = (void*)&w10pr_ad_140848f80;
        w10pr_reg_guts(vm, &s_pr_23, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_24;
        s_pr_24.m_ParamVec.m_nSize = 0;
        s_pr_24.m_pszDescription = "Given ( sceneName ), this will load and start a scene of baked particles.";
        s_pr_24.m_pParamTypes = nullptr;
        s_pr_24.m_pszScriptName = "Effects_TimeScrubLoadScene";
        s_pr_24.m_nParamCount = 0;
        s_pr_24.m_nReturnType = 0;
        s_pr_24.m_pszFunction = "Script_TimeScrubPlayScene";
        s_pr_24.m_bIsStatic = 0;
        s_pr_24.m_pszReturnType = nullptr;
        s_pr_24.m_pszArgTypes = nullptr;
        s_pr_24.m_nFlags = 0;
        s_pr_24.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_24.m_ParamVec, 1);
        w10pr_add_param(s_pr_24.m_ParamVec, 34);
        s_pr_24.m_pAdapter = (void*)&w10pr_ad_140848f30;
        w10pr_reg_guts(vm, &s_pr_24, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_25;
        s_pr_25.m_ParamVec.m_nSize = 0;
        s_pr_25.m_pszDescription = "Given ( sceneName ), this will stop and unload a scene of baked particles.";
        s_pr_25.m_pParamTypes = nullptr;
        s_pr_25.m_pszScriptName = "Effects_TimeScrubUnloadScene";
        s_pr_25.m_nParamCount = 0;
        s_pr_25.m_nReturnType = 0;
        s_pr_25.m_pszFunction = "Script_TimeScrubStopScene";
        s_pr_25.m_bIsStatic = 0;
        s_pr_25.m_pszReturnType = nullptr;
        s_pr_25.m_pszArgTypes = nullptr;
        s_pr_25.m_nFlags = 0;
        s_pr_25.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_25.m_ParamVec, 1);
        w10pr_add_param(s_pr_25.m_ParamVec, 34);
        s_pr_25.m_pAdapter = (void*)&w10pr_ad_140848ee0;
        w10pr_reg_guts(vm, &s_pr_25, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_26;
        s_pr_26.m_ParamVec.m_nSize = 0;
        s_pr_26.m_pszDescription = "Given ( effect, controlPointIndex, vector ), sets the xyz of an effect's control point.";
        s_pr_26.m_pParamTypes = nullptr;
        s_pr_26.m_pszScriptName = "EffectSetControlPointVector";
        s_pr_26.m_nParamCount = 0;
        s_pr_26.m_nReturnType = 0;
        s_pr_26.m_pszFunction = "Script_EffectSetControlPointVector";
        s_pr_26.m_bIsStatic = 0;
        s_pr_26.m_pszReturnType = nullptr;
        s_pr_26.m_pszArgTypes = nullptr;
        s_pr_26.m_nFlags = 0;
        s_pr_26.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_26.m_ParamVec, 3);
        w10pr_add_param(s_pr_26.m_ParamVec, 5);
        w10pr_add_param(s_pr_26.m_ParamVec, 5);
        w10pr_add_param(s_pr_26.m_ParamVec, 3);
        s_pr_26.m_pAdapter = (void*)&w10pr_ad_140848e60;
        w10pr_reg_guts(vm, &s_pr_26, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_27;
        s_pr_27.m_ParamVec.m_nSize = 0;
        s_pr_27.m_pszDescription = "Given ( effect, controlPointIndex, angles ), sets the orientation of an effect's control point.";
        s_pr_27.m_pParamTypes = nullptr;
        s_pr_27.m_pszScriptName = "EffectSetControlPointAngles";
        s_pr_27.m_nParamCount = 0;
        s_pr_27.m_nReturnType = 0;
        s_pr_27.m_pszFunction = "Script_EffectSetControlPointAngles";
        s_pr_27.m_bIsStatic = 0;
        s_pr_27.m_pszReturnType = nullptr;
        s_pr_27.m_pszArgTypes = nullptr;
        s_pr_27.m_nFlags = 0;
        s_pr_27.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_27.m_ParamVec, 3);
        w10pr_add_param(s_pr_27.m_ParamVec, 5);
        w10pr_add_param(s_pr_27.m_ParamVec, 5);
        w10pr_add_param(s_pr_27.m_ParamVec, 3);
        s_pr_27.m_pAdapter = (void*)&w10pr_ad_140848de0;
        w10pr_reg_guts(vm, &s_pr_27, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_28;
        s_pr_28.m_ParamVec.m_nSize = 0;
        s_pr_28.m_pszDescription = "Given ( effect, controlPointIndex, entity ), sets the entity assigned to an effect's control point.";
        s_pr_28.m_pParamTypes = nullptr;
        s_pr_28.m_pszScriptName = "EffectSetControlPointEntity";
        s_pr_28.m_nParamCount = 0;
        s_pr_28.m_nReturnType = 0;
        s_pr_28.m_pszFunction = "Script_EffectSetControlPointEntity";
        s_pr_28.m_bIsStatic = 0;
        s_pr_28.m_pszReturnType = nullptr;
        s_pr_28.m_pszArgTypes = nullptr;
        s_pr_28.m_nFlags = 0;
        s_pr_28.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_28.m_ParamVec, 3);
        w10pr_add_param(s_pr_28.m_ParamVec, 5);
        w10pr_add_param(s_pr_28.m_ParamVec, 5);
        w10pr_add_param(s_pr_28.m_ParamVec, 13);
        s_pr_28.m_pAdapter = (void*)&w10pr_ad_140848d50;
        w10pr_reg_guts(vm, &s_pr_28, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_29;
        s_pr_29.m_ParamVec.m_nSize = 0;
        s_pr_29.m_pszDescription = "Given ( effect, controlPointIndex, colorId ), sets the colorId that defines the xyz of an effect's control point. Overrides any vector value set manually.";
        s_pr_29.m_pParamTypes = nullptr;
        s_pr_29.m_pszScriptName = "EffectSetControlPointColorById";
        s_pr_29.m_nParamCount = 0;
        s_pr_29.m_nReturnType = 0;
        s_pr_29.m_pszFunction = "Script_EffectSetControlPointColorById";
        s_pr_29.m_bIsStatic = 0;
        s_pr_29.m_pszReturnType = nullptr;
        s_pr_29.m_pszArgTypes = nullptr;
        s_pr_29.m_nFlags = 0;
        s_pr_29.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_29.m_ParamVec, 3);
        w10pr_add_param(s_pr_29.m_ParamVec, 5);
        w10pr_add_param(s_pr_29.m_ParamVec, 5);
        w10pr_add_param(s_pr_29.m_ParamVec, 5);
        s_pr_29.m_pAdapter = (void*)&w10pr_ad_140848cd0;
        w10pr_reg_guts(vm, &s_pr_29, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_30;
        s_pr_30.m_ParamVec.m_nSize = 0;
        s_pr_30.m_pszDescription = "Given ( effect, controlPointIndex, otherEntity, FX_PATTACH_ attachType, attachmentIndex, offset ), adds automatic updating of an effect's control point. Effect must have been created on an entity.";
        s_pr_30.m_pParamTypes = nullptr;
        s_pr_30.m_pszScriptName = "EffectAddTrackingForControlPoint";
        s_pr_30.m_pszFunction = "Script_EffectAddTrackingForControlPoint";
        s_pr_30.m_nParamCount = 0;
        s_pr_30.m_bIsStatic = 0;
        s_pr_30.m_pszReturnType = nullptr;
        s_pr_30.m_pszArgTypes = nullptr;
        s_pr_30.m_nFlags = 0;
        w10pr_special_init_140842d50(&s_pr_30);
        s_pr_30.m_pAdapter = (void*)&w10pr_ad_140848bf0;
        w10pr_reg_guts(vm, &s_pr_30, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_31;
        s_pr_31.m_ParamVec.m_nSize = 0;
        s_pr_31.m_pszDescription = "Given ( enabled ), Enable/Disable the desaturation.";
        s_pr_31.m_pParamTypes = nullptr;
        s_pr_31.m_pszScriptName = "GfxDesaturate";
        s_pr_31.m_nParamCount = 0;
        s_pr_31.m_nReturnType = 0;
        s_pr_31.m_pszFunction = "Script_GfxDesaturate";
        s_pr_31.m_bIsStatic = 0;
        s_pr_31.m_pszReturnType = nullptr;
        s_pr_31.m_pszArgTypes = nullptr;
        s_pr_31.m_nFlags = 0;
        s_pr_31.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_31.m_ParamVec, 1);
        w10pr_add_param(s_pr_31.m_ParamVec, 6);
        s_pr_31.m_pAdapter = (void*)&w10pr_ad_140848b60;
        w10pr_reg_guts(vm, &s_pr_31, 0, false, false);
    }
    {
        static ScriptFuncBindingCtor s_pr_32;
        s_pr_32.m_ParamVec.m_nSize = 0;
        s_pr_32.m_pszDescription = "Given ( effect, flag, enable ), Sets/UnSets this flag on a given effect.";
        s_pr_32.m_pParamTypes = nullptr;
        s_pr_32.m_pszScriptName = "Effects_SetParticleFlag";
        s_pr_32.m_nParamCount = 0;
        s_pr_32.m_nReturnType = 0;
        s_pr_32.m_pszFunction = "Script_SetParticleFlag";
        s_pr_32.m_bIsStatic = 0;
        s_pr_32.m_pszReturnType = nullptr;
        s_pr_32.m_pszArgTypes = nullptr;
        s_pr_32.m_nFlags = 0;
        s_pr_32.m_ParamVec.m_nCountAndGrow = 1;
        EnsureCapacity_140317430(&s_pr_32.m_ParamVec, 3);
        w10pr_add_param(s_pr_32.m_ParamVec, 5);
        w10pr_add_param(s_pr_32.m_ParamVec, 5);
        w10pr_add_param(s_pr_32.m_ParamVec, 6);
        s_pr_32.m_pAdapter = (void*)&w10pr_ad_140848ae0;
        w10pr_reg_guts(vm, &s_pr_32, 0, false, false);
    }
}
