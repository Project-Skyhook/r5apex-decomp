// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vscript/script_numeric.h"
#include <stddef.h>
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from zqvm_destroy_vm.cpp ---
namespace src_m0 {
// Release the VM storage and unlink it from the shared state.

namespace
{
using namespace ScriptNumeric;
struct VMState;
struct State
{
    u8 reserved[0x4288];
    VMState* head;
};

struct WeakRef
{
    u8 reserved[0x28];
    Value target;
};
struct Frame { u8 head[16]; Value first, second; u8 tail[24]; };
struct Trap { u8 data[24]; };

template<class Entry>
struct Array
{
    int context;
    Entry* data;
    u32 count;
    u32 capacity;
};
struct VMState
{
    const void* const* methods;
    int refs;
    WeakRef* weakRef;
    u8 reserved[0x10];
    VMState* next;
    VMState* previous;
    u8 pad38[0x28];
    State* state;
    u8 pad68[0x18];
    Array<Value> stack;
    Array<Value> varargs;
    Value root;
    u8 padC0[8];
    Array<Frame> frames;
    Value temp, error, handler;
    Array<Trap> traps;
    u8 pad128[0x28];
    Value name;
};
static_assert(offsetof(VMState, name) == 0x150, "name offset");

struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" const void* VMMethods_1415BA308[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void FinalizeVM_14109A420(VMState*);

static FORCEINLINE void Unlink(VMState*& head, VMState* self)
{
    VMState* previous = self->previous;
    VMState* next = self->next;
    if (previous)
        previous->next = next;
    else
        head = next;
    if (self->next)
        self->next->previous = self->previous;
    self->next = nullptr;
    self->previous = nullptr;
}

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}

static FORCEINLINE void Release(Trap&) {}

static FORCEINLINE void Release(Frame& frame)
{
    Release(frame.second);
    Release(frame.first);
}

static FORCEINLINE void FreeStorage(void* data, u32 bytes, int context)
{
    Bytes_14D4F3900[context] -= bytes;
    Total_14D4F38F8 -= bytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, data);
}

template<class Entry>
static FORCEINLINE void Purge(Array<Entry>& array)
{
    if (array.capacity)
    {
        for (u32 i = 0; i < array.count; ++i)
            Release(array.data[i]);

        FreeStorage(array.data, array.capacity * u32(sizeof(Entry)), array.context);
        array.data = nullptr;
        array.count = 0;
        array.capacity = 0;
    }
}
}

// @decomp va=0x14109a5f0 symbol=DestroyVM_14109A5F0 status=cleaned name=SQVM_Destroy subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyVM_14109A5F0(VMState* self)
{
    self->methods = VMMethods_1415BA308;
    FinalizeVM_14109A420(self);
    if (self->refs >= 0)
    {
        Unlink(self->state->head, self);
    }

    Release(self->name);
    Purge(self->traps);
    Release(self->handler);
    Release(self->error);
    Release(self->temp);
    Purge(self->frames);
    Release(self->root);
    Purge(self->varargs);
    Purge(self->stack);

    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weakRef)
    {
        self->weakRef->target.type = 0x1000001;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->weakRef->target) + 4) = 0;
        self->weakRef->target.object = nullptr;
    }
}
} // namespace src_m0

// --- Merged from zqvm_parse_scripts.cpp ---
namespace src_m1 {
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareAscii(left, right);
}
}

struct Node
{
    const char* name;
    u32 type, count;
    union { s64 number; const char* text; const char** strings; };
    Node* next;
};
struct List { void* data; Node* head; };
using Resolver = bool (*)(const char*, int*, u64*, void*);
struct Options { int flags, mode; Resolver resolver; void* userData; };
struct Expression;
union Condition
{
    int value;
    byte active;
};
extern "C" bool ResolveSymbol_140C44FC0(const char*, int*, u64*, void*);
extern "C" bool ResolveSymbol_1408B0FC0(const char*, int*, u64*, void*);
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void* Parse_140438BB0(Options*, const char*, Expression**);
extern "C" int EvaluateExpression_1404384B0(Expression*);
extern "C" byte g_Pool_14171C180[];
extern "C" void (*g_Release_14171C188)(void*, void*);
extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x140c958e0 symbol=ParseScriptList_140C958E0 status=cleaned name=Script_ParseScriptList subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool ParseScriptList_140C958E0(int context, const char* file, const List* list,
    const char** scripts, int* __restrict count, const char** previous, int previousCount)
{
    Options options;
    options.mode = 3;
    options.flags = 0;
    options.resolver = context ? ResolveSymbol_1408B0FC0 : ResolveSymbol_140C44FC0;
    Node* node = list->head;
    if (!node)
        return true;
    if (!Strcmp_1411C3A50(node->name, "IsTestMap"))
        node = node->next;
    for (; node; node = node->next)
    {
        if (!strcmp(node->name, "When"))
        {
            Condition result;
            result.active = false;
            if (node->type == 2)
            {
                Expression* expr;
                if (!Parse_140438BB0(&options, node->text, &expr))
                    Error_140464C60("Error parsing \"When\" condition in \"%s\"\n", file);
                Expression* parsed = expr;
                result.value = EvaluateExpression_1404384B0(parsed);
                if (parsed)
                    g_Release_14171C188(g_Pool_14171C180, parsed);
                result.active = result.value > 0;
            }
            else if (node->type == 16)
                result.active = node->number > 0;
            else
                Error_140464C60("Expected string or bool value for \"When\" in \"%s\"\n", file);
            node = node->next;
            if (!node || strcmp(node->name, "Scripts"))
                Error_140464C60("\"When\" not followed by \"Scripts\" in \"%s\"\n", node->name, file);
            if (node->type != 0x1002 && (node->type != 0x1004 || node->count > 0))
                Error_140464C60("Expected array of strings in \"%s\"\n", file);
            if (result.active)
            {
                if (node->count + *count > 1024)
                    Error_140464C60("Too many scripts in \"%s\"; increase MAX_SCRIPT_FILES_TO_LOAD\n", file);
                for (u32 i = 0; i < node->count; ++i)
                {
                    const char*& name = node->strings[i];
                    for (int j = 0; j < *count; ++j)
                        if (!Compare_140466D30(name, scripts[j]))
                            Error_140464C60("Script \"%s\" is being loaded more than once from \"%s\"\n", name, file);
                    for (int j = 0; j < previousCount; ++j)
                        if (!Compare_140466D30(name, previous[j]))
                            Error_140464C60("Script \"%s\" is being loaded from \"%s\" but was already loaded from a different script list\n", name, file);
                    if (!CompareAscii(name, "init.nut"))
                        Error_140464C60("Script \"%s\" in \"%s\" has already been loaded from code\n", name, file);
                    scripts[*count] = name;
                    ++*count;
                }
            }
        }
        else
            Error_140464C60("Unexpected key \"%s\" in \"%s\"\n", node->name, file);
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqvm_signals.cpp ---
namespace src_m2 {
namespace NativeImplementation
{
using namespace ScriptNumeric;
struct String : RefCounted
{
    byte pad[24];
    SharedState* state;
};
extern "C" String* Intern_140B34C60(void*, const char*, int);
struct Closure : RefCounted
{
    u8 pad[0x31];
    bool flag;
    u8 reserved[0x3e];
    Value name;
};
struct Context
{
    byte pad[0x4048];
    void* pool;
    byte gap[0x90];
    void* natives;
    byte unused[0x348];
    int context;
};
extern "C" Closure* CreateClosure_140B2EB20(SharedState*, void*);
extern "C" void RegisterNative_1410987F0(u64, void*);
extern "C" void Insert_140B37490(void*, Value*, Value*);

static FORCEINLINE int RegisterNative(VM* vm, const char* name, void* function, bool flag, u64 id)
{
    Closure* closure = CreateClosure_140B2EB20(vm->shared, function);
    SharedState* state = vm->shared;
    String* object = Intern_140B34C60(reinterpret_cast<Context*>(state)->pool, name, -1);
    Value key;
    key.tag = 0x8000010;
    key.object = object;
    object->state = state;
    _addcarry_u32(0, object->refs, 2, &object->refs);
    ReplaceSlot(closure->name, key);
    if (--object->refs == 0)
        object->Release();
    closure->flag = flag;
    if (!id)
    {
        u64 hash = 0;
        while (*name)
        {
            hash += *name++;
            hash += hash << 10;
            hash ^= hash >> 6;
        }
        id = hash ^ reinterpret_cast<Context*>(vm->shared)->context;
    }
    RegisterNative_1410987F0(id, function);
    void* table = reinterpret_cast<Context*>(vm->shared)->natives;
    Value native;
    native.tag = 0x8000200;
    native.object = closure;
    ++closure->refs;
    Insert_140B37490(table, &closure->name, &native);
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    if (native.type & 0x8000000)
        ++native.object->refs;
    ReplaceSlot(slot, native);
    if ((native.type & 0x8000000) && --native.object->refs == 0)
        native.object->Release();
    return 0;
}

}


namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};


struct Shared
{
    byte pad[0x4430];
    int context;
};
struct VM
{
    byte pad[0x60];
    Shared* shared;
    byte pad2[0x10];
    u32 top;
    byte pad3[12];
    ObjectPtr* stack;
    byte pad4[0x50];
    Object root;
};
struct Script
{
    byte pad[0xd8];
    Object keys[25];
};
struct Signals
{
    void* head;
    Script* owner;
    int context;
    float interval;
    bool active;
    byte align[7];
    byte pool[4][0x90];
    void* slots[4];
    byte tail[0x128];
    Object first, second, third;
};
struct Native
{
    const char* name;
    const char* result;
    const char* params;
    void* handler;
    bool skip;
};
struct Entry { Object value; int count; };
extern "C" Native g_Natives_14172CF70[];
extern "C" void* g_EndNative_14172D230;
extern "C" int g_EndKeys_14131FFC0;
extern "C" Signals* g_Signals_14131FFD0[];
extern "C" int g_Keys_14131FFB0[4];
extern "C" void SQ_InsertHashPair(u64, u64);
extern "C" int SQ_Free64(void*, int, int);
extern "C" void SQ_PushString(VM*, const char*, int);

// The native registration interface reserves the fourth and last parameter slots.
struct Unused {};
extern "C" {
static DECOMP_NOINLINE int Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* fn, Unused, bool flag, u64 id, Unused = {})
{
    return NativeImplementation::RegisterNative(reinterpret_cast<ScriptNumeric::VM*>(vm), name, fn, flag, id);
}
}
extern "C" __declspec(dllexport) int Script_RegisterNative(VM* vm, const char* name, void* fn, bool flag, u64 id)
{
    return Miles_RegisterNative_141062AE0(vm, name, fn, {}, flag, id);
}

extern "C" int Miles_CompileClosureType_141062990(VM*, const char*, const char*);
extern "C" void SQ_NewTable(VM*);
extern "C" Entry* Lookup_140B34650(void*, Object*, void**, void**, bool);
extern "C" bool Miles_RegisterSignal_14104CF20(VM*, Signals*, const Object*);

static FORCEINLINE void Pop(VM* vm, int count)
{
    while (count-- > 0)
    {
        u32 prevTop = vm->top - 1;
        vm->top = prevTop;
        vm->stack[prevTop].Null();
    }
}

static FORCEINLINE void CreateTable(VM* vm, Object& out)
{
    SQ_NewTable(vm);
    Object& table = *reinterpret_cast<Object*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&out))));
    table = vm->stack[vm->top - 1];
    if (table.type & 0x08000000)
    {
        void *slot, *prev;
        ++Lookup_140B34650(vm->shared->pad + 0x4050, &table, &slot, &prev, true)->count;
    }
    Pop(vm, 1);
}
}

// @decomp va=0x14104d480 symbol=InitializeSignals_14104D480 status=cleaned name=CSquirrelVM::InitializeSignals subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void InitializeSignals_14104D480(Script* script, VM* vm, float interval)
{
    u32 top = vm->top++;
    vm->stack[top] = vm->root;
    u64 hash = 0;
    for (const char* text = "DestroySignalEntryListHead"; *text; ++text)
    {
        hash += *text;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    SQ_InsertHashPair(vm->shared->context ^ hash, u64(&SQ_Free64));

    u64 h = u64(&g_Natives_14172CF70->handler);
    do
    {
        Native* n = reinterpret_cast<Native*>(h - offsetof(Native, handler));
        if (!n->skip)
        {
            SQ_PushString(vm, n->name, -1);
            Miles_RegisterNative_141062AE0(vm, n->name, n->handler, {}, false, 0);
            Miles_CompileClosureType_141062990(vm, n->result, n->params);
        }
        _addcarry_u64(0, h, sizeof(Native), &h);
    } while (_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(h))) < s64(&g_EndNative_14172D230));
    Pop(vm, 1);

    Signals* signals = g_Signals_14131FFD0[vm->shared->context];
    signals->owner = script;
    int ctx = vm->shared->context;

    signals->slots[0] = signals->pool[0];
    signals->slots[1] = signals->pool[1];
    signals->slots[2] = signals->pool[2];
    signals->context = ctx;
    signals->slots[3] = signals->pool[3];
    signals->interval = interval;
    signals->head = nullptr;
    signals->active = false;

    CreateTable(vm, signals->first);
    CreateTable(vm, signals->second);
    CreateTable(vm, signals->third);

    int* key = g_Keys_14131FFB0;
    do
    {
        Miles_RegisterSignal_14104CF20(vm, signals, &signals->owner->keys[*key]);
    } while (s64(++key) < s64(&g_EndKeys_14131FFC0));
}
} // namespace src_m2
