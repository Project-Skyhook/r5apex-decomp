// Server CBaseEntityOutput save-data serialization helper.
#include "tier0/platform.h"

namespace
{
struct Action
{
    u8 pad[0x48];
    Action* next;
};

struct Output
{
    u8 pad[0x20];
    Action* actions;
};

struct DataMap
{
    void* fields;
    int count;
};

struct Save
{
    struct Methods
    {
        void* pad[5];
        int (*WriteFields)(Save*, const char*, void*, DataMap*, void*, int);
    }* methods;
};

extern "C" DataMap g_OutputMap_1417277B0;
extern "C" DataMap g_ActionMap_141727680;

static FORCEINLINE int Write(Save* save, const char* name, void* object, DataMap& map)
{
    return save->methods->WriteFields(save, name, object, &map, map.fields, map.count);
}
}

// @decomp va=0x140d0d650 symbol=BaseEntityOutput_Save_140D0D650 status=cleaned name=BaseEntityOutput_Save subsys=server_and_world
extern "C" DECOMP_NOINLINE int BaseEntityOutput_Save_140D0D650(Output* self, Save* save)
{
    if (!Write(save, "Value", self, g_OutputMap_1417277B0))
        return 0;

    for (Action* action = self->actions; action; action = action->next)
    {
        if (!Write(save, "EntityOutput", action, g_ActionMap_141727680))
            return 0;
    }
    return 1;
}
