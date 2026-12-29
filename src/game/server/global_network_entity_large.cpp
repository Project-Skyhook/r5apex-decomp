// Server global networked entity variable lookup.
#include "tier0/platform.h"

namespace ServerNetHandle
{
struct Definition
{
    const char* name;
    int group;
    int type;
    int index;
    int flags;
    float low, high;
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x8e8 / 8];
        u32* (*GetHandle)(Entity*, u32*, int);
    }* methods;
};

struct Slot
{
    Entity* entity;
    u32 serial;
    u8 reserved[0x24];
};

extern Definition g_definitions[]; // 0x169509820
extern Entity* g_world; // 0x1695075e8
extern Slot g_entities[]; // 0x14241f1a8
extern "C" bool FindVariable_140C197B0(const char*, int*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerNetHandle;

// @decomp va=0x140c19b00 symbol=GetGlobalNetEntity_140C19B00 status=cleaned name=GetGlobalNetEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* GetGlobalNetEntity_140C19B00(const char* name)
{
    int id;
    if (!FindVariable_140C197B0(name, &id))
        return nullptr;
    Entity* result = nullptr;
    if (g_definitions[id].type != 7)
        ScriptError_1408DDB70("Network var \"%s\" is not an entity", name);
    else
    {
        u32 handle = *g_world->methods->GetHandle(g_world, reinterpret_cast<u32*>(&id), g_definitions[id].index);
        if (handle != 0xffffffff)
        {
            Slot& slot = g_entities[static_cast<u16>(handle)];
            if (slot.serial == handle >> 16)
                result = slot.entity;
        }
    }
    return result;
}
