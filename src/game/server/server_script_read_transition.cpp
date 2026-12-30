#include "vscript/script_numeric.h"

namespace LevelTransition
{
using namespace ScriptNumeric;
struct Node { Value value; Value key; int next; };
struct Table { byte pad[0x48]; Node* nodes; int size; };
struct Engine
{
    struct Methods
    {
        int (*Level)(Engine*);
        void* reserved[22];
        void (*Command)(Engine*, const char*);
    }* methods;
};
extern "C" Engine* engine_14D4EC388;
extern "C" int level_1417288E4;
extern "C" int size_14D4ECC3C;
extern "C" int type_14D4ECCE0;
extern "C" byte buffer_14D4ECCE4[];
extern "C" Value null_142348B20;
extern "C" RefCounted* InternScriptString_140B34C60(void*, const char*, int);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);
extern "C" void Miles_PushStruct_141063280(VM*, int);
extern "C" int Deserialize_141067100(VM*, RefCounted*, RefCounted*, u32, byte*, int, int*);

template<typename T>
static FORCEINLINE T& Field(void* p, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(p) + offset);
}

static FORCEINLINE void Drop(RefCounted* object)
{
    if (--object->refs == 0)
    {
        auto* o = object;
        o->Release();
    }
}

static FORCEINLINE Node* Lookup(VM* vm, RefCounted*& key)
{
    SharedState* state = vm->shared;
    key = InternScriptString_140B34C60(Field<void*>(state, 0x4048), "LevelTransitionStruct", -1);
    Field<SharedState*>(key, 0x28) = state;
    _ReadWriteBarrier();
    ++key->refs;
    Table* table = Field<Table*>(vm->shared, 0x4130);
    int i = (table->size - 1) & Field<int>(key, 0x38);
    Node* found = nullptr;
    do
    {
        Node* node = table->nodes + i;
        if (node->key.object == key && node->key.type == 0x08000010 && Field<u32>(&node->key, 4) == 0)
        {
            found = node;
            break;
        }
        i = node->next;
    } while (i != -1);
    return found;
}
}
using namespace LevelTransition;

// @decomp va=0x140e47e30 size=574 symbol=ReadTransitionStruct_140E47E30 status=cleaned name=sq_deserializesimplestruct subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadTransitionStruct_140E47E30(VM* vm)
{
    if (level_1417288E4 != engine_14D4EC388->methods->Level(engine_14D4EC388))
    {
        u32 index = vm->top++;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
        Value& slot = *reinterpret_cast<Value*>(address);
        if (null_142348B20.type & 0x08000000)
            ++null_142348B20.object->refs;
        ReplaceSlot(slot, null_142348B20);
        return 1;
    }
    int size = size_14D4ECC3C;
    RefCounted* key;
    Value value;
    RefCounted* descriptor;
    Node* node = Lookup(vm, key);
    if (!node)
    {
        SQVM_RaiseError(vm, "\"%s\" is not a global struct", "LevelTransitionStruct");
        Drop(key);
        goto failed;
    }
    if (node->value.type & 0x08000000)
        ++node->value.object->refs;
    value = node->value;
    descriptor = value.object;
    if (type_14D4ECCE0 != Field<int>(descriptor, 0x94))
    {
        SQVM_RaiseError(vm, "Cannot deserialize struct \"%s\" because it doesn't match the struct that was serialized", "LevelTransitionStruct");
        Drop(key);
        if (value.type & 0x08000000)
            Drop(descriptor);
        goto failed;
    }
    {
        Miles_PushStruct_141063280(vm, Field<int>(descriptor, 0x88));
        int read;
        const Value& obj = vm->stack[vm->top - 1];
        Deserialize_141067100(vm, descriptor, obj.object, Field<u32>(const_cast<Value*>(&obj), 4), buffer_14D4ECCE4, size, &read);
        Drop(key);
        if (value.type & 0x08000000)
            Drop(descriptor);
        return 1;
    }
failed:
    return -1;
}
