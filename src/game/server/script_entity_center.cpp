#include "vscript/script_instance.h"
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
using namespace ScriptBinding;

extern "C" SQTypeTag g_TargetType_1423A29D0;
extern "C" Position g_Zero_167215060;
extern "C" void DevWarning_1408DDB70(const char*, ...);
extern "C" void GetEntityCenter_140E457B0(Position*, u8*, const Position*, const Position*);

// @decomp va=0x140e644b0 symbol=SQ_GetEntityCenter_140E644B0 status=cleaned name=SQ_GetEntityCenter subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetEntityCenter_140E644B0(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[1];
    u8* entity = static_cast<u8*>(CastType(vm, &arg, &g_TargetType_1423A29D0));
    Position position;
    if (!entity)
    {
        DevWarning_1408DDB70("Given ent cannot be null.");
        position = g_Zero_167215060;
    }
    else
    {
        Position temp;
        GetEntityCenter_140E457B0(&temp, entity, VectorArg(args[2]), VectorArg(args[3]));
        position = temp;
    }
    return PushVectorResult(vm, &position);
}
