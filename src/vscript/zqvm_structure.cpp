// Registers and pushes a Squirrel structure descriptor with optional alias and parent link.
#include <new>
#include "tier0/platform.h"
#include <intrin.h>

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
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, {nullptr}} {}
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000)
            ++ref->refs;
    }
    FORCEINLINE explicit ObjectPtr(void* ptr)
    {
        type = 0x800;
        flags = 0;
        raw = u64(ptr);
    }
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++obj->refs;
    }

    FORCEINLINE explicit ObjectPtr(int n)
    {
        raw = 0;
        integer = n;
        type = 0x5000002;
        flags = 0;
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

struct Node
{
    ObjectPtr value, key;
    int next;
    u32 chain;
};
struct Table
{
    byte pad[0x48];
    Node* nodes;
    int count;

    FORCEINLINE Node* Find(void* ptr)
    {
        int index = int(s64(ptr) >> 3) & (count - 1);
        do
        {
            Node* node = &nodes[index];
            if (node->key.raw == u64(ptr) && node->key.type == 0x800 && !node->key.flags)
                return &nodes[index];
            index = node->next;
        } while (index != -1);
        return nullptr;
    }
};

struct Structure
{
    ObjectPtr name;
    void* data;
    void* key;
    int kind;
    int parent;
};

extern "C" void* SQ_Realloc(void*, u32, u32, int);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void Insert_140B37490(Table*, const Object&, const Object&);

struct SharedState
{
    byte pad[0x4048];
    void* strings;
    byte pad2[0x41d8 - 0x4050];
    Table* names;
    void* reserved;
    Table* ids;
    int context;
    Structure* data;
    u32 count, capacity;

    FORCEINLINE RefCounted* Intern(const char* name)
    {
        RefCounted* text = Intern_140B34C60(strings, name, -1);
        text->owner = this;
        return text;
    }

    FORCEINLINE void Append(const Structure& value)
    {
        if (capacity <= count)
        {
            u32 size = count * 2;
            size = size ? size : 4;
            data = static_cast<Structure*>(SQ_Realloc(data, capacity * sizeof(Structure), size * sizeof(Structure), context));
            capacity = size;
        }
        Structure* buffer = reinterpret_cast<Structure*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(data))));
        new (&buffer[count++]) Structure(value);
    }
};
struct VM
{
    byte pad[0x60];
    SharedState* shared;
};
}

// @decomp va=0x141062cb0 symbol=PushStructure_141062CB0 status=cleaned name=sq_pushstructure subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int PushStructure_141062CB0(VM* vm, const char* name, const char* alias, void* key, void* parent)
{
    Structure item;
    item.name = ObjectPtr(vm->shared->Intern(name), 0x08000010);
    item.data = nullptr;
    item.key = key;
    ObjectPtr id(int(vm->shared->count));
    Insert_140B37490(vm->shared->ids, ObjectPtr(key), id);
    if (parent)
    {
        ObjectPtr result;
        Node* node = vm->shared->ids->Find(parent);
        if (node)
            result = node->value;
        item.parent = result.integer;
        item.kind = -1;
    }
    else
    {
        item.parent = -1;
        item.kind = 3;
    }

    ObjectPtr text(vm->shared->Intern(alias), 0x08000010);
    Insert_140B37490(vm->shared->names, text, id);
    vm->shared->Append(item);
    return 0;
}

