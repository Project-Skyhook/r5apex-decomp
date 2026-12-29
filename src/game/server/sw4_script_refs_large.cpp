// Server store script ref.
#include "vscript/script_instance.h"
using namespace ScriptBinding;

struct RefEntry
{
    Value value;
    int count;
};
extern void Release_140B34440(void*, Value*);
extern RefEntry* FindOrAdd_140B34650(void*, Value*, void**, void**, bool);

// @decomp va=0x140e27f30 symbol=StoreScriptRef_140E27F30 status=cleaned name=StoreScriptRef subsys=server_and_world
extern "C" DECOMP_NOINLINE int StoreScriptRef_140E27F30(byte* entity, VM* vm)
{
    Value* slot = reinterpret_cast<Value*>(entity + 0xcb8);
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

// @decomp va=0x140e27fb0 symbol=StoreScriptRef_140E27FB0 status=cleaned name=StoreScriptRef subsys=server_and_world
extern "C" DECOMP_NOINLINE int StoreScriptRef_140E27FB0(byte* entity, VM* vm)
{
    Value* slot = reinterpret_cast<Value*>(entity + 0xcc8);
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
