// @decomp-flags /GA
// @decomp-remove-flag /GT
// Client sound, UI sound, rumble, damage indicator, and cockpit proxy script registrations.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Damage and grenade indicator script function registrations
// ---------------------------------------------------------------------------

namespace DamageIndicatorScriptReg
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

} // namespace DamageIndicatorScriptReg

namespace DamageIndicatorScriptReg {

extern "C"
{
    extern void* g_pClientScriptVM;
    void ScriptParamVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptParamVec_Grow(ParamVec* v, s64 delta);
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409c3e40();
    void ScriptAdapter_1409c3d90();
    void ScriptAdapter_1409c3c70();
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

// @decomp va=0x140976810 symbol=RegisterDamageIndicatorScriptFunctions status=cleaned name=RegisterDamageIndicatorScriptFunctions subsys=hud_and_rui
extern "C" void RegisterDamageIndicatorScriptFunctions()
{
    void* vm = g_pClientScriptVM;
    {
        static ScriptFuncBinding s_dmg_0;
        s_dmg_0.m_ParamVec.m_nCountAndGrow = 1;
        s_dmg_0.m_ParamVec.m_nSize = 0;
        s_dmg_0.m_pszDescription = "Creates a damage indicator with the specified vector and scale.";
        s_dmg_0.m_pParamTypes = nullptr;
        s_dmg_0.m_pszScriptName = "AddDamageIndicator";
        s_dmg_0.m_nParamCount = 0;
        s_dmg_0.m_pszFunction = "Script_AddDamageIndicator";
        s_dmg_0.m_nReturnType = 0;
        s_dmg_0.m_bIsStatic = 0;
        s_dmg_0.m_pszReturnType = nullptr;
        s_dmg_0.m_pszArgTypes = nullptr;
        s_dmg_0.m_nFlags = 0;
        ScriptParamVec_EnsureCapacity(&s_dmg_0.m_ParamVec, 2);
        ScriptParamVec_AddParam(s_dmg_0.m_ParamVec, 3);
        ScriptParamVec_AddParam(s_dmg_0.m_ParamVec, 1);
        s_dmg_0.m_pAdapter = (void*)&ScriptAdapter_1409c3e40;
        ScriptVM_RegisterBinding(vm, &s_dmg_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_dmg_1;
        s_dmg_1.m_ParamVec.m_nSize = 0;
        s_dmg_1.m_pszDescription = "Creates a grenade indicator with the specified entity and radius";
        s_dmg_1.m_pParamTypes = nullptr;
        s_dmg_1.m_pszScriptName = "AddGrenadeIndicator";
        s_dmg_1.m_nParamCount = 0;
        s_dmg_1.m_pszFunction = "Script_AddGrenadeIndicator";
        s_dmg_1.m_nReturnType = 0;
        s_dmg_1.m_bIsStatic = 0;
        s_dmg_1.m_pszReturnType = nullptr;
        s_dmg_1.m_pszArgTypes = nullptr;
        s_dmg_1.m_nFlags = 0;
        s_dmg_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_dmg_1.m_ParamVec, 4);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 0xd);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 6);
        s_dmg_1.m_pAdapter = (void*)&ScriptAdapter_1409c3d90;
        ScriptVM_RegisterBinding(vm, &s_dmg_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_dmg_2;
        s_dmg_2.m_ParamVec.m_nSize = 0;
        s_dmg_2.m_pszDescription = "Removes the grenade indicator for the given entity";
        s_dmg_2.m_pParamTypes = nullptr;
        s_dmg_2.m_pszScriptName = "RemoveGrenadeIndicator";
        s_dmg_2.m_nParamCount = 0;
        s_dmg_2.m_pszFunction = "Script_RemoveGrenadeIndicator";
        s_dmg_2.m_nReturnType = 0;
        s_dmg_2.m_bIsStatic = 0;
        s_dmg_2.m_pszReturnType = nullptr;
        s_dmg_2.m_pszArgTypes = nullptr;
        s_dmg_2.m_nFlags = 0;
        s_dmg_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_dmg_2.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_2.m_ParamVec, 0xd);
        s_dmg_2.m_pAdapter = (void*)&ScriptAdapter_1409c3c70;
        ScriptVM_RegisterBinding(vm, &s_dmg_2, 0, false, false);
    }
}
} // namespace DamageIndicatorScriptReg

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// CCockpitLightsMaterialProxy script class descriptor registration
// ---------------------------------------------------------------------------

namespace CockpitLightsScriptDesc
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct UtlVectorInt
{
    int* m_pMemory;          // +0x00
    s64  m_nAllocationCount; // +0x08
    s64  m_nGrowSize;        // +0x10
    int  m_Size;             // +0x18
    int  m_pad1c;            // +0x1c
};

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;   // +0x00
    const char*  m_pszFunction;     // +0x08
    const char*  m_pszDescription;  // +0x10
    const char*  m_pszReturnType;   // +0x18
    const char*  m_pszArgTypes;     // +0x20
    u8           m_b28;             // +0x28
    u8           m_bIsStatic;       // +0x29
    u8           pad_2a[2];
    int          m_nFlags;          // +0x2c
    const char*  m_pParamTypes;     // +0x30
    int          m_nParamCount;     // +0x38
    int          m_nReturnType;     // +0x3c
    UtlVectorInt m_Params;          // +0x40
    void*        m_pAdapter;        // +0x60
};
static_assert(sizeof(ScriptFuncBinding) == 0x68, "ScriptFuncBinding must be 0x68 bytes");

struct ScriptFuncVec
{
    ScriptFuncBinding* m_pMemory;          // +0x00
    s64                m_nAllocationCount; // +0x08
    s64                m_nGrowSize;        // +0x10
    int                m_Size;             // +0x18
    int                m_pad1c;            // +0x1c
};

struct ScriptClassDesc
{
    const char*   m_pszScriptName;    // +0x00
    const char*   m_pszClassname;     // +0x08
    const char*   m_pszDescription;   // +0x10
    void*         m_pBaseDesc;        // +0x18
    ScriptFuncVec m_FunctionBindings; // +0x20
    u8            pad_40[0x30];       // +0x40
    void*         m_pNext;            // +0x70
};

} // namespace CockpitLightsScriptDesc

namespace CockpitLightsScriptDesc {

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_cl;
    IMemAlloc* CreateGlobalMemAlloc_cl(void);
    void UtlVectorInt_EnsureCapacity_cl(UtlVectorInt* vec, s64 num);
    void UtlVectorInt_Grow_cl(UtlVectorInt* vec, s64 delta);
    void Adapter_SetScreenLightColor(void);
    void Adapter_SetScreenLightPosition(void);
    void Adapter_SetCockpitSelfIllumScale(void);
    static ScriptClassDesc g_desc_CockpitLights;
}

static FORCEINLINE s64 CalcNewAlloc(s64 nAlloc, s64 nGrowSize, s64 needed)
{
    s64 nNewAlloc = 0;
    if (nGrowSize)
    {
        s64 cur = needed - 1;
        nNewAlloc = cur - (cur % nGrowSize) + nGrowSize;
    }
    else
    {
        nNewAlloc = nAlloc;
        if (!nNewAlloc)
            nNewAlloc = 1;
        while (nNewAlloc < needed)
            nNewAlloc *= 2;
    }
    return nNewAlloc;
}

static FORCEINLINE void GrowFuncVec(ScriptFuncVec* vec, int num)
{
    s64 needed = (s64)num;
    s64 nAlloc = vec->m_nAllocationCount;
    if (needed - nAlloc <= 0)
        return;
    s64 nGrowSize = vec->m_nGrowSize;
    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = CalcNewAlloc(nAlloc, nGrowSize, needed);
    if (nNewAlloc < needed)
    {
        if (nNewAlloc == 0 && needed < 0)
            nNewAlloc = -1;
        else
        {
            while (nNewAlloc < needed)
                nNewAlloc = (nNewAlloc + needed) / 2;
        }
    }
    vec->m_nAllocationCount = nNewAlloc;
    if (vec->m_pMemory)
    {
        if (!g_pMemAlloc_cl)
            g_pMemAlloc_cl = CreateGlobalMemAlloc_cl();
        vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_cl->Realloc(
            vec->m_pMemory, (size_t)vec->m_nAllocationCount * sizeof(ScriptFuncBinding));
    }
    else
    {
        size_t bytes = (size_t)nNewAlloc * sizeof(ScriptFuncBinding);
        if (!g_pMemAlloc_cl)
            g_pMemAlloc_cl = CreateGlobalMemAlloc_cl();
        vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_cl->Alloc(bytes);
    }
}

static FORCEINLINE int AddFuncBindingIdx(ScriptFuncVec* vec)
{
    int idx = vec->m_Size;
    GrowFuncVec(vec, idx + 1);
    ++vec->m_Size;
    ScriptFuncBinding* b = &vec->m_pMemory[idx];
    b->m_Params.m_pMemory = 0;
    b->m_Params.m_nAllocationCount = 0;
    b->m_Params.m_nGrowSize = 0;
    b->m_Params.m_Size = 0;
    b->m_pszFunction = 0;
    b->m_pszDescription = 0;
    b->m_pszReturnType = 0;
    b->m_pszArgTypes = 0;
    b->m_b28 = 1;
    b->m_bIsStatic = 0;
    b->m_nReturnType = 0x21;
    b->m_pParamTypes = 0;
    b->m_nParamCount = 0;
    return idx;
}

static FORCEINLINE void AddParam(UtlVectorInt* vec, int paramType)
{
    int idx = vec->m_Size;
    s64 diff = (s64)(idx + 1) - vec->m_nAllocationCount;
    if (diff > 0)
        UtlVectorInt_Grow_cl(vec, diff);
    vec->m_Size = vec->m_Size + 1;
    vec->m_pMemory[idx] = paramType;
}

// Lazily initializes the Squirrel script class descriptor for CCockpitLightsMaterialProxy.
// @decomp va=0x140968d90 symbol=GetScriptDesc_CockpitLightsMaterialProxy status=cleaned name=GetScriptDesc_CockpitLightsMaterialProxy subsys=hud_and_rui
extern "C" void GetScriptDesc_CockpitLightsMaterialProxy()
{
    static bool s_bInitialized = false;
    if (!s_bInitialized)
    {
        s_bInitialized = true;
        g_desc_CockpitLights.m_pszDescription = "Titan Cockpit Lights Material Proxy";
        g_desc_CockpitLights.m_pszScriptName = "CCockpitLightsMaterialProxy";
        g_desc_CockpitLights.m_pszClassname = "CCockpitLightsMaterialProxy";
        g_desc_CockpitLights.m_pBaseDesc = 0;
        g_desc_CockpitLights.m_pNext = 0;

        {
            int i = AddFuncBindingIdx(&g_desc_CockpitLights.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_CockpitLights.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets light color for one of the cockpit lights.";
            b->m_pszScriptName = "SetScreenLightColor";
            b->m_pszFunction = "SetScreenLightColor";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_nReturnType = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_Params.m_nGrowSize = 1;
            UtlVectorInt_EnsureCapacity_cl(&b->m_Params, 4);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_SetScreenLightColor;
        }
        {
            int i = AddFuncBindingIdx(&g_desc_CockpitLights.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_CockpitLights.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets screen space position of the cockpit light.";
            b->m_pszScriptName = "SetScreenLightPosition";
            b->m_pszFunction = "SetScreenLightPosition";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_nReturnType = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_Params.m_nGrowSize = 1;
            UtlVectorInt_EnsureCapacity_cl(&b->m_Params, 3);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_SetScreenLightPosition;
        }
        {
            int i = AddFuncBindingIdx(&g_desc_CockpitLights.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_CockpitLights.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets a 0-1 scale for the amount of self illum for materials in the cockpit.";
            b->m_pszScriptName = "SetCockpitSelfIllumScale";
            b->m_pszFunction = "SetCockpitSelfIllumScale";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_nReturnType = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_Params.m_nGrowSize = 1;
            UtlVectorInt_EnsureCapacity_cl(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_SetCockpitSelfIllumScale;
        }
    }
}
} // namespace CockpitLightsScriptDesc

// ---------------------------------------------------------------------------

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

namespace ClientSoundScriptReg {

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
} // namespace ClientSoundScriptReg

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Rumble_RegisterScriptFunctions script function registrations
// ---------------------------------------------------------------------------

namespace RumbleScriptReg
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

} // namespace RumbleScriptReg

namespace RumbleScriptReg {

extern "C"
{
    extern void* g_pClientScriptVM;
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409b4e60();
    void ScriptAdapter_1409b4ea0();
    void ScriptAdapter_1409b4ee0();
    void ScriptAdapter_1409b4f20();
    void ScriptAdapter_1409b4f60();
    void ScriptAdapter_1409b4fa0();
    void ScriptAdapter_1409b4fe0();
    void ScriptAdapter_1409b5020();
    void ScriptAdapter_1409b5060();
}

// @decomp va=0x1409a61e0 symbol=Rumble_RegisterScriptFunctions status=cleaned name=Rumble_RegisterScriptFunctions subsys=hud_and_rui
extern "C" void Rumble_RegisterScriptFunctions()
{
    void* vm = g_pClientScriptVM;
    {
        static ScriptFuncBinding s_b_0;
        s_b_0.m_b28 = 0;
        s_b_0.m_pszScriptName = "Rumble_CreateGraphAll";
        s_b_0.m_pszDescription = "";
        s_b_0.m_pszFunction = "Rumble_Script_CreateGraphAll";
        s_b_0.m_pszReturnType = "void";
        s_b_0.m_nFlags = 0;
        s_b_0.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_0.m_pAdapter = (void*)&ScriptAdapter_1409b4e60;
        ScriptVM_RegisterBinding(vm, &s_b_0, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_1;
        s_b_1.m_pszDescription = "";
        s_b_1.m_pszScriptName = "Rumble_CreatePlayParamsAll";
        s_b_1.m_pszReturnType = "void";
        s_b_1.m_pszFunction = "Rumble_Script_CreatePlayParamsAll";
        s_b_1.m_pszArgTypes = "string rumbleName, table params";
        s_b_1.m_b28 = 0;
        s_b_1.m_nFlags = 0;
        s_b_1.m_pAdapter = (void*)&ScriptAdapter_1409b4ea0;
        ScriptVM_RegisterBinding(vm, &s_b_1, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_2;
        s_b_2.m_pszDescription = "";
        s_b_2.m_pszScriptName = "Rumble_CreateGraphPS4";
        s_b_2.m_pszReturnType = "void";
        s_b_2.m_pszFunction = "Rumble_Script_CreateGraphPS4";
        s_b_2.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_2.m_b28 = 0;
        s_b_2.m_nFlags = 0;
        s_b_2.m_pAdapter = (void*)&ScriptAdapter_1409b4ee0;
        ScriptVM_RegisterBinding(vm, &s_b_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_3;
        s_b_3.m_pszDescription = "";
        s_b_3.m_pszScriptName = "Rumble_CreatePlayParamsPS4";
        s_b_3.m_pszReturnType = "void";
        s_b_3.m_pszFunction = "Rumble_Script_CreatePlayParamsPS4";
        s_b_3.m_pszArgTypes = "string rumbleName, table params";
        s_b_3.m_b28 = 0;
        s_b_3.m_nFlags = 0;
        s_b_3.m_pAdapter = (void*)&ScriptAdapter_1409b4f20;
        ScriptVM_RegisterBinding(vm, &s_b_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_4;
        s_b_4.m_pszDescription = "";
        s_b_4.m_pszScriptName = "Rumble_CreateGraph360";
        s_b_4.m_pszReturnType = "void";
        s_b_4.m_pszFunction = "Rumble_Script_CreateGraph360";
        s_b_4.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor";
        s_b_4.m_b28 = 0;
        s_b_4.m_nFlags = 0;
        s_b_4.m_pAdapter = (void*)&ScriptAdapter_1409b4f60;
        ScriptVM_RegisterBinding(vm, &s_b_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_5;
        s_b_5.m_pszDescription = "";
        s_b_5.m_pszScriptName = "Rumble_CreatePlayParams360";
        s_b_5.m_pszReturnType = "void";
        s_b_5.m_pszFunction = "Rumble_Script_CreatePlayParams360";
        s_b_5.m_pszArgTypes = "string rumbleName, table params";
        s_b_5.m_b28 = 0;
        s_b_5.m_nFlags = 0;
        s_b_5.m_pAdapter = (void*)&ScriptAdapter_1409b4fa0;
        ScriptVM_RegisterBinding(vm, &s_b_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_6;
        s_b_6.m_pszDescription = "";
        s_b_6.m_pszArgTypes = "string graphName, array<vector> leftMotor, array<vector> rightMotor, array<vector> leftTriggerMotor, array<vector> rightTriggerMotor";
        s_b_6.m_pszReturnType = "void";
        s_b_6.m_pszScriptName = "Rumble_CreateGraphXB1";
        s_b_6.m_b28 = 0;
        s_b_6.m_pszFunction = "Rumble_Script_CreateGraphXB1";
        s_b_6.m_nFlags = 0;
        s_b_6.m_pAdapter = (void*)&ScriptAdapter_1409b4fe0;
        ScriptVM_RegisterBinding(vm, &s_b_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_7;
        s_b_7.m_pszDescription = "";
        s_b_7.m_pszScriptName = "Rumble_CreatePlayParamsXB1";
        s_b_7.m_pszReturnType = "void";
        s_b_7.m_pszFunction = "Rumble_Script_CreatePlayParamsXB1";
        s_b_7.m_pszArgTypes = "string rumbleName, table params";
        s_b_7.m_b28 = 0;
        s_b_7.m_nFlags = 0;
        s_b_7.m_pAdapter = (void*)&ScriptAdapter_1409b5020;
        ScriptVM_RegisterBinding(vm, &s_b_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_b_8;
        s_b_8.m_pszDescription = "Play rumble with the given named rumble params and overrides";
        s_b_8.m_ParamVec.m_nSize = 0;
        s_b_8.m_nParamCount = 0;
        s_b_8.m_pParamTypes = ".st";
        s_b_8.m_bIsStatic = 0;
        s_b_8.m_pszArgTypes = "( name, paramsOverrides )";
        s_b_8.m_pszReturnType = "void";
        s_b_8.m_pszScriptName = "Rumble_Play";
        s_b_8.m_nReturnType = 33;
        s_b_8.m_pszFunction = "Rumble_Script_Play";
        s_b_8.m_nFlags = 0;
        s_b_8.m_pAdapter = (void*)&ScriptAdapter_1409b5060;
        ScriptVM_RegisterBinding(vm, &s_b_8, 0, true, false);
    }
}
} // namespace RumbleScriptReg

// ---------------------------------------------------------------------------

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

namespace UISoundScriptReg {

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
} // namespace UISoundScriptReg