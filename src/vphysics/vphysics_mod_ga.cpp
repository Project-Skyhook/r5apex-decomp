// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include "tier1/utl_tree_ops.h"

// --- Merged from zq2r_color.cpp ---
namespace src_m0 {
namespace ColorCorrectionScript
{
extern "C" void* g_Script_14D4D9700;
extern "C" void Callback_1406B2BF0();
extern "C" void Callback_1406B2B50();
extern "C" void Callback_1406B2AD0();
extern "C" void Callback_1406B2A60();
extern "C" void Callback_1406B29C0();
extern "C" void Callback_1406B2910();
extern "C" void Callback_1406B2850();
extern "C" void Callback_1406B2770();
extern "C" void Callback_1406B26D0();

template<bool NarrowIndex = false>
static FORCEINLINE void Append(ScriptRegistration::ParamVec& args, int value)
{
    int index = args.m_Size;
    s64 extra = s64(int(index) + 1) - args.m_Memory.m_nAllocationCount;
    if (extra > 0)
        UtlMem4_Grow(&args, extra);
    args.m_Size++;
    if (NarrowIndex)
        args.m_Memory.m_pMemory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(int(index)))] = value;
    else
        args.m_Memory.m_pMemory[index] = value;
}
}

// @decomp va=0x1405ac130 symbol=RegisterColorCorrectFunctions status=cleaned name=RegisterColorCorrectFunctions subsys=physics
extern "C" DECOMP_NOINLINE void RegisterColorCorrectFunctions()
{
    using namespace ColorCorrectionScript;
    void* vm = g_Script_14D4D9700;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Creates a new color-correction layer, returns an index for use in other functions. Can be used immediately.";
        entry.m_pszScriptName = "ColorCorrection_Register";
        entry.m_pszFunction = "ScriptColorCorrection_LoadSync";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        Append<true>(entry.m_ParamVec, 34);
        entry.m_pAdapter = (void*)&Callback_1406B2BF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Creates a new color-correction layer, returns an index for use in other functions. Must not use until `ColorCorrection_PollAsync` returns true.";
        entry.m_pszScriptName = "ColorCorrection_LoadAsync";
        entry.m_pszFunction = "ScriptColorCorrection_LoadAsync";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        Append<true>(entry.m_ParamVec, 34);
        entry.m_pAdapter = (void*)&Callback_1406B2B50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns true when it is okay to use a handle registered with `ColorCorrection_LoadAsync`.";
        entry.m_pszScriptName = "ColorCorrection_PollAsync";
        entry.m_pszFunction = "ScriptColorCorrection_PollAsync";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_1406B2AD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Releases a color-correction layer.";
        entry.m_pszScriptName = "ColorCorrection_Release";
        entry.m_pszFunction = "ScriptColorCorrection_Release";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_1406B2A60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Set color-correction layer to exclusive mode. Weights for other layers will be 1 minus the weight of this layer.";
        entry.m_pszScriptName = "ColorCorrection_SetExclusive";
        entry.m_pszFunction = "ScriptColorCorrection_SetExclusive";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 5);
        Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_1406B29C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets the weight of a color-correction layer. Active layers blend based on relative weights.";
        entry.m_pszScriptName = "ColorCorrection_SetWeight";
        entry.m_pszFunction = "ScriptColorCorrection_SetWeight";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 5);
        Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_1406B2910;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "";
        entry.m_pszScriptName = "ColorCorrection_RegisterPhaseShift";
        entry.m_pszFunction = "ScriptColorCorrection_RegisterPhaseShift";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 34);
        entry.m_pAdapter = (void*)&Callback_1406B2850;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "(monitorIndex, ccIndex)";
        entry.m_pszScriptName = "ColorCorrection_AssignMonitor";
        entry.m_pszFunction = "ScriptColorCorrection_AssignMonitor";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 5);
        Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_1406B2770;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "(monitorIndex)";
        entry.m_pszScriptName = "ColorCorrection_UnassignMonitor";
        entry.m_pszFunction = "ScriptColorCorrection_UnassignMonitor";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_1406B26D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_m0

// --- Merged from zqrd_purge_tree.cpp ---
namespace src_m1 {
namespace PhysicsTreeStorage
{
using namespace UtlTree;
using Tree = CUtlRBTree<u16, 24>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Sentinel
{
    u16 left, right, parent, color;

    Sentinel()
    {
        _ReadWriteBarrier();
        left = 0xffff;
        right = 0xffff;
        parent = 0xffff;
        color = 1;
    }
};

static FORCEINLINE RBNode<u16, 24>* Links(Tree* tree, u16 index)
{
    static Sentinel invalid;
    if (index != 0xffff)
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

inline void RemoveAllNodes(Tree* tree)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = index >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        unsigned current = index;
        if (index < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            tree->m_pElements[current].m_Right = tree->m_FirstFree;
            tree->m_pElements[current].m_Left = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}
using namespace PhysicsTreeStorage;

// @decomp va=0x1405a03d0 symbol=Physics_PurgeTree_1405A03D0 status=cleaned name=Physics_PurgeTree subsys=physics
extern "C" __declspec(noinline) void Physics_PurgeTree_1405A03D0(Tree* tree)
{
    RemoveAllNodes(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_m1
