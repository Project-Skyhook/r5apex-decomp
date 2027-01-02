#include "tier0/pointer_bits.h"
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
extern "C" bool ValidateCommandName_140C45B60(const char*);
extern "C" void Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int Serialize_141066A90(VM*, RefCounted*, RefCounted*, u32, byte*, int, int*);
extern "C" RefCounted* InternScriptString_140B34C60(void*, const char*, int);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);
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

// @decomp va=0x140e47bf0 symbol=WriteTransitionStruct_140E47BF0 status=cleaned name=WriteTransitionStruct subsys=server_and_world
extern "C" DECOMP_NOINLINE int WriteTransitionStruct_140E47BF0(VM* vm)
{
    const char* map = vm->args[1].stringObject + 0x40;
    if (!ValidateCommandName_140C45B60(map))
        return 0;
    Value obj = vm->args[2];
    RefCounted* key;
    Node* node = Lookup(vm, key);
    if (!node)
    {
        SQVM_RaiseError(vm, "\"%s\" is not a global struct", "LevelTransitionStruct");
        Drop(key);
        goto failed;
    }
    {
        if (node->value.type & 0x08000000)
            ++node->value.object->refs;
        Value value = node->value;
        RefCounted* descriptor = value.object;
        type_14D4ECCE0 = Field<int>(descriptor, 0x94);
        size_14D4ECC3C = 4;
        int written;
        if (Serialize_141066A90(vm, descriptor, obj.object, Field<u32>(&obj, 4), buffer_14D4ECCE4, 508, &written) < 0)
        {
            Drop(key);
            if (value.type & 0x08000000)
                Drop(PointerOps::ThroughCarry(descriptor));
            goto failed;
        }
        size_14D4ECC3C += written;
        Drop(key);
        if (value.type & 0x08000000)
            Drop(descriptor);
    }
    level_1417288E4 = engine_14D4EC388->methods->Level(engine_14D4EC388) + 1;
    char command[1024];
    Format_14047CBE0(command, sizeof(command), "map %s\n", map);
    engine_14D4EC388->methods->Command(engine_14D4EC388, command);
    return 0;
failed:
    return -1;
}
