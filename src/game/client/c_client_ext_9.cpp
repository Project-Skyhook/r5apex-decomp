// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <emmintrin.h>
#include <string.h>

// --- Merged from ce5_tree_unlink_next_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: TreeUnlink.
// ---------------------------------------------------------------------------

namespace ClientTreeLinks
{
struct Node
{
    u16 left, right, parent, color;
    byte value[24];
};
struct Tree
{
    void* compare;
    Node* nodes;
    byte storage[16];
    u16 root;
};
constexpr u16 Invalid = 0xffff;

extern "C" const Node* Links_1407B6C50(Tree*, u16);
extern "C" void RemoveRebalance_1407B6D00(Tree*, u16);

static FORCEINLINE void Set_parent(Tree* tree, u16 index, u16 value)
{
    reinterpret_cast<Node*>(index * sizeof(Node) + reinterpret_cast<byte*>(tree->nodes))->parent = value;
}
static FORCEINLINE void Set_right(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].right = value;
}
static FORCEINLINE void Set_left(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].left = value;
}
static FORCEINLINE void Set_color(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].color = value;
}

static FORCEINLINE void ReplaceChild(Tree* tree, u16 oldIndex, u16 newIndex)
{
    if (oldIndex != tree->root)
    {
        if (Links_1407B6C50(tree, Links_1407B6C50(tree, oldIndex)->parent)->left == oldIndex)
            tree->nodes[Links_1407B6C50(tree, oldIndex)->parent].left = newIndex;
        else
            tree->nodes[Links_1407B6C50(tree, oldIndex)->parent].right = newIndex;
    }
    else
        tree->root = newIndex;
}

// @decomp va=0x1407b4570 symbol=TreeUnlink_1407B4570 status=cleaned name=TreeUnlink subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeUnlink_1407B4570(Tree* tree, u16 index)
{
    if (index == Invalid)
        return;

    u16 successor;
    if (Links_1407B6C50(tree, index)->left == Invalid || Links_1407B6C50(tree, index)->right == Invalid)
        successor = index;
    else
    {
        successor = Links_1407B6C50(tree, index)->right;
        while (Links_1407B6C50(tree, successor)->left != Invalid)
            successor = Links_1407B6C50(tree, successor)->left;
    }

    u16 child = Links_1407B6C50(tree, successor)->left != Invalid
        ? Links_1407B6C50(tree, successor)->left : Links_1407B6C50(tree, successor)->right;
    if (child != Invalid)
        Set_parent(tree, child, Links_1407B6C50(tree, successor)->parent);
    ReplaceChild(tree, successor, child);

    u16 color = Links_1407B6C50(tree, successor)->color;
    if (successor != index)
    {
        Set_parent(tree, successor, Links_1407B6C50(tree, index)->parent);
        Set_right(tree, successor, Links_1407B6C50(tree, index)->right);
        Set_left(tree, successor, Links_1407B6C50(tree, index)->left);
        ReplaceChild(tree, index, successor);
        if (Links_1407B6C50(tree, successor)->left != Invalid)
            tree->nodes[Links_1407B6C50(tree, successor)->left].parent = successor;
        if (Links_1407B6C50(tree, successor)->right != Invalid)
            {
            u64 offset = sizeof(Node) * Links_1407B6C50(tree, successor)->right;
            auto node = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<u64>(tree->nodes));
            node->parent = successor;
        }
        Set_color(tree, successor, Links_1407B6C50(tree, index)->color);
    }

    if (child != Invalid && color == 1)
        RemoveRebalance_1407B6D00(tree, child);
}
}
} // namespace src_u0

// --- Merged from ce5_ui_bindings_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetCodeTopology, SetDrawGroup, PlayBinkChannel, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientUiBindings
{
using namespace ScriptBinding;
struct Panel { byte data[6]; u8 group; byte reserved[33]; };
extern "C" void* GetTopology_140720DC0(VM*, int);
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void RemovePanel_14071C580(unsigned);
extern "C" void InsertPanel_14071C470(unsigned);
extern "C" void* g_Topologies_164708D00[];
extern "C" Panel g_Panels_1646E4680[];
extern "C" const char g_InvalidCategory_141409020[];
extern "C" const char g_InvalidGroup_141408A60[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* g_Engine_14D415040;
extern "C" void* g_Video_14D40B2F0;

static FORCEINLINE int Integer(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

static FORCEINLINE int FinishUI(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1407a3f70 symbol=SetCodeTopology_1407A3F70 status=cleaned name=SetCodeTopology subsys=client_entities
extern "C" DECOMP_NOINLINE int SetCodeTopology_1407A3F70(VM* vm)
{
    void* topology = GetTopology_140720DC0(vm, 1);
    int result;
    if (!topology)
        result = -1;
    else
    {
        int index = Integer(vm->args[2]);
        if (unsigned(index) >= 1)
        {
            ScriptError_1408DDB70(g_InvalidCategory_141409020, index, 1);
            result = -1;
        }
        else
        {
            g_Topologies_164708D00[index] = topology;
            result = 0;
        }
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407a44b0 symbol=SetDrawGroup_1407A44B0 status=cleaned name=SetDrawGroup subsys=client_entities
extern "C" DECOMP_NOINLINE int SetDrawGroup_1407A44B0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    int group = Integer(vm->args[2]);
    int result;
    if (unsigned(group - 2) >= 6)
    {
        ScriptError_1408DDB70(g_InvalidGroup_141408A60, group);
        result = -1;
    }
    else
    {
        unsigned index = handle & 0xfff;
        RemovePanel_14071C580(index);
        g_Panels_1646E4680[index].group = u8(group);
        InsertPanel_14071C470(index);
        result = 0;
    }
    return FinishUI(vm, result);
}

// @decomp va=0x1407aebb0 symbol=PlayBinkChannel_1407AEBB0 status=cleaned name=PlayBinkChannel subsys=client_entities
extern "C" DECOMP_NOINLINE int PlayBinkChannel_1407AEBB0(VM* vm)
{
    const Value* args = vm->args;
    float volume = args[4].type == 0x5000004 ? args[4].number : float(args[4].integer);
    int loop = args[3].integer;
    int channel = Integer(args[1]);
    const char* path = args[2].stringObject + 0x40;
    if (unsigned(channel) > 9)
        ScriptError_1408DDB70("Bink channel %i invalid. ID must be in the range 0 - %u\n", channel, 9);
    else
    {
        using Play = void (*)(void*, int, const char*, bool, float);
        (*static_cast<Play**>(g_Video_14D40B2F0))[0x88 / 8](g_Video_14D40B2F0, channel, path, loop != 0, volume);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407afe30 symbol=HasEntitlement_1407AFE30 status=cleaned name=HasEntitlement subsys=client_entities
extern "C" DECOMP_NOINLINE int HasEntitlement_1407AFE30(VM* vm)
{
    using Count = unsigned (*)(void*);
    using Query = bool (*)(void*, int);
    int index = Integer(vm->args[1]);
    s64 count = (*static_cast<Count**>(g_Engine_14D415040))[0xe8 / 8](g_Engine_14D415040);
    bool result;
    if (index >= 0 && s64(index) < count)
        result = (*static_cast<Query**>(g_Engine_14D415040))[0xf0 / 8](g_Engine_14D415040, index);
    else
    {
        ScriptError_1408DDB70("Only 0-%d entitlements currently supported by code.", count);
        result = false;
    }
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
}
} // namespace src_u1

// --- Merged from ce5_ui_frame_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: VScriptUiFrame.
// ---------------------------------------------------------------------------

namespace ClientUiFrame
{
struct VM { byte data[0x30]; u32 tick; };
struct Engine;
struct EngineMethods
{
    void* reserved[0x618/8];
    bool (*inGame)(Engine*);
    void* other;
    bool (*connected)(Engine*);
};
struct Engine { EngineMethods* methods; };
struct Listener
{
    virtual void Reserved() = 0;
    virtual void Update() = 0;
    bool active;
    Listener* next;
};

extern "C" bool g_Initialized_14D415267;
extern "C" void InitializeUi_1407A08B0();
extern "C" VM* g_UiVM_14D4151F0;
extern "C" VM* g_ClientVM_14D4D9700;
extern "C" Engine* g_Engine_14D415040;
extern "C" Listener* g_Listeners_14D4E6D00;
extern "C" void UpdateInput_1409A7770(int);
extern "C" volatile int g_Event_14D433B38;
extern "C" void* g_ClientCallback_141722208;
extern "C" int g_MenuCount_1647B5698;
extern "C" bool g_Blocked_14D46CBD9;
extern "C" void* g_MenuCallback_14171FF88;
extern "C" void* g_UiCallback_14171FFC8;
extern "C" void CallScript_141055BF0(VM*, void*, void*, int, void*, void*);
extern "C" void UpdateVm_140783F20(VM*);
extern "C" double GetTime_140466C00();
extern "C" u32 GetTick_140466C70();
extern "C" void RunFrame_14104C2B0(VM*, float);

static FORCEINLINE bool Connected()
{
    return g_Engine_14D415040->methods->connected(g_Engine_14D415040);
}

static FORCEINLINE bool InGame()
{
    return g_Engine_14D415040->methods->inGame(g_Engine_14D415040);
}

static FORCEINLINE void Notify(void* callback)
{
    if (callback)
        CallScript_141055BF0(g_UiVM_14D4151F0, callback, nullptr, 0, nullptr, nullptr);
}

static FORCEINLINE void Dispatch()
{
    if (!g_Event_14D433B38)
        return;
    int event = g_Event_14D433B38;
    g_Event_14D433B38 = 0;
    switch (event)
    {
    case 1:
        if (!Connected() || InGame())
            Notify(g_UiCallback_14171FFC8);
        break;
    case 2:
    case 3:
        if (InGame() && g_MenuCount_1647B5698 <= 0 && !g_Blocked_14D46CBD9)
            Notify(g_MenuCallback_14171FF88);
        break;
    case 4:
        if (InGame() && g_MenuCount_1647B5698 > 0 && !g_Blocked_14D46CBD9)
            Notify(g_MenuCallback_14171FF88);
        break;
    case 5:
        if (InGame() && g_ClientVM_14D4D9700 && g_ClientCallback_141722208)
            CallScript_141055BF0(g_ClientVM_14D4D9700, g_ClientCallback_141722208, nullptr, 0, nullptr, nullptr);
        break;
    }
}

// @decomp va=0x1407a0cf0 symbol=VScriptUiFrame_1407A0CF0 status=cleaned name=VScriptUiFrame subsys=client_entities
extern "C" DECOMP_NOINLINE void VScriptUiFrame_1407A0CF0()
{
    if (!g_Initialized_14D415267)
        InitializeUi_1407A08B0();
    if (!g_UiVM_14D4151F0)
        return;
    if (!Connected())
    {
        for (Listener* it = g_Listeners_14D4E6D00; it; it = it->next)
            if (it->active)
                it->Update();
    }
    UpdateInput_1409A7770(0);
    Dispatch();
    UpdateVm_140783F20(g_UiVM_14D4151F0);
    float time = float(GetTime_140466C00());
    u32 tick = GetTick_140466C70();
    VM* vm = g_UiVM_14D4151F0;
    vm->tick = tick;
    RunFrame_14104C2B0(vm, time);
}
}
} // namespace src_u2

// --- Merged from ce5_ui_message_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetClientMessage.
// ---------------------------------------------------------------------------

namespace ClientUiMessage
{
using namespace ScriptBinding;
struct MessageQueue;
struct QueueMethods
{
    void* reserved[0xc78/8];
    int (*GetMessage)(MessageQueue*, const char**);
    void (*Acknowledge)(MessageQueue*, int);
};
struct MessageQueue { QueueMethods* methods; };

extern "C" MessageQueue* g_Queue_14D415040;
extern "C" int g_Struct_1422D9D98, g_Id_1422E28A0, g_Text_1422DCB38;
extern "C" void SQ_NewStruct_141063280(VM*, int);
extern "C" void SQ_SetField_1410633B0(VM*, int);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

// @decomp va=0x1407a78b0 symbol=GetClientMessage_1407A78B0 status=cleaned name=GetClientMessage subsys=client_entities
extern "C" DECOMP_NOINLINE int GetClientMessage_1407A78B0(VM* vm)
{
    const char* text;
    int id = g_Queue_14D415040->methods->GetMessage(g_Queue_14D415040, &text);
    SQ_NewStruct_141063280(vm, g_Struct_1422D9D98);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = id;
    PushValue(vm, result);
    SQ_SetField_1410633B0(vm, g_Id_1422E28A0);
    SQ_PushString_141061A50(vm, text, -1);
    SQ_SetField_1410633B0(vm, g_Text_1422DCB38);
    g_Queue_14D415040->methods->Acknowledge(g_Queue_14D415040, id);
    return Finish(vm, 1);
}
}
} // namespace src_u3

// --- Merged from ce5_ui_value_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetUiValue.
// ---------------------------------------------------------------------------

namespace ClientUiValue
{
using namespace ScriptBinding;
extern "C" Value g_UiValue_14D46CDE0;

// @decomp va=0x1407a73a0 symbol=GetUiValue_1407A73A0 status=cleaned name=GetUiValue subsys=client_entities
extern "C" DECOMP_NOINLINE int GetUiValue_1407A73A0(VM* vm)
{
    Value value = g_UiValue_14D46CDE0;
    if (g_UiValue_14D46CDE0.type & 0x08000000)
        ++g_UiValue_14D46CDE0.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (value.type & 0x08000000)
        ++value.object->refs;
    ReplaceSlot(slot, value);
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
    return Finish(vm, 1);
}
}
} // namespace src_u4

// --- Merged from ce5_user_lookup_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptFindUser.
// ---------------------------------------------------------------------------

namespace ClientUserLookup
{
using namespace ScriptBinding;
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" int FindUser_14078D2D0(VM*, const char*, u64, void*);
extern "C" byte g_Users_14D4E7368[];

static DECOMP_NOINLINE u64 ParseUserId_14047C4B0(const char* text)
{
    u64 id = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        while (*text)
        {
            char c = *text++;
            if (c >= '0' && c <= '9')
                id = id * 16 + c - '0';
            else if (c >= 'a' && c <= 'f')
                id = id * 16 + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                id = id * 16 + c - 'A' + 10;
            else
                break;
        }
    }
    else if (text[0] == 39)
        return text[1];
    else
    {
        while (*text >= '0' && *text <= '9')
            id = id * 10 + *text++ - '0';
    }
    return id;
}

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}

static FORCEINLINE int Lookup(VM* vm)
{
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        SQ_ReportError_1408DDB70("Function takes 2 parameters - hardware and uid");
        return 0;
    }
    Value type;
    const char* hardware;
    if (!StringAt(vm, 1, hardware, type) || !hardware[0])
    {
        SQ_ReportError_1408DDB70("First parameter should be hardware name");
        return 0;
    }
    const char* uid;
    if (!StringAt(vm, 2, uid, type))
    {
        SQ_ReportError_1408DDB70("Second parameter should be the userId");
        return 0;
    }
    u64 id = ParseUserId_14047C4B0(uid);
    if (!id)
        return 0;
    return FindUser_14078D2D0(vm, hardware, id, g_Users_14D4E7368);
}

// @decomp va=0x1407a79c0 symbol=ScriptFindUser_1407A79C0 status=cleaned name=ScriptFindUser subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptFindUser_1407A79C0(VM* vm)
{
    int result = Lookup(vm);
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
} // namespace src_u5

// --- Merged from ce5_vector_append_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector<T> growth and insertion instantiations
// ---------------------------------------------------------------------------

struct IMemAlloc_Client20
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_Client20* g_pMemAlloc;
extern "C" IMemAlloc_Client20* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_Client20* GetMemAlloc_Client20()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_Client20
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client20()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client20()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_Client20
{
    UtlMem64_Client20<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem20_Client20 { u32 data[5]; };

// @decomp va=0x1407a1ea0 symbol=UtlVec20_AddToTail_7A1EA0 status=cleaned name=UtlVec20_AddToTail subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UtlVec20_AddToTail_7A1EA0(UtlVec64_Client20<0x14>* pVec, const Elem20_Client20* __restrict pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    Elem20_Client20* pDst = reinterpret_cast<Elem20_Client20*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x14);
    *pDst = *pSrc;
    return elem;
}
} // namespace src_u6

// --- Merged from ce5_vscript_ui_term_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: VScriptUITerm.
// ---------------------------------------------------------------------------

namespace ClientUiShutdown
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    ~Storage()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Table;
struct Callbacks;
struct UiVM;
extern "C" void ClearTable_14105AEB0(Table*);
extern "C" void ClearCallbacks_14105AFC0(Callbacks*);
extern "C" void Shutdown_141055290(UiVM*);

struct Table
{
    u64 count;
    Storage storage;
    byte data[0x18];
    ~Table() { ClearTable_14105AEB0(this); }
};
struct Callbacks
{
    u64 count;
    Storage storage;
    ~Callbacks() { ClearCallbacks_14105AFC0(this); }
};
struct UiVM
{
    byte data[0x38];
    int context;
    int reserved;
    Table table;
    Callbacks callbacks;
    byte pad[0x348-0x98];
    ~UiVM() { Shutdown_141055290(this); }
};
static_assert(sizeof(UiVM) == 0x348, "UiVM size");

extern "C" UiVM* g_UiVM_14D4151F0;
extern "C" bool g_Initialized_14D415267;
extern "C" void CallScript_1410559F0(UiVM*, const char*);
extern "C" void Unregister_1408DDEF0(UiVM*, void*, int);
extern "C" void Disconnect_140783720(UiVM*);
extern "C" void ClearUi_14098E560(void*);
extern "C" byte g_Callbacks_14171FF30[];
extern "C" int g_State_14D4D96B8[];
extern "C" void* g_Ui_14D423B18;

// @decomp va=0x1407a0b90 symbol=VScriptUITerm_1407A0B90 status=cleaned name=VScriptUITerm subsys=client_entities
extern "C" DECOMP_NOINLINE void VScriptUITerm_1407A0B90(bool notify)
{
    if (!g_UiVM_14D4151F0)
        return;
    if (notify)
        CallScript_1410559F0(g_UiVM_14D4151F0, "UICodeCallback_UIShutdown");
    Unregister_1408DDEF0(g_UiVM_14D4151F0, g_Callbacks_14171FF30, 50);
    Disconnect_140783720(g_UiVM_14D4151F0);
    g_State_14D4D96B8[g_UiVM_14D4151F0->context] = 0;
    ClearUi_14098E560(g_Ui_14D423B18);
    delete g_UiVM_14D4151F0;
    g_UiVM_14D4151F0 = nullptr;
    g_Initialized_14D415267 = false;
}
}
} // namespace src_u7

// --- Merged from ce6_basemod_destroy.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModFrame_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Child;
struct KeyValues;
struct KeyValuesSystem;
struct Allocator;
struct ChildMethods {
    void* pad00[0x128 / 8];
    void (*Release)(Child*, unsigned int);
};
struct KeyValuesMethods {
    void* pad00[2];
    void (*Free)(KeyValuesSystem*, KeyValues*);
};
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct Child { ChildMethods* methods; };
struct KeyValuesSystem { KeyValuesMethods* methods; };
struct Allocator { AllocatorMethods* methods; };
struct Buffer {
    void* volatile storage;
    int64 capacity;
    int64 growth;
    int size;
};
struct Panel {
    const void* vtable;
    byte pad008[0x3c0 - 8];
    Child* child;
    byte pad3c8[0x438 - 0x3c8];
    Buffer conditions;
    byte pad458[0x6e8 - 0x458];
    KeyValues* settings;
    Buffer actions;
};

extern "C" const byte g_DialogVtable_141485C48[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" void KeyValues_Destroy_140473210(KeyValues*);
extern "C" void DestroyActions_140950270(Buffer*);
extern "C" void Frame_Destroy_1404A4CD0(Panel*);

static FORCEINLINE void ClearStorage(Buffer& buffer, int64 empty) {
    if (void* data = buffer.storage) {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            data = buffer.storage;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
        buffer.storage = nullptr;
    }
    buffer.capacity = empty;
}

static FORCEINLINE void DestroyBuffer(Buffer& buffer, int64 empty) {
    buffer.size = static_cast<int>(empty);
    if (buffer.growth >= empty) {
        ClearStorage(buffer, empty);
        if (buffer.growth >= empty) {
            ClearStorage(buffer, empty);
        }
    }
}
}

// @decomp va=0x140927660 symbol=BaseModFrame_Destroy status=cleaned name=BaseModFrame_Destroy subsys=client_entities
extern "C" void BaseModFrame_Destroy(Panel* panel) {
    panel->vtable = g_DialogVtable_141485C48;
    if (Child* child = panel->child) {
        child->methods->Release(child, 1);
    }
    if (KeyValues* settings = panel->settings) {
        KeyValues_Destroy_140473210(settings);
        g_KeyValues_141F105C0.methods->Free(&g_KeyValues_141F105C0, settings);
    }
    Buffer& actions = panel->actions;
    const int64 empty = 0;
    panel->settings = nullptr;
    DestroyActions_140950270(&actions);
    DestroyBuffer(actions, empty);
    DestroyBuffer(panel->conditions, empty);
    Frame_Destroy_1404A4CD0(panel);
}
} // namespace src_u8

// --- Merged from ce6_basemod_panel_destroy.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModPanel_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Registry;
struct Surface;
struct VideoSystem;
struct Allocator;
struct DrawSurface;
struct GameUI;
struct PanelMethods {
    void* pad00[0x2b0 / 8];
    void (*MarkForDeletion)(Panel*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct VideoMethods {
    void* pad00[0x48 / 8];
    void (*Destroy)(VideoSystem*, uint16);
};
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct DrawMethods {
    void* pad00[0x578 / 8];
    void (*ReleaseTexture)(DrawSurface*, int);
};
struct Panel { PanelMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct VideoSystem { VideoMethods* methods; };
struct Allocator { AllocatorMethods* methods; };
struct DrawSurface { DrawMethods* methods; };
struct Buffer {
    void* data;
    uint64 capacity;
    int64 allocationFlags;
    uint64 size;
};
struct GameUI {
    const void* volatile vtable;
    byte pad008[0x2dc - 8];
    uint16 video;
    byte pad2de[0x2fc - 0x2de];
    bool videoUnavailable;
    byte pad2fd[0x328 - 0x2fd];
    volatile int64 window;
    byte pad330[0x364 - 0x330];
    int backgroundTexture;
    int logoTexture;
    byte pad36c[0x380 - 0x36c];
    Buffer labels;
    byte pad3a0[0x3b8 - 0x3a0];
    Buffer weights;
};

extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" VideoSystem* g_VideoSystem_14D40B2F0;
extern "C" DrawSurface* g_DrawSurface_14D40B3B0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_BaseModPanelMethods_1414878B8[];
extern "C" GameUI* g_GameUI_14D4DCFE8;
extern "C" void Panel_Destroy_14049E930(GameUI*);

static FORCEINLINE Panel* PanelForHandle(int64 handle) {
    if (handle == -1)
        return nullptr;
    void* panel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!panel)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panel, g_ClientModule_167F4FAF0);
}
static FORCEINLINE void Clear(Buffer& buffer, uint64 empty) {
    buffer.size = empty;
    if (buffer.allocationFlags >= static_cast<int64>(empty)) {
        void* data = buffer.data;
        if (data) {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator) {
                allocator = GetAllocator_140462930();
                data = buffer.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
            buffer.data = nullptr;
        }
        buffer.capacity = empty;
    }
}
}

// @decomp va=0x14092a870 symbol=BaseModPanel_Destroy status=cleaned name=BaseModPanel_Destroy subsys=client_entities
extern "C" void BaseModPanel_Destroy(GameUI* ui) {
    ui->vtable = g_BaseModPanelMethods_1414878B8;
    const uint64 empty = 0;
    if (PanelForHandle(ui->window)) {
        // Resolve the handle again after the registry and surface callbacks.
        Panel* panel;
        const int64 handle = ui->window;
        void* panelHandle;
        if (handle != -1 && (panelHandle = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle))) {
            panel = g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panelHandle, g_ClientModule_167F4FAF0);
        } else {
            panel = nullptr;
        }
        panel->methods->MarkForDeletion(panel);
        ui->window = -1;
    }
    const uint16 video = ui->video;
    g_GameUI_14D4DCFE8 = nullptr;
    if (video != 0xffff) {
        VideoSystem* system = g_VideoSystem_14D40B2F0;
        ui->video = 0xffff;
        system->methods->Destroy(system, video);
    }
    const int background = ui->backgroundTexture;
    ui->videoUnavailable = false;
    if (background != -1) {
        g_DrawSurface_14D40B3B0->methods->ReleaseTexture(g_DrawSurface_14D40B3B0, background);
        ui->backgroundTexture = -1;
    }
    const int logo = ui->logoTexture;
    if (logo != -1) {
        g_DrawSurface_14D40B3B0->methods->ReleaseTexture(g_DrawSurface_14D40B3B0, logo);
        ui->logoTexture = -1;
    }
    Clear(ui->weights, empty);
    Clear(ui->labels, empty);
    Panel_Destroy_14049E930(ui);
}
} // namespace src_u9

// --- Merged from ce6_basemod_safe_areas.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::CBaseModFrame::vfunc_138 (BaseModFrame_PaintSafeAreas).
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct PanelSurface;
struct DrawSurface;
struct PanelMethods { void* (*GetVPanel)(Panel*); };
struct Panel { PanelMethods* methods; };
struct SurfaceMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
};
struct PanelSurface { SurfaceMethods* methods; };
struct DrawMethods {
    void* pad000[0x70 / 8];
    void (*SetColor)(DrawSurface*, int, int, int, int);
    void* pad078[(0x98 - 0x78) / 8];
    void (*Outline)(DrawSurface*, int, int, int, int);
    void* pad0a0[(0x1a8 - 0xa0) / 8];
    void (*GetScreenSize)(DrawSurface*, int*, int*);
};
struct DrawSurface { DrawMethods* methods; };
extern "C" bool g_DrawSafeAreas_14D4DCFCD;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" DrawSurface* g_DrawSurface_14D40B3B0;

static FORCEINLINE void DrawSafeArea(float ratio, int green, int& screenWidth, int& screenHeight,
                                     int& x, int& y, int& width, int& height) {
    const int windowWidth = screenWidth;
    const int windowHeight = screenHeight;
    const int panelX = x;
    const int panelY = y;
    const int left = static_cast<int>(static_cast<float>(windowWidth) * ratio);
    const int top = static_cast<int>(static_cast<float>(windowHeight) * ratio);
    if (left >= panelX && top >= panelY && windowWidth - left <= width - panelX
        && windowHeight - top <= height - panelY) {
        g_DrawSurface_14D40B3B0->methods->SetColor(g_DrawSurface_14D40B3B0, 255, green, 0, 255);
        DrawSurface* surface = g_DrawSurface_14D40B3B0;
        surface->methods->Outline(surface, left - x, top - y, screenWidth - left - x, screenHeight - top - y);
    }
}
}

// @decomp va=0x140928660 symbol=BaseModFrame_PaintSafeAreas status=cleaned name=BaseModUI::CBaseModFrame::vfunc_138 subsys=client_entities
extern "C" void BaseModFrame_PaintSafeAreas(Panel* panel) {
    if (!g_DrawSafeAreas_14D4DCFCD)
        return;
    int screenWidth, screenHeight;
    g_DrawSurface_14D40B3B0->methods->GetScreenSize(g_DrawSurface_14D40B3B0, &screenWidth, &screenHeight);
    int x, y;
    {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->GetPosition(surface, panel->methods->GetVPanel(panel), &x, &y);
    }
    int width, height;
    {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->GetSize(surface, panel->methods->GetVPanel(panel), &width, &height);
    }
    DrawSafeArea(0.05f, 0, screenWidth, screenHeight, x, y, width, height);
    DrawSafeArea(0.075f, 255, screenWidth, screenHeight, x, y, width, height);
}
} // namespace src_u10

// --- Merged from ce6_clear_samples_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClearSamples.
// ---------------------------------------------------------------------------

namespace
{
struct Sample
{
    byte pad[28];
    bool valid;
    int values[6];

    void Reset()
    {
        valid = false;
        values[0] = values[1] = values[2] = values[3] = values[4] = values[5] = 0;
    }
};
struct SampleState
{
    byte pad[0x30];
    byte active;
    byte reserved[27];
    Sample samples[6];
    byte tail[4];
    int count;
};
static_assert(offsetof(SampleState, count) == 0x1a0, "Sample state size");
}

// @decomp va=0x140898f30 symbol=ClearSamples_140898F30 status=cleaned name=ClearSamples subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearSamples_140898F30(SampleState* state)
{
    if (state->count)
    {
        state->samples[0].Reset();
        state->samples[1].Reset();
        state->samples[2].Reset();
        state->samples[3].Reset();
        state->samples[4].Reset();
        state->samples[5].Reset();
    }
    state->count = 0;
    state->active = 0;
}
} // namespace src_u11

// --- Merged from ce6_client_entries.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientState_ResetEntries.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte pad[0x138];
    int revision;
    byte reserved[0x1af4];
    bool updated;
    byte pad2[8];
    bool dirty;
    byte pad3[6];
    bool touched, repeated;
    byte pad4[6];
    bool pending;
};

struct ClientState
{
    byte pad[0x7c];
    int revision;
    byte reserved[0xc0];
    int selected;
    bool active;
    byte pad2[0x7b];
    ClientEntity* entity;
};
extern "C" void UpdateClientEntity_14061F810(ClientEntity*);
extern "C" void ResetClientEntry_14091E100(ClientState*, int);
}

// @decomp va=0x14091d8a0 symbol=ClientState_ResetEntries status=cleaned name=ClientState_ResetEntries subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientState_ResetEntries(ClientState* state)
{
    state->entity->updated = false;
    state->entity->dirty = false;
    state->selected = -1;
    state->active = false;
    state->entity->pending = false;
    state->entity->touched = false;
    state->entity->repeated = false;

    ClientEntity* entity = state->entity;
    UpdateClientEntity_14061F810(entity);
    state->revision = entity->revision;
    for (int slot = 0; slot < 9; ++slot)
        ResetClientEntry_14091E100(state, slot);
}
} // namespace src_u12

// --- Merged from ce6_close_flyout.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CloseFlyout.
// ---------------------------------------------------------------------------

namespace {
struct Menu;
struct Panel;
struct CloseListener;
struct ParentPanel;
struct PanelSurface;
struct MenuMethods {
    void* (*GetVPanel)(Menu*);
    void* pad08[(0x130 - 8) / 8];
    void (*SetVisible)(Menu*, bool);
};
struct PanelMethods {
    void* pad00[0x5e0 / 8];
    void (*OnMenuClosed)(Panel*);
};
struct ParentMethods {
    void* pad00[0x5d8 / 8];
    void (*Refresh)(ParentPanel*);
};
struct ListenerMethods {
    void* pad00;
    void (*OnMenuClosed)(CloseListener*, ParentPanel*);
};
struct SurfaceMethods {
    void* pad00[0x108 / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct Panel { PanelMethods* methods; };
struct ParentPanel {
    ParentMethods* methods;
    byte pad008[0x484 - 8];
    bool menuOpen;
};
struct CloseListener { ListenerMethods* methods; };
struct PanelSurface { SurfaceMethods* methods; };
struct Menu {
    MenuMethods* methods;
    byte pad008[0x2d8 - 8];
    Panel* anchor;
    byte pad2e0[0x2f0 - 0x2e0];
    CloseListener* listener;
};

extern "C" Menu* g_ActiveFlyout_14D4DCFD8;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_MenuParentType_14288DC98[];
extern "C" ParentPanel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);

static FORCEINLINE int ChildCount(Menu* menu) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        return methods->GetChildCount(surface, menu->methods->GetVPanel(menu));
    }
    return 0;
}
}

// @decomp va=0x14093bd40 symbol=CloseFlyout_14093BD40 status=cleaned name=CloseFlyout subsys=client_entities
extern "C" void CloseFlyout_14093BD40(Menu* menu, ParentPanel* parent) {
    g_ActiveFlyout_14D4DCFD8 = nullptr;
    for (int index = 0; index != ChildCount(menu); ++index) {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        void* childHandle = methods->GetChild(surface, menu->methods->GetVPanel(menu), index);
        Panel* child = methods->ResolvePanel(surface, childHandle, g_ClientModule_167F4FAF0);
        child->methods->OnMenuClosed(child);
    }
    if (parent) {
        parent->methods->Refresh(parent);
    }
    menu->methods->SetVisible(menu, false);
    if (CloseListener* listener = menu->listener) {
        listener->methods->OnMenuClosed(listener, parent);
    }
    ParentPanel* anchor = DynamicCast_14119FA5C(menu->anchor, 0, g_PanelType_1428825B0, g_MenuParentType_14288DC98, 0);
    if (anchor && anchor->menuOpen) {
        anchor->menuOpen = false;
    }
}
} // namespace src_u13

// --- Merged from ce6_compare_datacenters.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ComparePing.
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x14092dc70 symbol=ComparePing_14092DC70 status=cleaned name=ComparePing subsys=client_entities
extern "C" DECOMP_NOINLINE int ComparePing_14092DC70(void*, Key* const* left, Key* const* right)
{
    const int firstPing = GetInt(*left, "ping");
    const int secondPing = GetInt(*right, "ping");
    if (firstPing < 0)
        return 1;
    if (secondPing < 0)
        return -1;
    if (firstPing != secondPing)
        return firstPing - secondPing;
    const char* firstName = GetString_140474AE0(*left, "displayName", "");
    const char* secondName = GetString_140474AE0(*right, "displayName", "");
    return strcmp(firstName, secondName);
}
} // namespace src_u14

// --- Merged from ce6_confirmation_key.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::GenericConfirmation::vfunc_128 (Confirmation_OnKeyCode).
// ---------------------------------------------------------------------------

namespace {
struct Confirmation;
struct Surface;
struct GameUI {
    byte pad000[0x34c];
    int inputSlot;
};
struct SurfaceMethods {
    void* pad00[0x338 / 8];
    void (*PlaySound)(Surface*, const char*);
};
struct ConfirmationMethods {
    void* pad00[0x860 / 8];
    void (*Close)(Confirmation*);
    void* pad868[(0x9b0 - 0x868) / 8];
    void* (*GetCloseOverride)(Confirmation*);
};
struct Surface { SurfaceMethods* methods; };
struct Confirmation {
    ConfirmationMethods* methods;
    byte pad008[0x3c9 - 8];
    bool canAccept;
    bool canCancel;
    byte pad3cb[0x748 - 0x3cb];
    void (*accept)();
    byte pad750[0x760 - 0x750];
    void (*cancel)();
};

extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Surface* g_PanelSurface_14D40B3B0;
extern "C" void BaseModFrame_OnKeyCode_140927BE0(Confirmation*, int);

static FORCEINLINE int InputSlot(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) > 193)
        return 0;
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick / 32;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction / 4;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis / 12;
    return 0;
}

static FORCEINLINE int BaseKeyCode(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick % 32 + 115;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction % 4 + 243;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis % 12 + 259;
    return code;
}
}

// @decomp va=0x14093fe40 symbol=Confirmation_OnKeyCode status=cleaned name=BaseModUI::GenericConfirmation::vfunc_128 subsys=client_entities
extern "C" void Confirmation_OnKeyCode(Confirmation* panel, int code) {
    const int joystick = code - 115;
    const int inputSlot = InputSlot(code, joystick);
    const int baseCode = BaseKeyCode(code, joystick);
    g_pGameUI_14D4DCFE8->inputSlot = inputSlot;
    switch (baseCode) {
    case 70:
    case 116:
        if (panel->canCancel) {
            g_PanelSurface_14D40B3B0->methods->PlaySound(g_PanelSurface_14D40B3B0, "UI_Menu_Back");
            if (!panel->methods->GetCloseOverride(panel)) {
                panel->methods->Close(panel);
            }
            if (panel->cancel) {
                panel->cancel();
            }
            return;
        }
        // Fall through to the accept action.
    case 115:
        if (panel->canAccept) {
            g_PanelSurface_14D40B3B0->methods->PlaySound(g_PanelSurface_14D40B3B0, "UI_Menu_Accept");
            if (!panel->methods->GetCloseOverride(panel)) {
                panel->methods->Close(panel);
            }
            if (panel->accept) {
                panel->accept();
            }
        }
        break;
    default:
        BaseModFrame_OnKeyCode_140927BE0(panel, code);
        break;
    }
}
} // namespace src_u15

// --- Merged from ce6_confirmation_scheme_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::GenericConfirmation::ApplySchemeSettings.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    u32 rgba;
    Color() : rgba(0) {}
};
struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* getBorder;
        int (*GetFont)(Scheme*, const char*, bool);
        void* getFontName;
        Color (*GetColor)(Scheme*, const char*, Color);
    }* methods;

    const char* Read(const char* name)
    {
        return methods->GetResourceString(this, name);
    }
};
struct SchemeManager
{
    struct Methods
    {
        void* reserved[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* pad[11];
        int (*CreateTexture)(Surface*, bool);
        void* fonts[107];
        u16 (*GetRuiFont)(Surface*, const char*);
    }* methods;
};
extern "C" SchemeManager* g_Schemes_14D40B3A8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE int Scaled(Scheme* scheme, const char* name)
{
    SchemeManager* manager = g_Schemes_14D40B3A8;
    auto* methods = manager->methods;
    return methods->Scale(manager, ParseInt_1411ADD80(scheme->Read(name)));
}

struct Confirmation
{
    byte pad[0x78d];
    bool dirty;
    int font;
    u16 ruiFont;
    int ruiHeight;
    int textOffset, iconOffset;
};
extern "C" void ApplyBase_140928A40(Confirmation*, Scheme*);
extern "C" void UpdateText_140940290(Confirmation*);
extern "C" void UpdateLayout_140940160(Confirmation*);
}

// @decomp va=0x14093fcb0 symbol=ConfirmationApplyScheme_14093FCB0 status=cleaned name=BaseModUI::GenericConfirmation::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void ConfirmationApplyScheme_14093FCB0(Confirmation* __restrict panel, Scheme* scheme)
{
    ApplyBase_140928A40(panel, scheme);
    auto* methods = scheme->methods;
    panel->font = methods->GetFont(scheme, scheme->Read("ConfirmationDialog.TextFont"), true);
    Surface* surface = g_Surface_14D40B3B0;
    auto* surfaceMethods = surface->methods;
    panel->ruiFont = surfaceMethods->GetRuiFont(surface, scheme->Read("ConfirmationDialog.TextFontRui"));
    panel->ruiHeight = ParseInt_1411ADD80(scheme->Read("ConfirmationDialog.TextFontRuiHeight"));
    panel->textOffset = Scaled(scheme, "ConfirmationDialog.TextOffsetX");
    panel->iconOffset = Scaled(scheme, "ConfirmationDialog.IconOffsetY");
    panel->dirty = true;
    UpdateText_140940290(panel);
    UpdateLayout_140940160(panel);
}
} // namespace src_u16

// --- Merged from ce6_cvar_slider_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CvarSlider_Init.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Slider
{
    Methods* methods;
    byte pad[0x348];
    bool modified;
};
extern "C" void Slider_Init_1404EC620(Slider*, void*, const char*);
extern "C" void SetRange_140922910(Slider*, float, float, const char*, bool);
extern "C" void Moved_140229290();
extern "C" void Apply_1404A8198();
static bool g_Moved_1696E976A;
static bool g_Apply_1696E976B;
extern "C" Methods g_Methods_14147D090;
extern "C" void* Create_140922630();
static bool g_MessagesRegistered_1696E97A1;
static bool g_AnimationsRegistered_1696E97B6;
static bool g_VariablesRegistered_1696E97B4;
}

// @decomp va=0x140922690 symbol=CvarSlider_Init_140922690 status=cleaned name=CvarSlider_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Slider* CvarSlider_Init_140922690(Slider* self)
{
    Slider_Init_1404EC620(self, nullptr, nullptr);
    self->methods = &g_Methods_14147D090;
    if (!g_MessagesRegistered_1696E97A1)
    {
        g_MessagesRegistered_1696E97A1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Slider");
    }

    if (!g_AnimationsRegistered_1696E97B6)
    {
        g_AnimationsRegistered_1696E97B6 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Slider");
    }

    if (!g_VariablesRegistered_1696E97B4)
    {
        g_VariablesRegistered_1696E97B4 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCvarSlider");
        entry->factory = Create_140922630;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Slider");
    }

    Install(g_Moved_1696E976A, "CCvarSlider", "SliderMoved", Moved_140229290);
    Install(g_Apply_1696E976B, "CCvarSlider", "ApplyChanges", Apply_1404A8198);
    SetRange_140922910(self, 0.0f, 1.0f, "", false);
    self->modified = false;
    AddActionSignalTarget_1404C8680(self, self);
    return self;
}
} // namespace src_u17

// --- Merged from ce6_cvar_toggle_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CvarToggle_Create.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)())
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}
struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods;
struct Toggle
{
    Methods* methods;
    byte pad[0x490];
    void* variable;
};
extern "C" void CheckButton_Init_14049A740(Toggle*, void*, const char*, const char*);
extern "C" void Checked_140496C00();
static bool g_Checked_1696E9788;
extern "C" Methods g_Methods_14147D908;
extern "C" void* Create_140923460();
static bool g_MessagesRegistered_1696E97C4;
static bool g_AnimationsRegistered_1696E97C5;
static bool g_VariablesRegistered_1696E9789;
}

// @decomp va=0x140923470 symbol=CvarToggle_Create_140923470 status=cleaned name=CvarToggle_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Toggle* CvarToggle_Create_140923470()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Toggle*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x4a8));
    if (self)
    {
        CheckButton_Init_14049A740(self, nullptr, nullptr, "CvarToggleCheckButton");
        self->methods = &g_Methods_14147D908;
        if (!g_MessagesRegistered_1696E97C4)
        {
            g_MessagesRegistered_1696E97C4 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::CheckButton");
        }

        if (!g_AnimationsRegistered_1696E97C5)
        {
            g_AnimationsRegistered_1696E97C5 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::CheckButton");
        }

        if (!g_VariablesRegistered_1696E9789)
        {
            g_VariablesRegistered_1696E9789 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCvarToggleCheckButton");
            entry->factory = Create_140923460;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::CheckButton");
        }

        Install(g_Checked_1696E9788, "CCvarToggleCheckButton", "CheckButtonChecked", Checked_140496C00);
        self->variable = nullptr;
        AddActionSignalTarget_1404C8680(self, self);
    }
    else
    {
        self = nullptr;
    }
    return self;
}
} // namespace src_u18

// --- Merged from ce6_datacenter_keys.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CDatacenterListPanel::vfunc_128 (DatacenterList_OnKeyCodePressed).
// ---------------------------------------------------------------------------

namespace
{
struct ParentPanel
{
    struct Methods
    {
        void* reserved[128];
        void (*OnKeyCodePressed)(ParentPanel*, int);
    }* methods;
};

struct DatacenterList
{
    struct Methods
    {
        void* reserved[46];
        ParentPanel* (*GetParent)(DatacenterList*);
    }* methods;
};

extern "C" void ListPanel_OnKeyCodePressed_1404B40A0(DatacenterList*, int);
extern "C" void T15_SlotPanel_TickB_92DEF0(DatacenterList*);
}

// @decomp va=0x14092df70 symbol=DatacenterList_OnKeyCodePressed status=cleaned name=CDatacenterListPanel::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void DatacenterList_OnKeyCodePressed(DatacenterList* panel, int key)
{
    switch (key)
    {
    case 64:
    case 115:
        ListPanel_OnKeyCodePressed_1404B40A0(panel, key);
        T15_SlotPanel_TickB_92DEF0(panel);
        break;

    case 70:
    case 116:
    case 121:
    {
        ParentPanel* parent = panel->methods->GetParent(panel);
        parent->methods->OnKeyCodePressed(parent, key);
        break;
    }

    default:
        ListPanel_OnKeyCodePressed_1404B40A0(panel, key);
        break;
    }
}
} // namespace src_u19

// --- Merged from ce6_datacenter_list_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DatacenterListPanel_Create.
// ---------------------------------------------------------------------------

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods
{
    void* (*GetVPanel)(void*);
    void* reserved[89];
    void (*SetScheme)(void*, int);
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
        void* pad[13];
        u16 (*AllocateHandle)(VGui*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
struct Panel
{
    Methods* methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte reserved[0x31f];
    void* entries;
};
extern "C" void ListPanel_Init_1404AED40(Panel*, void*, const char*);
struct SchemeManager
{
    struct Methods
    {
        void* reserved[5];
        int (*GetScheme)(SchemeManager*, const char*);
    }* methods;
};
extern "C" SchemeManager* g_Scheme_14D40B3A8;
extern "C" Methods g_Methods_14148C228;
extern "C" void* Create_14092DAD0();
static bool g_MessagesRegistered_1696E97FC;
static bool g_AnimationsRegistered_1696E9B5B;
static bool g_VariablesRegistered_1696E9B84;
}

// @decomp va=0x14092dae0 symbol=DatacenterListPanel_Create_14092DAE0 status=cleaned name=DatacenterListPanel_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* DatacenterListPanel_Create_14092DAE0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x430));
    if (self)
    {
        ListPanel_Init_1404AED40(self, nullptr, nullptr);
        self->methods = &g_Methods_14148C228;
        if (!g_MessagesRegistered_1696E97FC)
        {
            g_MessagesRegistered_1696E97FC = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::ListPanel");
        }

        if (!g_AnimationsRegistered_1696E9B5B)
        {
            g_AnimationsRegistered_1696E9B5B = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::ListPanel");
        }

        if (!g_VariablesRegistered_1696E9B84)
        {
            g_VariablesRegistered_1696E9B84 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::ListPanel");
        }

        auto* scheme = g_Scheme_14D40B3A8;
        self->entries = nullptr;
        if (scheme->methods->GetScheme(scheme, "basemodui_scheme"))
        {
            auto* methods = self->methods;
            methods->SetScheme(self, g_Scheme_14D40B3A8->methods->GetScheme(g_Scheme_14D40B3A8, "basemodui_scheme"));
        }
        self->options |= 8;
        return self;
    }
    return nullptr;
}
} // namespace src_u20

// --- Merged from ce6_datacenter_settings_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CDatacenterListPanel::ApplySettings.
// ---------------------------------------------------------------------------

namespace
{
struct Panel;
struct PanelMethods
{
    void* (*GetVPanel)(Panel*);
    void* reserved[238];
    void (*AddColumn)(Panel*, int, const char*, const char*, int, int);
    void* unused[11];
    void (*SetSortFunc)(Panel*, int, int (*)(void*, void*, void*));
    void (*SetSortColumn)(Panel*, int);
};
struct Panel
{
    PanelMethods* methods;
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" void BaseApplySettings_1404B5A50(Panel*, void*);
extern "C" int ComparePing_14092DC70(void*, void*, void*);
}

// @decomp va=0x14092de00 symbol=DatacenterApplySettings_14092DE00 status=cleaned name=CDatacenterListPanel::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void DatacenterApplySettings_14092DE00(Panel* panel, void* settings)
{
    BaseApplySettings_1404B5A50(panel, settings);
    panel->methods->AddColumn(panel, 0, "displayName", "#GAMEUI_DATACENTERNAME", 220, 0);
    panel->methods->AddColumn(panel, 1, "ping", "#GAMEUI_DATACENTERPING", 80, 0);
    panel->methods->AddColumn(panel, 2, "loss", "#GAMEUI_DATACENTERLOSS", 180, 0);
    VGui* gui = g_VGui_14D40B3C0;
    VGui::Methods* methods = gui->methods;
    methods->AddTickSignal(gui, panel->methods->GetVPanel(panel), 100);
    panel->methods->SetSortFunc(panel, 1, ComparePing_14092DC70);
    panel->methods->SetSortColumn(panel, 1);
}
} // namespace src_u21

// --- Merged from ce6_dialog_initialize.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Dialog_Initialize.
// ---------------------------------------------------------------------------

namespace {
struct Frame;
struct Geometry;
struct Surface;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
    void* pad08[(0x778 - 8) / 8];
    void (*SetTitle)(Frame*, const wchar_t*, bool, bool, const char*);
    void* pad780;
    void (*GetPreferredSize)(Frame*, int*, int*);
    void* pad790[(0x880 - 0x790) / 8];
    void (*EnableResize)(Frame*, bool);
    void* pad888;
    void (*EnableClose)(Frame*, bool);
    void* pad898;
    void (*EnableMinimize)(Frame*, bool);
    void (*EnableMaximize)(Frame*, bool);
    void (*EnableSystemMenu)(Frame*, bool);
    void (*EnablePin)(Frame*, bool);
    void (*EnableMove)(Frame*, bool);
    void* pad8c8[(0x8f0 - 0x8c8) / 8];
    void (*SetPopup)(Frame*, bool);
    void* pad8f8[(0x9d0 - 0x8f8) / 8];
    const char* (*GetTitleImage)(Frame*);
};
struct GeometryMethods {
    void* pad00[0x58 / 8];
    void (*SetSize)(Geometry*, void*, int, int);
    void (*GetSize)(Geometry*, void*, int*, int*);
};
struct SurfaceMethods {
    void* pad00[0x1a8 / 8];
    void (*GetScreenSize)(Surface*, int*, int*);
    void* pad1b0[(0x380 - 0x1b0) / 8];
    void (*SetPopup)(Surface*, void*, bool);
};
struct Geometry { GeometryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct Frame {
    FrameMethods* methods;
    byte pad008[0x3c0 - 8];
    Frame* child;
    byte pad3c8[3];
    bool ready;
    bool fillsScreen;
    bool pending;
    wchar_t title[1];
};

extern "C" Geometry* g_PanelSurface_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Panel_MakePopup_1404C9710(Frame*);

static FORCEINLINE void GetSize(Frame* frame, int* width, int* height) {
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->GetSize(geometry, frame->methods->GetVPanel(frame), width, height);
}
}

// @decomp va=0x140927990 symbol=Dialog_Initialize status=cleaned name=Dialog_Initialize subsys=client_entities
extern "C" void Dialog_Initialize(Frame* frame) {
    int childWidth, childHeight;
    Frame* child = frame->child;
    child->methods->GetPreferredSize(child, &childWidth, &childHeight);
    const int height = childHeight;
    const int width = childWidth;
    child = frame->child;
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->SetSize(geometry, child->methods->GetVPanel(child), width, height);

    FrameMethods* frameMethods = frame->methods;
    frameMethods->SetTitle(frame, frame->title, false, false, frameMethods->GetTitleImage(frame));
    Panel_MakePopup_1404C9710(frame);
    Surface* surface = g_Surface_14D40B3B0;
    SurfaceMethods* surfaceMethods = surface->methods;
    surfaceMethods->SetPopup(surface, frame->methods->GetVPanel(frame), true);
    frame->methods->SetPopup(frame, true);
    frame->methods->EnableResize(frame, false);
    frame->methods->EnableMove(frame, false);
    frame->methods->EnableMaximize(frame, false);
    frame->methods->EnableSystemMenu(frame, false);
    frame->methods->EnableMinimize(frame, false);
    frame->methods->EnablePin(frame, false);
    frame->methods->EnableClose(frame, false);

    int screenWidth, screenHeight;
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int panelWidth, panelHeight;
    GetSize(frame, &panelWidth, &panelHeight);
    if (panelWidth == screenWidth) {
        int checkWidth, checkHeight;
        GetSize(frame, &checkWidth, &checkHeight);
        if (checkHeight == screenHeight) {
            frame->fillsScreen = true;
        }
    }
    const bool pending = frame->pending;
    frame->ready = true;
    if (pending) {
        frame->pending = false;
    }
}
} // namespace src_u22

// --- Merged from ce6_dialog_settings.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Dialog_ApplySettings.
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Dialog
{
    struct Methods
    {
        void* reserved[315];
        void (*ApplyDialogStyle)(Dialog*);
    }* methods;
    byte pad[0x370];
    void* control;
    byte baseData[0xd8];
    int dialogStyle;
    byte reserved[0x22c];
    int width, height;
};

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);
extern "C" void ApplyBaseSettings_1404A6CC0(Dialog*, Key*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x140929160 symbol=Dialog_ApplySettings status=cleaned name=Dialog_ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void Dialog_ApplySettings(Dialog* dialog, Key* settings)
{
    if (!dialog->width)
        dialog->width = GetInt(settings, "wide");
    if (!dialog->height)
        dialog->height = GetInt(settings, "tall");
    ApplyBaseSettings_1404A6CC0(dialog, settings);
    dialog->dialogStyle = GetInt(settings, "dialogstyle");
    dialog->methods->ApplyDialogStyle(dialog);
    dialog->control = nullptr;
}
} // namespace src_u23
