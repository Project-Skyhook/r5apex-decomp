// Server script dispatch spawn.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"

namespace ScriptDispatch
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* reserved[24];
    void (*Precache)(Entity*);
    void* gap[4];
    void (*Activate)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 pad[0x70];
    const char* className;
    u8 gap[0x4d4];
    Vector origin;
    u8 gap2[0xd8];
    bool spawned;
};
struct Script { u8 pad[0x18]; u32 errorType; };
struct Message { char pad[9]; char text[0x117]; };
extern "C" SQTypeTag g_entityTag_1423A29D0;
extern "C" bool g_precache_14D4E6F1B;
extern "C" Script* g_script_14D4EA680;
extern "C" int DispatchSpawn_140E39180(Entity*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" Message* Format_140222110(Message*, const char*, ...);

static FORCEINLINE bool Finite(float f)
{
    u32 bits;
    std::memcpy(&bits, &f, sizeof(bits));
    return (bits & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool ValidVector_1401F9060(const Vector& v)
{
    return Finite(v.x) && Finite(v.y) && Finite(v.z);
}
}
using namespace ScriptDispatch;

// @decomp va=0x140c46100 symbol=ScriptDispatchSpawn_140C46100 status=cleaned name=ScriptDispatchSpawn subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptDispatchSpawn_140C46100(VM* vm)
{
    Entity* entity;
    {
        Value arg = vm->args[1];
        entity = static_cast<Entity*>(CastType(vm, &arg, &g_entityTag_1423A29D0));
    }
    if (!entity)
    {
        Error_1408DDB70("DispatchSpawn: First parameter is not a valid entity");
        return -1;
    }
    if (entity->spawned)
    {
        Error_1408DDB70("Attempting to DispatchSpawn an entity for a second time.\n");
        return -1;
    }
    if (g_precache_14D4E6F1B)
        entity->methods->Precache(entity);

    if (!(ValidVector_1401F9060(entity->origin) && entity->origin.x >= -65536.0f && entity->origin.x <= 65536.0f &&
          entity->origin.y >= -65536.0f && entity->origin.y <= 65536.0f && entity->origin.z >= -65536.0f && entity->origin.z <= 65536.0f))
    {
        Message msg;
        Error_1408DDB70("Spawning entity at invalid origin %s",
                        Format_140222110(&msg, "(%f, %f, %f)", entity->origin.x, entity->origin.y, entity->origin.z)->text);
        return -1;
    }
    if (DispatchSpawn_140E39180(entity) == -1)
    {
        if (g_script_14D4EA680->errorType == 0x1000001)
            Error_1408DDB70("VScript error: failed to spawn entity of type %s\n", entity->className ? entity->className : "");
        return -1;
    }
    entity->methods->Activate(entity);
    Value success;
    std::memset(&success.object, 0, sizeof(success.object));
    success.tag = 0x1000008;
    success.integer = 1;
    PushValue(vm, success);
    return 1;
}
