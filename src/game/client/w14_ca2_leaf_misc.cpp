// Client entity script binding (0x140680000..0x140780000).
#include "tier0/platform.h"
#include "vscript/script_instance.h"

namespace ClientSqApplyEnt
{

extern "C" ScriptBinding::SQTypeTag g_entClass_69cfc0;
extern "C" void ApplyEnt_69CFC0(void* receiver, void* ent, float a, bool b, s32 c, float d);

} // namespace ClientSqApplyEnt
using namespace ClientSqApplyEnt;

extern "C" {

// @decomp va=0x14069cfc0 symbol=SQ_ApplyEnt_14069CFC0 status=cleaned name=SQ_ApplyEnt subsys=client_entities
DECOMP_NOINLINE int SQ_ApplyEnt_14069CFC0(ScriptBinding::VM* vm)
{
    void* receiver;
    if (!ScriptBinding::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptBinding::Value* args = vm->args;
    float d = args[5].type == 0x05000004 ? args[5].number : float(args[5].integer);
    s32 c = args[4].type == 0x05000002 ? args[4].integer : int(args[4].number);
    s32 b = args[3].integer;
    float a = args[2].type == 0x05000004 ? args[2].number : float(args[2].integer);
    ScriptBinding::Value arg = args[1];
    void* entity = ScriptBinding::CastType(arg.tagLane, &arg, &g_entClass_69cfc0);
    ApplyEnt_69CFC0(receiver, entity, a, b != 0, c, d);
    return ScriptBinding::Finish(vm, 0);
}

} // extern "C"
