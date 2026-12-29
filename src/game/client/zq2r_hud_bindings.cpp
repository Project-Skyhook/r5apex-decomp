#include <new>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"
#include <intrin.h>

namespace HudScript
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

} // namespace HudScript

using namespace HudScript;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    IMemAlloc* CreateGlobalMemAlloc_140462930(void);
    int AddFuncBindingIdx_140697E40(ScriptFuncVec* vec);
    void EnsureCapacity_140317430(UtlVectorInt* vec, s64 num);
    void GrowVectorInt_1401E9C50(UtlVectorInt* vec, s64 delta);

    extern ScriptClassDesc g_desc_Hud_1423376F0;
    extern bool g_HudRegistered_16A2EC3A4;

    void Hud_HudElement_1409C3C00(void);
    void Hud_GetOrCreateHudElement_1409C3B90(void);
    void Hud_RunAnimationScript_1409C3B30(void);
    void Hud_GetScreenSize_1409C3A60(void);
    void Hud_ToScreenSpace_1409C3990(void);
    void Hud_ToScreenSpaceClamped_1409C38C0(void);
    void Hud_ToScreenSpaceClampedWithBounds_1409C37B0(void);
    void Hud_ToScreenSpaceApproximate_1409C36E0(void);
    void Hud_ClipScreenPositionToBox_1409C3580(void);
    void Hud_ToScreenSpaceApproximateWithBounds_1409C3470(void);
    void Hud_WarpEnable_1409C3420(void);
    void Hud_WarpGlobalSettings_1409C3340(void);
    void Hud_WarpDisable_1409C32F0(void);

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

template <bool AlignFromRemainder, bool indexed = false>
static FORCEINLINE ScriptFuncBinding* AddFuncBindingInline(ScriptFuncVec* vec)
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
    if (indexed)
    {
        size_t offset = size_t(idx) * sizeof(ScriptFuncBinding);
        u64 storage;
        _addcarry_u64(0, 0, u64(vec->m_pMemory), &storage);
        InitFuncBinding(reinterpret_cast<ScriptFuncBinding*>(storage + offset));
        u64 current;
        current = u64(vec->m_pMemory);
        return reinterpret_cast<ScriptFuncBinding*>(current + offset);
    }
    InitFuncBinding(&vec->m_pMemory[idx]);
    return &vec->m_pMemory[idx];
}

static FORCEINLINE void AddParam(UtlVectorInt* vec, int paramType)
{
    int idx = vec->m_Size;
    s64 diff = (s64)(idx + 1) - vec->m_nAllocationCount;
    if (diff > 0)
        GrowVectorInt_1401E9C50(vec, diff);
    vec->m_Size = vec->m_Size + 1;
    vec->m_pMemory[idx] = paramType;
}

// @decomp va=0x14097b720 symbol=RegisterHudScriptBindings status=cleaned name=RegisterHudScriptBindings subsys=hud_and_rui
extern "C" void RegisterHudScriptBindings()
{
    if (!g_HudRegistered_16A2EC3A4)
    {
        g_HudRegistered_16A2EC3A4 = true;
        g_desc_Hud_1423376F0.m_pszDescription = "Hud Control";
        g_desc_Hud_1423376F0.m_pszScriptName = "CHud";
        g_desc_Hud_1423376F0.m_pszClassname = "CClientScriptHud";
        g_desc_Hud_1423376F0.m_pBaseDesc = 0;
        g_desc_Hud_1423376F0.m_pNext = 0;

        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            new (&b->m_pszDescription) const char*("Get a class instance of a named hud element.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "HudElement";
            b->m_pszFunction = "HudElement";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x23;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_HudElement_1409C3C00;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszScriptName = "GetOrCreateHudElement";
            new (&b->m_pszDescription) const char*("Get a class instance of a named hud element.");
            b->m_pszFunction = "ScriptGetOrCreateHudElement";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x23;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_GetOrCreateHudElement_1409C3B90;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Run the specified animation script from hudanimations.txt.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "RunAnimationScript";
            b->m_pszFunction = "RunAnimationScript";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_RunAnimationScript_1409C3B30;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Get the size of the screen in pixels, as an array with two elements.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_pszArgTypes = "";
            b->m_pszScriptName = "GetScreenSize";
            b->m_pszFunction = "GetScreenSize";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_pAdapter = (void*)&Hud_GetScreenSize_1409C3A60;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Convert vector (in world space) to screen coordinates. Returns an array with x, y, and a bool. Bool is false if the coordinate is not on-screen.";
            new (&b->m_pParamTypes) const char*(0);
            b->m_pszScriptName = "ToScreenSpace";
            b->m_pszFunction = "ToScreenSpace_Script";
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpace_1409C3990;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Convert a vector (in world space) to clamped screen coordinates. Returns an array with x and y values. Meant to be followed up with Hud.ClipScreenPositionToBox()";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_pszArgTypes = "vector pos";
            b->m_pszScriptName = "ToScreenSpaceClamped";
            b->m_pszFunction = "ToScreenSpaceClamped";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceClamped_1409C38C0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszScriptName = "ToScreenSpaceClampedWithBounds";
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to clamped screen coordinates. Returns an array with x and y values. Meant to be followed up with Hud.ClipScreenPositionToBox()");
            b->m_pszFunction = "Script_ToScreenSpaceClampedWithBounds";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 3);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceClampedWithBounds_1409C37B0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to coordinates in or on an ellipse on screen giving the player a hint which direction to look to see the target. Returns an array with x and y values.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ToScreenSpaceApproximate";
            b->m_pszFunction = "ToScreenSpaceApproximate";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceApproximate_1409C36E0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Given x-y, and left-right-top-bottom boundaries, clamp the X & Y. Returns an array with x and y values.";
            new (&b->m_pParamTypes) const char*(0);
            b->m_pszArgTypes = "int x, int y, int left, int right, int top, int bottom";
            b->m_pszScriptName = "ClipScreenPositionToBox";
            b->m_pszFunction = "ClipScreenPositionToBox";
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 6);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            b->m_pAdapter = (void*)&Hud_ClipScreenPositionToBox_1409C3580;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to coordinates in or on an ellipse on screen giving the player a hint which direction to look to see the target. Returns an array with x and y values.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ToScreenSpaceApproximateWithBounds";
            b->m_pszFunction = "ToScreenSpaceApproximateWithBounds";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 3);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceApproximateWithBounds_1409C3470;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Enable spherical warp distortion.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpEnable";
            b->m_pszFunction = "WarpEnable";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_pAdapter = (void*)&Hud_WarpEnable_1409C3420;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Set global spherical warp settings (xWarp, xScale, yWarp, yScale, viewDist).";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpGlobalSettings";
            b->m_pszFunction = "WarpGlobalSettings";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_WarpGlobalSettings_1409C3340;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Disable spherical warp distortion.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpDisable";
            b->m_pszFunction = "WarpDisable";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_pAdapter = (void*)&Hud_WarpDisable_1409C32F0;
        }
    }
}

