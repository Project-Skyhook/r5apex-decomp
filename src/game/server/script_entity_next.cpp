#include "vscript/script_instance.h"

namespace EntitySearch
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void SQVM_PushEntObjNullGS(VM*, void*);
struct Entry
{
    void* entity;
    char reserved[0x10];
    Entry* next;
    char tail[0x10];
};
extern "C" Entry entries_14241F1A8[];
extern "C" Entry* first_14271F1A8;
}
using namespace EntitySearch;

// @decomp va=0x140e64e90 size=172 symbol=Entities_Next_140E64E90 status=cleaned name=Entities_Next subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_Next_140E64E90(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    void* result;
    if (!entity)
    {
        if (first_14271F1A8)
        {
            result = first_14271F1A8->entity;
            _ReadBarrier();
        }
        else
            result = nullptr;
    }
    else
    {
        int handle = *reinterpret_cast<int*>(static_cast<byte*>(entity) + 8);
        Entry* current = &entries_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff];
        if (!current || !current->next)
            result = nullptr;
        else
            result = current->next->entity;
    }
    SQVM_PushEntObjNullGS(vm, result);
    return Finish(vm, 1);
}
