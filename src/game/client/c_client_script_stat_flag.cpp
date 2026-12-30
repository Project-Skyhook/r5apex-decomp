#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct Engine
{
    struct Methods
    {
        void* reserved[0xd78 / 8];
        bool (*GetStats)(Engine*, int*, int*, int*, bool*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
}

// @decomp va=0x1407a8680 symbol=GetStatFlag_1407A8680 status=cleaned name=GetStatFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int GetStatFlag_1407A8680(VM* vm)
{
    int first, second, third;
    bool flag;
    bool valid = g_Engine_14D415040->methods->GetStats(g_Engine_14D415040, &first, &second, &third, &flag);
    SQ_PushBool_141061CD0(vm, valid ? flag : false);
    return Finish(vm, 1);
}
