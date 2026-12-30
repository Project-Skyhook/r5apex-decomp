// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ScriptObject { u64 type, handle; };
struct Topology { u32 handle; u16 reserved; u8 state; u8 data[153]; };
extern "C" Topology g_Topologies_1646FED00[];
extern "C" bool GetObject_141061510(void*, int, int, ScriptObject**);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140720dc0 symbol=ReadRuiTopology_140720DC0 status=cleaned name=ReadRuiTopology subsys=client_entities
extern "C" DECOMP_NOINLINE Topology* ReadRuiTopology_140720DC0(void* vm, int argument)
{
    ScriptObject* object = nullptr;
    if (GetObject_141061510(vm, argument + 1, 0x800, &object))
    {
        u64 handle = object->handle;
        u32 id = u32(handle);
        if (handle == id && !(u32(handle) & 0x100))
        {
            Topology* topology = &g_Topologies_1646FED00[id & 255];
            if (topology->handle == u32(handle) && topology->state < 2)
                return topology;
            Warning_1408DDB70("Argument %u is a RUI topology that was already destroyed", argument);
            return nullptr;
        }
    }
    Warning_1408DDB70("Argument %u is not a RUI topology", argument);
    return nullptr;
}
