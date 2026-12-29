// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"

// --- Merged from zq2r_color.cpp ---
namespace src_m0 {
namespace ColorCorrectionScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_Script_14D4D9700;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_1406B2BF0();
extern "C" void Callback_1406B2B50();
extern "C" void Callback_1406B2AD0();
extern "C" void Callback_1406B2A60();
extern "C" void Callback_1406B29C0();
extern "C" void Callback_1406B2910();
extern "C" void Callback_1406B2850();
extern "C" void Callback_1406B2770();
extern "C" void Callback_1406B26D0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

template<bool NarrowIndex = false>
static FORCEINLINE void Append(Arguments& args, int value)
{
    s64 index = args.count;
    s64 extra = s64(int(index) + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    if (NarrowIndex)
        args.memory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(int(index)))] = value;
    else
        args.memory[index] = value;
}
}

// @decomp va=0x1405ac130 symbol=RegisterColorCorrectFunctions status=cleaned name=RegisterColorCorrectFunctions subsys=physics
extern "C" DECOMP_NOINLINE void RegisterColorCorrectFunctions()
{
    using namespace ColorCorrectionScript;
    void* vm = g_Script_14D4D9700;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates a new color-correction layer, returns an index for use in other functions. Can be used immediately.";
        entry.name = "ColorCorrection_Register";
        entry.native = "ScriptColorCorrection_LoadSync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1406B2BF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates a new color-correction layer, returns an index for use in other functions. Must not use until `ColorCorrection_PollAsync` returns true.";
        entry.name = "ColorCorrection_LoadAsync";
        entry.native = "ScriptColorCorrection_LoadAsync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append<true>(entry.args, 34);
        entry.callback = Callback_1406B2B50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true when it is okay to use a handle registered with `ColorCorrection_LoadAsync`.";
        entry.name = "ColorCorrection_PollAsync";
        entry.native = "ScriptColorCorrection_PollAsync";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2AD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Releases a color-correction layer.";
        entry.name = "ColorCorrection_Release";
        entry.native = "ScriptColorCorrection_Release";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2A60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Set color-correction layer to exclusive mode. Weights for other layers will be 1 minus the weight of this layer.";
        entry.name = "ColorCorrection_SetExclusive";
        entry.native = "ScriptColorCorrection_SetExclusive";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 6);
        entry.callback = Callback_1406B29C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets the weight of a color-correction layer. Active layers blend based on relative weights.";
        entry.name = "ColorCorrection_SetWeight";
        entry.native = "ScriptColorCorrection_SetWeight";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 1);
        entry.callback = Callback_1406B2910;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "";
        entry.name = "ColorCorrection_RegisterPhaseShift";
        entry.native = "ScriptColorCorrection_RegisterPhaseShift";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_1406B2850;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "(monitorIndex, ccIndex)";
        entry.name = "ColorCorrection_AssignMonitor";
        entry.native = "ScriptColorCorrection_AssignMonitor";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 5);
        entry.callback = Callback_1406B2770;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "(monitorIndex)";
        entry.name = "ColorCorrection_UnassignMonitor";
        entry.native = "ScriptColorCorrection_UnassignMonitor";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_1406B26D0;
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
