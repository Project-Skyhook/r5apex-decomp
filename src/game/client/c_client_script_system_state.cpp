#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct System
{
    struct Methods
    {
        void* reserved[0x2b8 / 8];
        bool (*IsEnabled)(System*);
    }* methods;
};
extern "C" bool g_Enabled_16709DDDF;
extern "C" System* g_System_14D40B390;
extern "C" volatile int g_State_1634F445C;
}

// @decomp va=0x1407a7f70 symbol=CheckSystemState_1407A7F70 status=cleaned name=CheckSystemState subsys=client_entities
extern "C" DECOMP_NOINLINE int CheckSystemState_1407A7F70(VM* vm)
{
    const bool enabled = g_Enabled_16709DDDF && g_System_14D40B390->methods->IsEnabled(g_System_14D40B390);
    SQ_PushBool_141061CD0(vm, !enabled || g_State_1634F445C != 0);
    return Finish(vm, 1);
}
