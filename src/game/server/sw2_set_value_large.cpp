// Server VScript binding for set entity value.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" void Invalidate_140B5DFD0(void*, int);
extern "C" void Update_140CCCCA0(void*);
extern "C" void Refresh_140B4E700(void*);

// @decomp va=0x140d21b00 symbol=SQ_SetEntityValue_140D21B00 status=cleaned name=SQ_SetEntityValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetEntityValue_140D21B00(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value& arg = vm->args[1];
    float value = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    void* entity = receiver;
    float& current = *reinterpret_cast<float*>(static_cast<u8*>(entity) + 0xfe4);
    if (current != value)
    {
        current = value;
        Invalidate_140B5DFD0(entity, 8);
        Update_140CCCCA0(entity);
    }
    Refresh_140B4E700(entity);
    return Finish(vm, 0);
}
