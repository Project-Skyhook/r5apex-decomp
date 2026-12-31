#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace
{
struct Entity
{
    byte base[0x58];
    s16 index;
    byte pad[0x234 - 0x5a];
    u32 flags;
};
struct Engine;
struct Methods
{
    void* base[0x368 / 8];
    bool (*IsVisible)(Engine*, int);
};
struct Engine { Methods* methods; };
extern "C" Engine* g_pEngineServer_14D4EC388;
}

static FORCEINLINE bool IsVisible(Entity* entity)
{
    if ((u8(entity->flags >> 7) & 1) != 0)
        return false;
    {
        const s16 edict = entity->index;
        int index = 0;
        if (edict != -1)
            index = edict;
        Engine* engine = g_pEngineServer_14D4EC388;
        return engine->methods->IsVisible(engine, index - 1);
    }
}

// @decomp va=0x140e712a0 size=142 symbol=SQ_IsVisibleInEngine_140E712A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsVisibleInEngine_140E712A0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* entity = static_cast<Entity*>(receiver);
    bool visible = IsVisible(entity);
    SQ_PushBool_141061CD0(vm, visible);
    return Finish(vm, 1);
}
