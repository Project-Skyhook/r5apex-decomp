// Server AI script enemy memory.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
namespace
{
struct Node
{
    void* links;
    void* key;
    void* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct NPC
{
    byte pad[0x5cd0];
    Enemies* enemies;
};
extern "C" byte g_EntityType_1423A29D0[];
extern "C" void* GetInstance_141056980(VM*, Value*, void*);
extern "C" byte Find_140F35900(void*, void**);
extern "C" void Error_1408DDB70(const char*, ...);
}
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

// @decomp va=0x140ebfa20 symbol=Script_EnemyMemory_140EBFA20 status=cleaned name=Script_EnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Script_EnemyMemory_140EBFA20(VM* vm, NPC* npc, int* result)
{
    Value arg = vm->args[1];
    void* entity;
    if (arg.type == 0x01000001 || !(entity = GetInstance_141056980(vm, &arg, g_EntityType_1423A29D0)))
    {
        Error_1408DDB70("Parameter is not an entity");
        *result = 0;
        return nullptr;
    }
    void* key = entity == reinterpret_cast<void*>(1) ? nullptr : entity;
    Enemies* enemies = npc->enemies;
    byte index = Find_140F35900(&enemies->compare, &key);
    void* memory = index == 0xff ? nullptr : enemies->nodes[index].value;
    if (!memory)
    {
        PushNull(vm);
        *result = 1;
        return nullptr;
    }
    *result = 1;
    return memory;
}
