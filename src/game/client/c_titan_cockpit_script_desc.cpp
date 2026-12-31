// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"
#include "tier0/wide_bits.h"
#include <intrin.h>

namespace TitanCockpitScriptDesc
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
    int* m_pMemory;
    s64  m_nAllocationCount;
    s64  m_nGrowSize;
    int  m_Size;
    int  m_pad1c;
};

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
    int          m_nFlags;
    const char*  m_pParamTypes;
    int          m_nParamCount;
    int          m_nReturnType;
    UtlVectorInt m_Params;
    void*        m_pAdapter;
};
static_assert(sizeof(ScriptFuncBinding) == 0x68, "ScriptFuncBinding must be 0x68 bytes");

struct ScriptFuncVec
{
    ScriptFuncBinding* m_pMemory;
    s64                m_nAllocationCount;
    s64                m_nGrowSize;
    int                m_Size;
    int                m_pad1c;
};

struct ScriptClassDesc
{
    const char*   m_pszScriptName;
    const char*   m_pszClassname;
    const char*   m_pszDescription;
    void*         m_pBaseDesc;
    ScriptFuncVec m_FunctionBindings;
    u8            pad_40[0x30];
    void*         m_pNext;
};

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    IMemAlloc* CreateGlobalMemAlloc_140462930(void);
    int AddFuncBindingIdx_140697E40(ScriptFuncVec* vec);
    void EnsureCapacity_140317430(UtlVectorInt* vec, s64 num);
    void GrowVectorInt_1401E9C50(UtlVectorInt* vec, s64 delta);

    extern bool g_bTitanCockpitScriptRegistered_16A2EAAA8;
    extern ScriptClassDesc g_TitanCockpitScriptDesc_142336BB0;
    extern ScriptClassDesc g_BaseScriptDesc_141F2E810;

    void Adapter_1409C4540(void);
    void Adapter_1409C44E0(void);
    void Adapter_1409C4440(void);
    void Adapter_1409C4340(void);
    void Adapter_1409C42C0(void);
    void Adapter_1409C4250(void);
    void Adapter_1409C41D0(void);
    void Adapter_1409C4160(void);
    void Adapter_1409C40C0(void);
    void Adapter_1409C4050(void);
    void Adapter_1409C3FF0(void);
    void Adapter_1409C3F90(void);
    void Adapter_1409C3F30(void);
    void Adapter_1409C3EB0(void);
}

static FORCEINLINE void InitFuncBinding(ScriptFuncBinding* b)
{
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
}

template <bool AlignFromRemainder>
static FORCEINLINE int AddFuncBindingInline(ScriptFuncVec* vec)
{
    int idx = vec->m_Size;
    s64 needed = (s64)(idx + 1);
    s64 nAlloc = vec->m_nAllocationCount;
    if (needed - nAlloc > 0 && vec->m_nGrowSize >= 0)
    {
        s64 nGrowSize = vec->m_nGrowSize;
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (AlignFromRemainder)
            {
                nAlloc = nGrowSize - (needed - 1) % nGrowSize;
                _addcarry_u64(0, nAlloc, needed - 1, &result);
            }
            else
            {
                nAlloc = needed - 1;
                nAlloc -= nAlloc % nGrowSize;
                _addcarry_u64(0, nAlloc, nGrowSize, &result);
            }
            nAlloc = result;
        }
        else
        {
            if (!nAlloc)
                nAlloc = 1;
            if (nAlloc < needed)
            {
                do { nAlloc *= 2; } while (nAlloc < needed);
                _ReadWriteBarrier();
            }
        }
        if (nAlloc < needed)
        {
            if (nAlloc == 0 && needed < 0)
                nAlloc = -1;
            else
            {
                while (nAlloc < needed)
                    nAlloc = (nAlloc + needed) / 2;
            }
        }
        vec->m_nAllocationCount = nAlloc;
        if (vec->m_pMemory)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_14D40B538->Realloc(
                vec->m_pMemory, (size_t)vec->m_nAllocationCount * sizeof(ScriptFuncBinding));
        }
        else
        {
            size_t bytes = (size_t)vec->m_nAllocationCount * sizeof(ScriptFuncBinding);
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_14D40B538->Alloc(bytes);
        }
    }
    ++vec->m_Size;
    InitFuncBinding((ScriptFuncBinding*)((size_t)vec->m_pMemory + (size_t)idx * 104));
    return idx;
}

static FORCEINLINE void AddParam(UtlVectorInt* vec, int paramType)
{
    int idx = vec->m_Size;
    s64 diff = WideOps::ThroughCarry<s64>((s64)(vec->m_Size + 1) - vec->m_nAllocationCount);
    if (diff > 0)
        GrowVectorInt_1401E9C50(vec, diff);
    vec->m_Size = vec->m_Size + 1;
    vec->m_pMemory[idx] = paramType;
}

} // namespace TitanCockpitScriptDesc

using namespace TitanCockpitScriptDesc;

// @decomp va=0x140969ba0 symbol=GetScriptDesc_TitanCockpit status=cleaned name=GetScriptDesc_TitanCockpit subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GetScriptDesc_TitanCockpit()
{
    if (!g_bTitanCockpitScriptRegistered_16A2EAAA8)
    {
        g_bTitanCockpitScriptRegistered_16A2EAAA8 = true;
        g_TitanCockpitScriptDesc_142336BB0.m_pszDescription = "Titan Cockpit";
        g_TitanCockpitScriptDesc_142336BB0.m_pszScriptName = "C_Titan_Cockpit";
        g_TitanCockpitScriptDesc_142336BB0.m_pszClassname = "C_Titan_Cockpit";
        g_TitanCockpitScriptDesc_142336BB0.m_pBaseDesc = &g_BaseScriptDesc_141F2E810;
        g_TitanCockpitScriptDesc_142336BB0.m_pNext = 0;

        {
            int i = AddFuncBindingInline<true>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Returns time spent in cockpit so far.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "GetTimeInCockpit";
            b->m_pszFunction = "Script_GetTimeInCockpit";
            b->m_nFlags = 0;
            b->m_nReturnType = 1;
            b->m_pAdapter = (void*)&Adapter_1409C4540;
        }
        {
            int i = AddFuncBindingInline<false>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Plays an animation sequence by name.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "StartAnimationSequence";
            b->m_pszFunction = "Script_StartAnimationSequence";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Adapter_1409C44E0;
        }
        {
            int i = AddFuncBindingInline<true>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets offset of viewmodel when cockpit is open.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetOpenViewmodelOffset";
            b->m_pszFunction = "Script_SetOpenViewmodelOffset";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C4440;
        }
        {
            int i = AddFuncBindingInline<true>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets offset for interior camera.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetInteriorCameraOffset";
            b->m_pszFunction = "Script_SetInteriorCameraOffset";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 6);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C4340;
        }
        {
            int i = AddFuncBindingInline<false>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets the transparency amount for the cockpit panel. 1 = Transparent, 0 = Opaque";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetCockpitPanelTransparency";
            b->m_pszFunction = "Script_SetCockpitPanelTransparency";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 2);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C42C0;
        }
        {
            int i = AddFuncBindingInline<false>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Clears the transparency amount for the cockpit panel.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ClearCockpitPanelTransparency";
            b->m_pszFunction = "Script_ClearCockpitPanelTransparency";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 5);
            b->m_pAdapter = (void*)&Adapter_1409C4250;
        }
        {
            int i = AddFuncBindingInline<false>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets the chroma amount for the cockpit panel. 1 = Full Chromatic Aberration, 0 = No Chromatic Aberration";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetCockpitPanelChroma";
            b->m_pszFunction = "Script_SetCockpitPanelChroma";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 2);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C41D0;
        }
        {
            int i = AddFuncBindingInline<true>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Clears the chroma amount for the cockpit panel.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ClearCockpitPanelChroma";
            b->m_pszFunction = "Script_ClearCockpitPanelChroma";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 5);
            b->m_pAdapter = (void*)&Adapter_1409C4160;
        }
        {
            int i = AddFuncBindingInline<false>(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets an additional offset XY for the cockpit panel. (-1, -1) to (1, 1)";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetCockpitPanelOffsetXY";
            b->m_pszFunction = "Script_SetCockpitPanelOffsetXY";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C40C0;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets fov of cockpit.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetCockpitFOV";
            b->m_pszFunction = "SetCockpitFOV";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C4050;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Opens the cockpit (Puts it into the world.)";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetIsOpen";
            b->m_pszFunction = "SetIsOpen";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 6);
            b->m_pAdapter = (void*)&Adapter_1409C3FF0;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Returns whether cockpit is open.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "GetIsOpen";
            b->m_pszFunction = "GetIsOpen";
            b->m_nFlags = 0;
            b->m_nReturnType = 6;
            b->m_pAdapter = (void*)&Adapter_1409C3F90;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Sets that the world view is saved off before viewmodels are rendered.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "SetCaptureScreenBeforeViewmodels";
            b->m_pszFunction = "Script_SetCaptureScreenBeforeViewmodels";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 6);
            b->m_pAdapter = (void*)&Adapter_1409C3F30;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_TitanCockpitScriptDesc_142336BB0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Tell code a panel was damaged.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "AddToTitanHudDamageHistory";
            b->m_pszFunction = "AddToTitanHudDamageHistory";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 2);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Adapter_1409C3EB0;
        }
    }
}
