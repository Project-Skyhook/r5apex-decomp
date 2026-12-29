#include "tier0/platform.h"

namespace
{
struct CommandArgs
{
    int unused;
    int count;
    byte reserved[0x418 - 8];
    const char* key;
};

struct Vector3
{
    float x, y, z;
};

struct EngineClient
{
    struct Methods
    {
        void* reserved[23];
        void (*Execute)(EngineClient*, const char*);
    }* methods;
};

extern "C" void GetViewPosition_1405D6590(Vector3*, Vector3*);
extern "C" int FormatCommand_14047CBE0(char*, int, const char*, ...);
extern "C" EngineClient* g_Engine_14D415040;
}

// @decomp va=0x1405d6700 symbol=BindCurrentView_1405D6700 status=matched name=sub_1405d6700 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindCurrentView_1405D6700(const CommandArgs* args)
{
    Vector3 position, angles;
    GetViewPosition_1405D6590(&position, &angles);
    const char* key = "";
    if (args->count > 1)
        key = args->key;
    char command[256];
    FormatCommand_14047CBE0(command, sizeof(command), "bind %s \"setpos %f %f %f;setang %f %f %f\"\n",
        key, position.x, position.y, position.z, angles.x, angles.y, angles.z);
    g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
}

