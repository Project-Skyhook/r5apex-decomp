// Source Engine codecs/miles: Miles_RegisterNative implementation.
#include "vscript/script_numeric.h"

namespace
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
}

// @decomp va=0x141062ae0 symbol=Miles_RegisterNative_141062AE0 status=cleaned name=Miles_RegisterNative subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* function,
    int, bool flag, u64 id)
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
