// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include <intrin.h>
#include "tier0/platform.h"
#include "game/shared/script_vector_getters.h"
#include "vscript/script_numeric.h"
#include <string.h>
#include "tier1/utl_tree_clear.h"

// --- Merged from zqce_script_entity_parameters.cpp ---
namespace src_m0 {
// Client script bindings for entity parameter queries, value updates, and notifications.

namespace ScriptEntityParameters
{
using namespace ScriptBinding;
extern "C" float QueryVector_140874250(void*, const void*, float, float);
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" bool QueryPair_1409C8040(void*, void*, int, int, int);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

static FORCEINLINE int IntArg(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

static FORCEINLINE const void* VectorArg(const Value& value)
{
    return reinterpret_cast<const u8*>(&value) + 4;
}
}
using namespace ScriptEntityParameters;

// @decomp va=0x1408f93a0 symbol=SQ_QueryPair_1408F93A0 status=cleaned name=sub_1408f93a0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1408F93A0(VM* vm)
{
    Value* args = vm->args;
    int z = IntArg(args[5]);
    int y = IntArg(args[4]);
    int x = IntArg(args[3]);
    Value arg = args[2];
    void* second = CastType(vm, &arg, &g_entityClass_141F30CF0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    SQ_PushBool_141061CD0(vm, QueryPair_1409C8040(first, second, x, y, z));
    return Finish(vm, 1);
}

// @decomp va=0x1408fe580 symbol=SQ_QueryVector_1408FE580 status=cleaned name=sub_1408fe580 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryVector_1408FE580(VM* vm)
{
    Value* args = vm->args;
    float second = FloatArg(args[4]);
    float first = FloatArg(args[3]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryVector_140874250(entity, VectorArg(args[2]), first, second);
    return Push(vm, arg);
}
} // namespace src_m0

// --- Merged from zqce_script_entity_query_8fae20.cpp ---
namespace src_m1 {
// Client script binding: reads and pushes a queried entity value.

namespace ClientKeyFields
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace ClientKeyFields;

extern "C" Variant* ReadEntity_14089DF90(Variant*, void*);
extern "C" void* GetEntity_141056980(VM*, Argument*, void*);
extern "C" byte g_EntityClass_141F30CF0;

// @decomp va=0x1408fae20 symbol=ScriptEntityQuery_1408FAE20 status=cleaned name=ScriptEntityQuery subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptEntityQuery_1408FAE20(VM* vm)
{
    Variant result;
    void* entity;
    {
        Argument arg = vm->args[1];
        entity = GetEntity_141056980(vm, &arg, &g_EntityClass_141F30CF0);
    }
    return PushResult(vm, ReadEntity_14089DF90(&result, entity));
}
} // namespace src_m1

// --- Merged from zqce_script_loot_nearby_pos_8efbe0.cpp ---
namespace src_m2 {
// Client script loot nearby pos and script loot nearby player.

using namespace ScriptBinding;
namespace
{
struct Vector { float x, y, z; };
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void GetSurvivalLoot_1408CB560(VM*, u8*, Vector);

static FORCEINLINE int ArgCount(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}
}

// @decomp va=0x1408efbe0 symbol=ScriptLootNearbyPos_1408EFBE0 status=cleaned name=sub_1408efbe0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptLootNearbyPos_1408EFBE0(VM* vm)
{
    int result;
    if (ArgCount(vm) != 5)
    {
        Error_1408DDB70("Wrong number of arguments for GetSurvivalLootNearbyPos. Needs vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos \n");
        result = -1;
    }
    else
    {
        const Value& arg = vm->args[1];
        const Vector* pos = arg.type == 0x40000 ? reinterpret_cast<const Vector*>(&arg.type + 1) : nullptr;
        GetSurvivalLoot_1408CB560(vm, nullptr, *pos);
        result = 1;
    }
    return Finish(vm, result);
}
} // namespace src_m2

// --- Merged from zqce_script_named_fields.cpp ---
namespace src_m3 {
// Client script named key and float lookup helpers.

using namespace ScriptVector;
extern "C" float Read_14088AFC0(const char*);
extern "C" float Read_1408D4770(const char*);
extern "C" int Lookup_1408D4310(const char*, const char*);

// @decomp va=0x1408fc130 symbol=SQ_ReadNamedFloat_1408FC130 status=cleaned name=sub_1408fc130 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1408FC130(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_14088AFC0(name + 0x40);
    return Push(vm, result);
}

// @decomp va=0x1408f4ec0 symbol=SQ_ReadNamedFloat_1408F4EC0 status=cleaned name=sub_1408f4ec0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1408F4EC0(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_1408D4770(name + 0x40);
    return Push(vm, result);
}

// @decomp va=0x1408f53a0 symbol=SQ_LookupKey_1408F53A0 status=cleaned name=sub_1408f53a0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_LookupKey_1408F53A0(VM* vm)
{
    const char* second = vm->args[2].stringObject + 0x40;
    const char* first = vm->args[1].stringObject + 0x40;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Lookup_1408D4310(first, second);
    return Push(vm, result);
}
} // namespace src_m3

// --- Merged from zqce_script_read_fields.cpp ---
namespace src_m4 {
// Client script read weapon, script read setting, script smooth vector, and related helpers.

namespace ClientQueryObject
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, __m128 value)
{
    alignas(16) Variant arg;
    _mm_store_ps(reinterpret_cast<float*>(&arg), value);
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    return PushResult(vm, _mm_loadu_ps(reinterpret_cast<const float*>(result)));
}
}

using namespace ClientQueryObject;

extern "C" Variant* ReadWeapon_1408B41C0(Variant*, const char*);
extern "C" Variant* ReadSetting_1408B3990(Variant*, const char*, const char*);

// @decomp va=0x1408f5a40 symbol=ScriptReadWeapon_1408F5A40 status=cleaned name=sub_1408f5a40 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptReadWeapon_1408F5A40(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadWeapon_1408B41C0(&result, vm->args[1].Text()));
}

// @decomp va=0x1408f5d20 symbol=ScriptReadSetting_1408F5D20 status=cleaned name=sub_1408f5d20 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptReadSetting_1408F5D20(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadSetting_1408B3990(&result, vm->args[1].Text(), vm->args[2].Text()));
}

extern "C" void Weapon_GetKeyField_1408B3D10(Variant*, const char*, const char*, const char*);

static FORCEINLINE __m128 ReadField(VM* vm)
{
    Variant result;
    Weapon_GetKeyField_1408B3D10(&result, vm->args[1].Text(), nullptr, vm->args[2].Text());
    return _mm_loadu_ps(reinterpret_cast<const float*>(&result));
}

// @decomp va=0x1408f5be0 symbol=ScriptReadWeaponField_1408F5BE0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptReadWeaponField_1408F5BE0(VM* vm)
{
    return PushResult(vm, ReadField(vm));
}
} // namespace src_m4

// --- Merged from zqce_script_smoothing.cpp ---
namespace src_m5 {
// Client script bindings: vector and float smoothing helpers.

namespace ClientQueryObject
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace ClientQueryObject;

extern "C" Variant* SmoothVector_1408CCA90(Variant*, const void*, const void*, const void*, float, float);
extern "C" Variant* SmoothFloat_1408CC720(Variant*, float, float, float, float, float);

// @decomp va=0x1408f6620 symbol=ScriptSmoothVector_1408F6620 status=cleaned name=ScriptSmoothVector subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSmoothVector_1408F6620(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothVector_1408CCA90(&result, &vm->args[1].component, &vm->args[2].component,
                            &vm->args[3].component, vm->args[4].Float(), vm->args[5].Float()));
}

// @decomp va=0x1408f6720 symbol=ScriptSmoothFloat_1408F6720 status=cleaned name=ScriptSmoothFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSmoothFloat_1408F6720(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothFloat_1408CC720(&result, vm->args[1].Float(), vm->args[2].Float(),
                            vm->args[3].Float(), vm->args[4].Float(), vm->args[5].Float()));
}
} // namespace src_m5

// --- Merged from zqce_script_test_segment_8fa200.cpp ---
namespace src_m6 {
// Client script test point, script test segment, script stop status effects, and related helpers.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool TestSegment_1408BA680(void*, const float*, const float*);

static FORCEINLINE const float* VectorData(const Value& value)
{
    return reinterpret_cast<const float*>(&value) + 1;
}

// @decomp va=0x1408fa200 symbol=ScriptTestSegment_1408FA200 status=cleaned name=sub_1408fa200 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptTestSegment_1408FA200(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    PushBool_141061CD0(vm, TestSegment_1408BA680(entity, VectorData(args[2]), VectorData(args[3])));
    return Finish(vm, 1);
}
} // namespace src_m6

// --- Merged from zqce_scriptnames.cpp ---
namespace src_m7 {
// Squirrel binding collecting client entities matching a script name into a script array.

namespace
{
using namespace ScriptNumeric;
struct Entity
{
    byte pad[8];
    int handle;
    byte reserved[0x394 - 12];
    unsigned flags;
    byte reserved2[0x630 - 0x398];
    char scriptName[64];
    char instance[64];
};
extern "C" Entity* g_Entities_142133FA0[];
extern "C" byte g_Lock_142133F78[];
extern "C" s64 g_Count_1421B3FA0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void Append_1410621F0(VM*, int);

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

static FORCEINLINE bool Match(const char* name, const char* script)
{
    s64 count = 260;
    while (count-- > 0)
    {
        if (*name != *script)
            return false;
        if (!*name)
            return true;
        ++name;
        ++script;
    }
    return true;
}

static FORCEINLINE Entity* Next(const char* name, int& index)
{
    EnterCriticalSection(g_Lock_142133F78);
    for (int i = index + 1; i < g_Count_1421B3FA0; ++i)
    {
        Entity* e = g_Entities_142133FA0[i];
        if (Match(name, e->scriptName))
        {
            index = i;
            LeaveCriticalSection(g_Lock_142133F78);
            return e;
        }
    }
    LeaveCriticalSection(g_Lock_142133F78);
    return nullptr;
}
}

// @decomp va=0x140772e70 symbol=GetEntArrayByScriptName_140772E70 status=cleaned name=GetEntArrayByScriptName subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptName_140772E70(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    if (!name || !*name)
    {
        ReportError_1408DDB70("GetEntArrayByScriptName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int pos = -1;
    for (Entity* e = Next(name, pos); e; e = Next(name, pos))
    {
        if (u8(e->flags >> 6) & 1)
            continue;
        if (const Value* instance = GetScriptObject_1407D9330(e))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m7

// --- Merged from zqce_smalllist_1406b5d10.cpp ---
namespace src_m8 {
// Client entities: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = unsigned;
struct Node
{
    int value;
    unsigned short previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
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
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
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
            capacity = 4;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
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
        long long size = capacity;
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
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" int g_FailedGrowth_1696CEAA4;
extern "C" int g_InvalidNode_1696CFB30;

// @decomp va=0x1406b5d10 symbol=NewListNode_1406B5D10 status=cleaned name=NewListNode subsys=client_entities
extern "C" Index NewListNode_1406B5D10(List* list)
{
    Index index;
    if (list->firstFree == 0xffff)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696CEAA4 < 10)
                    ++g_FailedGrowth_1696CEAA4;
                return 0xffff;
            }
        }
        unsigned shortIndex = (unsigned short)it.index;
        if (shortIndex != it.index || (unsigned short)shortIndex == 0xffff)
        {
            if (g_InvalidNode_1696CFB30 < 10)
                ++g_InvalidNode_1696CFB30;
            return 0xffff;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = 0xffff;
    node.previous = 0xffff;
    return index;
}
} // namespace src_m8

// --- Merged from zqce_smalllist_1406b5fa0.cpp ---
namespace src_m9 {
// Client entities: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = unsigned;
struct Node
{
    int value[2];
    unsigned short previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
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
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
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
            capacity = 3;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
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
        long long size = capacity;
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
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" int g_FailedGrowth_1696D2100;
extern "C" int g_InvalidNode_1696CDE30;

// @decomp va=0x1406b5fa0 symbol=NewListNode_1406B5FA0 status=cleaned name=NewListNode subsys=client_entities
extern "C" Index NewListNode_1406B5FA0(List* list)
{
    Index index;
    if (list->firstFree == 0xffff)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696D2100 < 10)
                    ++g_FailedGrowth_1696D2100;
                return 0xffff;
            }
        }
        unsigned shortIndex = (unsigned short)it.index;
        if (shortIndex != it.index || (unsigned short)shortIndex == 0xffff)
        {
            if (g_InvalidNode_1696CDE30 < 10)
                ++g_InvalidNode_1696CDE30;
            return 0xffff;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = 0xffff;
    node.previous = 0xffff;
    return index;
}
} // namespace src_m9

// --- Merged from zqce_smooth.cpp ---
namespace src_m10 {
// Squirrel binding computing a half-cosine smoothstep curve over [0, 1].

namespace
{
using namespace ScriptNumeric;
extern "C" __m128 One_141312BB0;

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

}

// @decomp va=0x1408f6860 symbol=ScriptSmooth01_1408F6860 status=cleaned name=ScriptSmooth01 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSmooth01_1408F6860(VM* vm)
{
    const Value& arg = vm->args[1];
    float x = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    __m128 cs = FastSinCos(x * 3.14159265f);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = (1.0f - _mm_cvtss_f32(cs)) * 0.5f;
    return Push(vm, result);
}
} // namespace src_m10

// --- Merged from zqce_sq_apply_entity_values_8fe170.cpp ---
namespace src_m11 {
// Client script bindings for entity parameter queries, value updates, and notifications.

namespace ScriptEntityParameters
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyValues_1408744D0(void*, float, float, float, float);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

}
using namespace ScriptEntityParameters;

// @decomp va=0x1408fe170 symbol=SQ_ApplyEntityValues_1408FE170 status=cleaned name=sub_1408fe170 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ApplyEntityValues_1408FE170(VM* vm)
{
    Value* args = vm->args;
    float fourth = FloatArg(args[5]);
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    ApplyValues_1408744D0(entity, first, second, third, fourth);
    return Finish(vm, 0);
}
} // namespace src_m11

// --- Merged from zqce_sq_checkai_type_8f4b60.cpp ---
namespace src_m12 {
// Client script bindings testing AI types.

namespace ScriptEntityTests
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;

extern "C" u8* g_aiData_16570C5C0;

static FORCEINLINE u32 AIType(u8* entity)
{
    s64 index = *reinterpret_cast<int*>(entity + 0x1a34);
    return *reinterpret_cast<u32*>(g_aiData_16570C5C0 + 0x1ac8 * index + 0xf8c);
}

}
using namespace ScriptEntityTests;

// @decomp va=0x1408f4b60 symbol=SQ_CheckAIType_1408F4B60 status=cleaned name=sub_1408f4b60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CheckAIType_1408F4B60(VM* vm)
{
    Value arg = vm->args[1];
    u8* entity = static_cast<u8*>(CastType(vm, &arg, &g_entityClass_141F30CF0));
    using IsAI = bool (*)(u8*);
    bool matches = entity && (*reinterpret_cast<IsAI**>(entity))[0x598 / 8](entity) &&
        (AIType(entity) - 9 <= 1);
    SQ_PushBool_141061CD0(vm, matches);
    return Finish(vm, 1);
}
} // namespace src_m12

// --- Merged from zqce_sq_get_named_float_8fc1d0.cpp ---
namespace src_m13 {
// Client script named key and float lookup helpers.

using namespace ScriptVector;
extern "C" bool Resolve_14088ADF0(const char*, int*);
extern "C" void* g_system_16859E480;
extern "C" void Read_1408899D0(void*, const char*, int, float*);

// @decomp va=0x1408fc1d0 symbol=SQ_GetNamedFloat_1408FC1D0 status=cleaned name=sub_1408fc1d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetNamedFloat_1408FC1D0(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    int index;
    float value;
    if (Resolve_14088ADF0(name + 0x40, &index))
    {
        float temp = 0;
        Read_1408899D0(g_system_16859E480, name + 0x40, index, &temp);
        value = temp;
    }
    else
        value = 0;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x05000004;
    return Push(vm, result);
}
} // namespace src_m13

// --- Merged from zqce_sq_query_entity_floats_8fe670.cpp ---
namespace src_m14 {
// Client script bindings forwarding entity and sound target arguments.

namespace ScriptEntityArgs
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;

extern "C" bool Query_140871F30(void*, float, float, float);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

}
using namespace ScriptEntityArgs;

// @decomp va=0x1408fe670 symbol=SQ_QueryEntityFloats_1408FE670 status=cleaned name=sub_1408fe670 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityFloats_1408FE670(VM* vm)
{
    Value* args = vm->args;
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    SQ_PushBool_141061CD0(vm, Query_140871F30(entity, first, second, third));
    return Finish(vm, 1);
}
} // namespace src_m14

// --- Merged from zqce_state.cpp ---
namespace src_m15 {
// Client entities: small state setter, flag, copy, and release helpers.

struct ClientColor { float r,g,b; };

// @decomp va=0x140715c50 symbol=ClientSetWhite status=cleaned subsys=client_entities
extern "C" void ClientSetWhite(void*, ClientColor* out)
{
    out->r = out->g = out->b = 1.0f;
}

// @decomp va=0x1406e43b0 symbol=ClientGetFlagMode status=cleaned subsys=client_entities
extern "C" int ClientGetFlagMode(const u32* entity)
{
    return (entity[0xa34 / sizeof(u32)] & 8) ? 2 : 1;
}

// @decomp va=0x1406e4610 symbol=ClientSetFlag8 status=cleaned subsys=client_entities
extern "C" void ClientSetFlag8(u32* entity, bool value)
{
    auto& flags = entity[0xa34 / sizeof(u32)];
    flags &= ~0x100u;
    flags |= unsigned(value) << 8;
}

// @decomp va=0x1406bda40 symbol=ClientCopyTriplet status=cleaned subsys=client_entities
extern "C" void ClientCopyTriplet(void*, const u32* src, u32* dst)
{
    dst[0] = src[6];
    dst[1] = src[7];
    dst[2] = src[8];
}

// @decomp va=0x14086e790 symbol=ClientDownVector status=cleaned subsys=client_entities
extern "C" float* ClientDownVector(void*, float* dst)
{
    dst[2] = -1.f;
    dst[1] = dst[0] = 0.f;
    return dst;
}

// @decomp va=0x140736b20 symbol=ClientReleaseIfOwned status=cleaned subsys=client_entities
extern "C" void ClientReleaseIfOwned(u8* self)
{
    if (self[0x14c] & 2)
    {
        using Method = void (*)(u8*, int);
        (*reinterpret_cast<Method**>(self))[0](self, 1);
    }
}
} // namespace src_m15

// --- Merged from zqce_store_script_ref_6d7250.cpp ---
namespace src_m16 {
// Client store script ref.
using namespace ScriptBinding;

struct RefEntry
{
    Value value;
    int count;
};
extern void Release_140B34440(void*, Value*);
extern RefEntry* FindOrAdd_140B34650(void*, Value*, void**, void**, bool);

// @decomp va=0x1406d7250 symbol=StoreScriptRef_1406D7250 status=cleaned name=sub_1406d7250 subsys=client_entities
extern "C" DECOMP_NOINLINE int StoreScriptRef_1406D7250(byte* entity, VM* vm)
{
    Value* slot = reinterpret_cast<Value*>(entity + 0xae8);
    if (slot->type & 0x08000000)
        Release_140B34440(vm->shared->pad + 0x4050, slot);
    *slot = vm->args[1];
    if (slot->type & 0x08000000)
    {
        void* node;
        void* previous;
        ++FindOrAdd_140B34650(vm->shared->pad + 0x4050, slot, &node, &previous, true)->count;
    }
    return 0;
}
} // namespace src_m16

// --- Merged from zqce_string_pairs.cpp ---
namespace src_m17 {
extern "C" void CUtlString_SetDirect(void*, const char*, s64);

static __forceinline void SetString(void* dst, const char* value)
{
    if (value) CUtlString_SetDirect(dst, value, strlen(value) + 1);
    else CUtlString_SetDirect(dst, nullptr, 0);
}

// @decomp va=0x14084c130 symbol=SetStringPair_84c130 status=cleaned name=sub_14084c130 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_84c130(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2b48, first);
    SetString(self + 0x2b68, second);
}

// @decomp va=0x14084c1b0 symbol=SetStringPair_84c1b0 status=cleaned name=sub_14084c1b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_84c1b0(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2b88, first);
    SetString(self + 0x2ba8, second);
}

// @decomp va=0x140864b70 symbol=SetStringPair_864b70 status=cleaned name=sub_140864b70 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetStringPair_864b70(u8* self, const char* first, const char* second)
{
    SetString(self + 0x2bc8, first);
    SetString(self + 0x2be8, second);
}
} // namespace src_m17

// --- Merged from zqce_tracked.cpp ---
namespace src_m18 {
// Allocates and initializes a client tracked entity with base, renderable, networkable, and thinkable vtables.

namespace ClientEntityFactory6DE7F0
{
struct TrackedEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x780 - 0x30];
    bool active;
    byte pad[0x1304 - 0x781];
    int index, reserved2;
    int handles[4];
    byte pad2[0x1344 - 0x131c];
    int links[2];
    byte pad3[0x138c - 0x134c];
    int last;
    byte pad4[0x13c0 - 0x1390];
};

extern "C" void* g_Methods_1413ECA30[];
extern "C" byte g_Render_1413F5820[], g_Network_1413F9F20[], g_Think_1413F4F60[], g_Unknown_1413FB630[];
extern "C" void InitBase_1405EB5A0(TrackedEntity*);
struct TrackedEntityList
{
    TrackedEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(TrackedEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<TrackedEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(TrackedEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(TrackedEntity*);
        list.entries = static_cast<TrackedEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" TrackedEntityList g_Entities_1422D22B8;

// @decomp va=0x1406de7f0 symbol=CreateTrackedEntity_1406DE7F0 status=cleaned name=CreateTrackedEntity subsys=client_entities
extern "C" void* CreateTrackedEntity_1406DE7F0(int indexIn, int serial)
{
    auto* self = static_cast<TrackedEntity*>(Memory()->Alloc(sizeof(TrackedEntity)));
    memset(self, 0, sizeof(TrackedEntity));
    if (self)
    {
        InitBase_1405EB5A0(self);
        auto* result = &self->networkable;
        self->methods = g_Methods_1413ECA30;
        self->renderable = g_Render_1413F5820;
        *result = g_Network_1413F9F20;
        self->thinkable = g_Think_1413F4F60;
        self->unknown = g_Unknown_1413FB630;
        self->index = -1;
        self->handles[0] = -1;
        self->handles[1] = -1;
        self->handles[2] = -1;
        self->handles[3] = -1;
        self->links[0] = -1;
        self->links[1] = -1;
        self->last = -1;
        self->active = true;
        auto& list = g_Entities_1422D22B8;
        s64 index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))) + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        reinterpret_cast<TrackedEntity**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(list.entries))))[index] = self;
        using InitFn = void(*)(TrackedEntity*, int, int, bool);
        reinterpret_cast<InitFn>(self->methods[32])(self, indexIn, serial, true);
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))
            result = nullptr;
        return result;
    }
    return nullptr;
}
}
} // namespace src_m18

// --- Merged from zqce_transforms.cpp ---
namespace src_m19 {
// Client entities: updates transform hierarchy state on a controller.
namespace ClientTransformUpdate
{
struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x=v.x; y=v.y; z=v.z; }
};
struct State
{
    byte reserved[0x118];
    Vector first, second;
};
struct Globals
{
    byte reserved[0x30];
    float time;
};
struct Controller
{
    struct Table
    {
        void* slots[16];
        void (*Update)(Controller*, Vector&, Vector&, float, void*);
    }* methods;
    void* reserved;
    State* state;
};
extern "C" Globals* g_GlobalVars_14171F448;
// @decomp va=0x14081e6a0 symbol=UpdateTransforms_14081E6A0 status=cleaned name=UpdateTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateTransforms_14081E6A0(Controller* self, void* context)
{
    Vector first = self->state->first;
    Vector second = self->state->second;
    self->methods->Update(self, first, second, g_GlobalVars_14171F448->time, context);
    self->state->first.Set(first);
    self->state->second.Set(second);
}
}
} // namespace src_m19

// --- Merged from zqce_tree64.cpp ---
namespace src_m20 {
// Source Engine client: NewTreeNode implementation.

namespace
{
using Index = unsigned short;

struct Node
{
    Index left, right, parent, tag;
    long long key;
    void* data;
    const void* vtable;
    void* memory;
    long long capacity, growth;
    int count;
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
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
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
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Node* memory = list.memory;
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (memory)
    {
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            memory = list.memory;
            capacity = list.capacity;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, capacity * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" const void* g_Table_14147A830[];

// @decomp va=0x140911AC0 symbol=NewTreeNode_140911AC0 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" __declspec(noinline) Index NewTreeNode_140911AC0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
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
    long long pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)index));
    auto* nodes = tree->memory;
    nodes[pos].data = nullptr;
    nodes[pos].memory = nullptr;
    nodes[pos].capacity = 0;
    nodes[pos].growth = 0;
    nodes[pos].count = 0;
    nodes[pos].vtable = g_Table_14147A830;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m20

// --- Merged from zqce_tree_alloc.cpp ---
namespace src_m21 {
// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int value[4];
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
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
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
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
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
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        Allocator* allocator = g_Allocator_14D40B538;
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
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" Tree g_Tree_1422D3B30;

// @decomp va=0x140711c80 symbol=NewTreeNode_140711C80 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_140711C80()
{
    Tree* tree = &g_Tree_1422D3B30;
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
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m21

// --- Merged from zqce_treenewnode_910150.cpp ---
namespace src_m22 {
namespace ClientTreeNodeStorage
{
struct Allocator
{
    virtual void Unknown0() = 0;
    virtual void* Alloc(u64) = 0;
    virtual void Unknown2() = 0;
    virtual void* Realloc(void*, u64) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
template<size_t N>
struct Tree
{
    struct Node { byte value[N - 8]; u16 parent, tag, left, right; };
    Node* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    Node* base;
    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };
    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const
    {
        return Valid(last) ? After(last) : First();
    }
    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = (31 + sizeof(Node)) / sizeof(Node);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<Node*>(MemAlloc()->Realloc(nodes, count * sizeof(Node)));
        else
        {
            auto bytes = count * sizeof(Node);
            nodes = static_cast<Node*>(MemAlloc()->Alloc(bytes));
        }
    }
};
}
using namespace ClientTreeNodeStorage;

extern "C" int g_GrowFailures_1696E9750;
extern "C" int g_IndexFailures_1696E9754;

// @decomp va=0x140910150 symbol=TreeNewNode_140910150 status=cleaned name=sub_140910150 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_140910150(Tree<0x64>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x64>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E9750 < 10) ++g_GrowFailures_1696E9750;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E9754 < 10) ++g_IndexFailures_1696E9754;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}
} // namespace src_m22

// --- Merged from zqce_treeremoveall_698a20.cpp ---
namespace src_m23 {
using namespace UtlTree;

extern "C" RBNode<u16, 16>* TreeLinks_1406B6CA0(CUtlRBTree<u16, 16>*, u16);

// @decomp va=0x140698a20 symbol=TreeRemoveAll_140698A20 status=cleaned name=sub_140698a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140698A20(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, TreeLinks_1406B6CA0>(tree);
}
} // namespace src_m23
