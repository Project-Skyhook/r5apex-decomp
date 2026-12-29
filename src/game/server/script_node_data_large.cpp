// Server script AI navigation node data getter and setter.
#include "tier0/platform.h"

namespace ServerScriptNode
{
struct Node
{
    float origin[3];
    u32 bits[2];
};

struct Network
{
    u8 reserved[0x1048];
    Node* nodes;
    int count;
};

extern Network* g_network; // 0x14d4ecf30
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerScriptNode;

// @decomp va=0x140cb5860 symbol=GetScriptNodeData_140CB5860 status=cleaned name=GetScriptNodeData subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetScriptNodeData_140CB5860(int index, int slot)
{
    if (!g_network)
    {
        ScriptError_1408DDB70("AIN is not loaded yet");
        return false;
    }
    if (index >= 0 && index < g_network->count)
    {
        if (static_cast<unsigned>(slot) <= 63)
        {
            u32& bits = g_network->nodes[index].bits[ptrdiff_t(slot) >> 5];
            u32 mask = 1u << (slot & 31);
            return (bits & mask) != 0;
        }
        else
        {
            ScriptError_1408DDB70("dataSlot(%d) is not a valid index. Must be in interval [ 0, %d )", slot, 64);
            return false;
        }
    }
    else
    {
        ScriptError_1408DDB70("%d is not a valid index into the array of AI Script Nodes. Must be in interval [ 0, %d )", index, g_network->count);
        return false;
    }
}

// @decomp va=0x140cb5900 symbol=SetScriptNodeData_140CB5900 status=cleaned name=SetScriptNodeData subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetScriptNodeData_140CB5900(int index, int slot, bool value)
{
    if (!g_network)
    {
        ScriptError_1408DDB70("AIN is not loaded yet");
        return;
    }
    if (index >= 0 && index < g_network->count)
    {
        if (static_cast<unsigned>(slot) <= 63)
        {
            volatile u32& bits = g_network->nodes[index].bits[ptrdiff_t(slot) >> 5];
            u32 mask = 1u << (slot & 31);
            u32 old = bits;
            if (value)
                bits = old | mask;
            else
                bits = old & ~mask;
        }
        else
            ScriptError_1408DDB70("dataSlot(%d) is not a valid index. Must be in interval [ 0, %d )", slot, 64);
    }
    else
        ScriptError_1408DDB70("%d is not a valid index into the array of AI Script Nodes. Must be in interval [ 0, %d )", index, g_network->count);
}
