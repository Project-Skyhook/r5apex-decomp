// Detach an animation script instance and queue its handles for cleanup.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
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

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
struct Entry
{
    byte* entity;
    u16 prev, next;
};

struct PendingList
{
    Entry* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, free, count, allocated, last;

    FORCEINLINE bool Contains(u16 i) const
    {
        if (i >= capacity || i > last)
            return false;
        return nodes[i].prev != i;
    }

    FORCEINLINE void Append(u16 i, byte* entity)
    {
        if (i == 0xffff)
            return;
        if (Contains(i))
        {
            Entry* old = &nodes[i];
            if (old->prev != 0xffff)
                nodes[old->prev].next = old->next;
            else
                head = old->next;
            if (old->next != 0xffff)
                nodes[old->next].prev = old->prev;
            else
                tail = old->prev;
            old->prev = old->next = i;
            --count;
        }

        Entry* node = &nodes[i];
        node->next = 0xffff;
        u16 prev = tail;
        node->prev = tail;
        tail = i;
        if (prev == 0xffff)
            head = i;
        else
            nodes[prev].next = i;
        ++count;
        nodes[i].entity = entity;
    }
};


struct ScriptContext { byte pad[8]; VM *vm; };
struct Handles
{
    unsigned index, serial;
    Object *instance;
    void *owner;
};
struct Animation
{
    byte pad[8];
    unsigned handle;
    byte reserved[0x38 - 12];
    int state;
    byte padding[0x80 - 0x3c];
    Object *instance;
    void *owner;
};
extern "C"
{
extern ScriptContext *g_Context_14D4D9700;
extern Handles g_Handles_14D475650[];
extern bool g_Pending_14D4D5650[];
extern PendingList g_List_1422E8F60;
u16 Allocate_14084ACE0();
}
}

// @decomp va=0x1407d8d40 symbol=DetachScriptInstance_1407D8D40 status=cleaned name=DetachScriptInstance subsys=animation
extern "C" DECOMP_NOINLINE bool DetachScriptInstance_1407D8D40(Animation *self)
{
    if (self->state < 0)
        return false;
    ScriptContext *context = g_Context_14D4D9700;
    unsigned h = self->handle;
    unsigned low = _mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(h)));
    unsigned index = h != ~0u ? low : 0xffff;

    Handles *entry = &g_Handles_14D475650[index];
    entry->index = unsigned(_mm_cvtsi128_si64(_mm_cvtsi64_si128(index)));
    entry->serial = self->handle >> 16;
    entry->instance = self->instance;
    entry->owner = self->owner;
    {
        VM *target = context->vm;
        target->Push(*entry->instance);
    }
    VM *vm = context->vm;
    ObjectPtr &value = vm->stack[vm->top - 1];
    if (!(value.type & 0x408000))
        Throw_1410651E0(vm, "the object is not a class instance");
    else
        *reinterpret_cast<void**>(reinterpret_cast<byte*>(value.ref) + 0x50) = nullptr;
    context->vm->Pop();
    g_List_1422E8F60.Append(Allocate_14084ACE0(), reinterpret_cast<byte*>(entry));
    g_Pending_14D4D5650[index] = true;
    return true;
}
