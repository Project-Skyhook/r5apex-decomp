// Registers a Squirrel class descriptor and its parent chain in the script VM registry.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RefCounted
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Value
{
    union { u64 tag; struct { u32 type, flags; }; };
    RefCounted* object;
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
    u8 reserved[0x10];
    u32 top;
    u8 gap[0xc];
    Value* stack;
};

static_assert(sizeof(Value) == 16, "Squirrel stack slot size");

static FORCEINLINE void ReplaceSlot(Value& slot, const Value& result)
{
    if (slot.type & 0x08000000)
    {
        RefCounted* old = slot.object;
        slot = result;
        // Add -1 modulo 2^32 to decrement the reference count.
        _addcarry_u32(0, old->refs, 0xffffffffu, &old->refs);
        if (!old->refs)
            old->Release();
    }
    else
    {
        slot = result;
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty = nullptr;
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.type = 0x01000001;
    slot.flags = 0;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushKey(VM* vm, const Value& key, Value& source)
{
    source = key;
    Value original = source;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = original;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = original;
    if (ref && --object->refs == 0)
        object->Release();
}

struct Entry { byte data[0x68]; };
struct Description
{
    byte pad[0x18];
    Description* parent;
    Entry* methods;
    byte gap[0x10];
    int methodCount;
    Entry* extra;
    byte gap2[0x10];
    int extraCount;
};
struct Classes
{
    void* methods;
    VM* vm;
    byte gap[0x30];
    byte tree[1];
};

extern "C" u16 Miles_FindPair_14105ACC0(void*, Description* const&);
extern "C" __declspec(noalias) Value* CreateClass_141058CB0(Classes*, Value*, Description*);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
extern "C" u16 Miles_InsertTree_14105AD80(void*, Description* const&, RefCounted* const&);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void SQ_PushObject_141062480(VM*, void*);
extern "C" int SQ_HasValidInstanceUserData_M(VM*);
extern "C" void SetSlot_141064250(VM*, int);
extern "C" void Register_141058EA0(Classes*, Entry*, Description*, bool, bool);
extern "C" void Finish_1410592E0(Classes*, Description*);

static FORCEINLINE void PushName(VM* vm, Value& source)
{
    SharedState* shared = vm->shared;
    RefCounted* str = Intern_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), "IsValidInternal", -1);
    source.object = str;
    source.type = 0x08000010;
    source.flags = 0;
    *reinterpret_cast<SharedState**>(reinterpret_cast<byte*>(str) + 0x28) = shared;
    _addcarry_u32(0, str->refs, 1, &str->refs);
    u32 top = vm->top++;
    Value& slot = vm->stack[top];
    ++str->refs;
    ReplaceSlot(slot, source);
    if (!--str->refs)
        str->Release();
}
}

// @decomp va=0x141056060 symbol=RegisterClass_141056060 status=cleaned name=CSquirrelVM::RegisterClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool RegisterClass_141056060(Classes* script, Description* desc)
{
    Description* info = desc;
    if (Miles_FindPair_14105ACC0(script->tree, desc) == 0xffff)
    {
        if (info->parent)
            RegisterClass_141056060(script, info->parent);
        int top = script->vm->top - *reinterpret_cast<u32*>(script->vm->pad + 0x54);
        Value temp;
        Value* result = CreateClass_141058CB0(script, &temp, info);
        Value copy = *result;
        if (u64(copy.object) != ~0ull || copy.type != ~0u || u32(copy.tag >> 32) != ~0u)
        {
            PushKey(script->vm, *result, temp);
            PushName(script->vm, temp);
            SQ_PushObject_141062480(script->vm, reinterpret_cast<void*>(&SQ_HasValidInstanceUserData_M));
            SetSlot_141064250(script->vm, -3);
            for (int i = 0; i < info->methodCount; ++i)
                Register_141058EA0(script, &info->methods[i], info, false, false);
            for (int i = 0; i < info->extraCount; ++i)
                Register_141058EA0(script, &info->extra[i], info, true, false);
            Pop(script->vm);
        }
        Miles_SetStackSize_1410641B0(script->vm, top);
        Miles_InsertTree_14105AD80(script->tree, desc, copy.object);
        Finish_1410592E0(script, info);
    }
    return true;
}
