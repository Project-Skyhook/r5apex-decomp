// @decomp-ltcg
#include <intrin.h>
#include "vscript/script_numeric.h"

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

#include "tier0/platform.h"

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
