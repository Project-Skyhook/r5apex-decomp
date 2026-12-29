// Client store script ref.
#include "vscript/script_instance.h"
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
