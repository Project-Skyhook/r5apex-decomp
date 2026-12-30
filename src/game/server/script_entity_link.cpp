// @decomp-ltcg
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
struct Entity
{
    u8 reserved[0x58];
    u16 edict;
};
struct Engine
{
    struct Methods
    {
        void* unused[0x120 / 8];
        void (*Link)(Engine*, u32, u32);
    }* methods;
};
extern "C" Engine* g_Engine_14D4EC388;
extern "C" SQTypeTag g_EntityType_1423A29D0;
}

// @decomp va=0x140e70330 size=177 symbol=SQ_LinkEntities_140E70330 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_LinkEntities_140E70330(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    u64 type = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&g_EntityType_1423A29D0)));
    Entity* target = static_cast<Entity*>(CastType(arg.tagLane, &arg, reinterpret_cast<SQTypeTag*>(type)));
    u16 index = target ? target->edict : _mm_cvtsi128_si32(_mm_cvtsi32_si128(-1));
    Entity* owner = static_cast<Entity*>(receiver);
    Engine* engine = g_Engine_14D4EC388;
    engine->methods->Link(engine, owner->edict, index);
    return Finish(vm, 0);
}
