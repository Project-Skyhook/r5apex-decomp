// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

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

using namespace CockpitLightsScriptDesc;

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
