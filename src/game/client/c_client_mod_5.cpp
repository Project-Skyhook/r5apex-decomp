#include "game/client/menu_lookup.h"
// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from sc1_collect_entities.cpp ---
namespace src_m0 {
namespace ScriptEntCollect1
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_list_14233FEF8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    u64 _ea; _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &_ea);
    if (!_ea)
        return;
    Value* instance = GetInstance_1407D9330(entity);
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
} // namespace ScriptEntCollect1

using namespace ScriptEntCollect1;

// @decomp va=0x1408f03e0 symbol=SQ_CollectEntities_1408F03E0 status=cleaned name=sub_1408f03e0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CollectEntities_1408F03E0(VM* vm)
{
    NewArray_141062040(vm, 0);
    u8** items = g_list_14233FEF8.count != 0 ? g_list_14233FEF8.items : nullptr;
    for (int i = 0; i < g_list_14233FEF8.count; ++i)
    {
        u8* entity = items[i];
        if (entity[0x730] == 0)
        {
            Append(vm, entity);
        }
    }
    return Finish(vm, 1);
}
} // namespace src_m0

// --- Merged from sc3_rbtree_new_node_6ba540.cpp ---
namespace src_m1 {
// Engine core: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace Sc3RBTree6BA540
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    s64 value[5];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    s64 capacity;
    s64 growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return u32(it.index) < u32(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, size_t size) = 0;
};
}
using namespace Sc3RBTree6BA540;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void Grow(Tree& list)
{
    s64 step = list.growSize;
    if (step < 0)
        return;
    s64 requested = list.capacity + 1;
    s64 capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                capacity = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) + requested) / 2;
            }
        }
    }

    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        s64 size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        size_t size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1406ba540 symbol=NewTreeNode_1406BA540 status=cleaned name=sub_1406ba540 subsys=client_entities
extern "C" DECOMP_NOINLINE Index NewTreeNode_1406BA540(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    s64 pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)index)) * 56;
    char* p = reinterpret_cast<char*>(tree->memory) + 0x18;
    *reinterpret_cast<s64*>(pos + p) = 0;
    *reinterpret_cast<s64*>(pos + p + 8) = 0;
    *reinterpret_cast<s64*>(pos + p + 16) = 0;
    *reinterpret_cast<int*>(pos + p + 24) = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m1

// --- Merged from sc4_sq_dispatch_str.cpp ---
namespace src_m2 {
// Squirrel script callback dispatcher pushing a single string argument.

namespace SqDispatchStr
{
struct ScriptReference
{
    void** vtable;
    unsigned references;
    void Release()
    {
        if (!(references += -1))
            reinterpret_cast<void (*)(ScriptReference*)>(vtable[1])(this);
    }
};

struct ScriptValue
{
    unsigned type;
    unsigned reserved;
    ScriptReference* reference;
    void Assign(const ScriptValue& value)
    {
        if (value.type & 0x8000000)
            ++value.reference->references;
        if (type & 0x8000000)
        {
            ScriptReference* previous = reference;
            *this = value;
            previous->Release();
        }
        else
        {
            *this = value;
        }
    }
    void Clear()
    {
        const auto previousType = type;
        type = 0x1000001;
        reserved = 0;
        const unsigned referenceFlag = previousType & 0x8000000;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(referenceFlag)) != 0)
        {
            ScriptReference* previous = reference;
            reference = nullptr;
            previous->Release();
        }
        else
        {
            reference = nullptr;
        }
    }
};

struct ScriptSharedState
{
    char pad00[0x4250];
    struct ScriptStack* root;
};

struct ScriptStack
{
    char pad00[0x60];
    ScriptSharedState* shared;
    char pad68[0x10];
    unsigned int top;
    char pad7c[0xc];
    ScriptValue* values;
};

struct ScriptVM
{
    void** vtable;
    ScriptStack* stack;
};

extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" ScriptValue* g_Callback_141722768;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void sq_pushstring_141061A50(ScriptStack*, const char*, int);
extern "C" void CallScript_141055F90(ScriptVM*, int, int);
}
using namespace SqDispatchStr;

// @decomp va=0x140772150 symbol=DispatchScriptCallbackStr_140772150 status=cleaned name=sub_140772150 subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchScriptCallbackStr_140772150(const char* text)
{
    if (!g_Callback_141722768)
        return;

    ScriptStack* stack = g_ScriptVM_14D4D9700->stack->shared->root;
    ScriptValue value = *g_Callback_141722768;
    const auto referenceFlag = value.type & 0x8000000;
    if (referenceFlag)
        ++value.reference->references;

    const unsigned callbackIndex = stack->top++;
    stack->values[callbackIndex].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    const auto index = stack->top;
    stack->top = index + 1;
    ScriptValue* slot = &stack->values[index];
    slot->Assign(g_NullContext_142348B20);
    sq_pushstring_141061A50(stack, text, -1);
    CallScript_141055F90(g_ScriptVM_14D4D9700, 2, 0);
    const unsigned finalIndex = stack->top - 1;
    stack->top = finalIndex;
    stack->values[finalIndex].Clear();
}
} // namespace src_m2

// --- Merged from sc4_sq_menu_bool.cpp ---
namespace src_m3 {
// Client script binding querying a boolean property on a menu panel.

namespace SqMenuBool
{
using namespace ScriptNumeric;

struct SubPanel
{
    void** vtbl;
    bool Query()
    {
        return reinterpret_cast<bool (*)(SubPanel*)>(vtbl[0x138 / 8])(this);
    }
};

struct MenuPanel
{
    u8 pad00[0x3e8];
    SubPanel* sub;
};

extern "C" void SQ_PushBool_141061CD0(VM*, bool);
}
using namespace SqMenuBool;

// @decomp va=0x1407ac330 symbol=SQ_MenuQueryBool_1407AC330 status=cleaned name=sub_1407ac330 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_MenuQueryBool_1407AC330(VM* vm)
{
    Value first = vm->args[1];
    auto* menu = static_cast<MenuPanel*>(FindMenu_1407861B0(first.type == 0x01000001 ? nullptr : &first));
    bool value;
    if (!menu)
        value = false;
    else if (!menu->sub)
        value = false;
    else
        value = menu->sub->Query();
    SQ_PushBool_141061CD0(vm, value);
    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
} // namespace src_m3

// --- Merged from sc6_ragdoll_objectcaps.cpp ---
namespace src_m4 {
// C_ClientRagdoll object capabilities query.
namespace
{
struct Entity
{
    void** methods;
    char pad[0x118 - 8];
    unsigned parent;
    char pad2[0x520 - 0x11c];
    bool flag520;
    char pad3[0x8c4 - 0x521];
    int toggle;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[20]; };
extern "C" Models* g_Global_14D413E20;
extern "C" Entry g_Global_141F33F58[];

static __forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Global_141F33F58[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static __forceinline unsigned ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(char*);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = unsigned (*)(Entity*);

    unsigned caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = (*reinterpret_cast<GetModel**>(reinterpret_cast<char*>(self) + 0x10))[11](reinterpret_cast<char*>(self) + 0x10);
    bool brush = model && reinterpret_cast<ModelType>(g_Global_14D413E20->methods[12])(g_Global_14D413E20, model) == 1;
    if (!brush)
        caps |= 0x80;
    if (self->flag520)
        caps |= 0x400;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[151])(self))
    {
        unsigned inherited = reinterpret_cast<GetCaps>(parent->methods[62])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[151])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}

// @decomp va=0x1405a9b70 symbol=CClientRagdoll_ObjectCaps_1405A9B70 status=cleaned name=C_ClientRagdoll::vfunc_62 subsys=physics
extern "C" __declspec(noinline) unsigned CClientRagdoll_ObjectCaps_1405A9B70(Entity* self)
{
    return ObjectCaps(self) | 0x80000400u;
}
} // namespace src_m4

// --- Merged from sc6_viewmodel_objectcaps.cpp ---
namespace src_m5 {
// Shared client object capabilities.
namespace
{
struct Entity
{
    void** methods;
    char pad[0x118 - 8];
    unsigned parent;
    char pad2[0x520 - 0x11c];
    bool flag520;
    char pad3[0x8c4 - 0x521];
    int toggle;
};
struct Models { void** methods; };
struct Entry { Entity* entity; unsigned serial; char pad[20]; };
extern "C" Models* g_Global_14D413E20;
extern "C" Entry g_Global_141F33F58[];

static __forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Global_141F33F58[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static __forceinline unsigned ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(char*);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = unsigned (*)(Entity*);

    unsigned caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = (*reinterpret_cast<GetModel**>(reinterpret_cast<char*>(self) + 0x10))[11](reinterpret_cast<char*>(self) + 0x10);
    bool brush = model && reinterpret_cast<ModelType>(g_Global_14D413E20->methods[12])(g_Global_14D413E20, model) == 1;
    if (!brush)
        caps |= 0x80;
    if (self->flag520)
        caps |= 0x400;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[151])(self))
    {
        unsigned inherited = reinterpret_cast<GetCaps>(parent->methods[62])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[151])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}

// @decomp va=0x1407bfd70 symbol=CBaseViewModel_ObjectCaps_1407BFD70 status=cleaned name=C_BaseViewModel::vfunc_62 subsys=client_entities
extern "C" __declspec(noinline) unsigned CBaseViewModel_ObjectCaps_1407BFD70(Entity* self)
{
    return ObjectCaps(self) | 0x100u;
}

// @decomp va=0x1407be4d0 symbol=CGameRulesProxy_ObjectCaps_1407BE4D0 status=cleaned name=C_GameRulesProxy::vfunc_62 subsys=client_entities
extern "C" __declspec(noinline) unsigned CGameRulesProxy_ObjectCaps_1407BE4D0(Entity* self)
{
    unsigned caps;
    _addcarry_u32(0, ObjectCaps(self), 0, &caps);
    return caps & ~0x80u;
}
} // namespace src_m5
