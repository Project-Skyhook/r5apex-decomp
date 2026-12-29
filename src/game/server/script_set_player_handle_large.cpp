// Server script player handle setter.
#include "vscript/script_instance.h"

namespace ServerScriptPlayerHandle
{
using namespace ScriptBinding;
struct Entity
{
    struct Methods
    {
        void* reserved[0x2e8 / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    u32 handle;
};

struct Receiver
{
    u8 reserved[0xdcc];
    u32 player;
};

extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerScriptPlayerHandle;

// @decomp va=0x140c8b790 symbol=SQ_SetPlayerHandle_140C8B790 status=cleaned name=SQ_SetPlayerHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetPlayerHandle_140C8B790(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    Entity* entity = static_cast<Entity*>(CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0));
    if (entity && entity->methods->IsPlayer(entity))
        _addcarry_u32(0, entity->handle, 0, &static_cast<Receiver*>(receiver)->player);
    else
        ScriptError_1408DDB70("Given entity is not a valid player.");
    return Finish(vm, 0);
}
