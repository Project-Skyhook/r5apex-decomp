#include "game/client/local_player_lookup.h"

namespace
{
struct Command
{
    int source;
    int argc;
    byte pad[0x408];
    const char* argv[64];
};

struct Input
{
    struct Methods
    {
        void* reserved[0x1c8 / sizeof(void*)];
        void (*HandleAbility)(Input*, int, int, int, int, int);
    }* methods;
};

extern "C" Input g_Input_1422D0710;
extern "C" ClientHandles::LocalPlayerHandle g_ObserverHandle_141732B04;
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x140701b60 symbol=HandleAbility_140701B60 status=cleaned name=HandleAbility subsys=client_entities
extern "C" DECOMP_NOINLINE void HandleAbility_140701B60(const Command& args, int released, int held, int source)
{
    if (!ClientHandles::ResolveLocalByIndex(g_ObserverHandle_141732B04))
        return;

    const char* value;
    if (args.argc <= 1)
        value = "";
    else
        value = args.argv[1];
    const int key = ParseInt_1411ADD80(value);
    g_Input_1422D0710.methods->HandleAbility(&g_Input_1422D0710, 0, key, released, held, source);
}
