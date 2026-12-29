// Server script node data slots.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Node
{
    float x, y, z;
    u32 bits[2];
};
struct Network
{
    byte pad[0x1048];
    Node* nodes;
    int count;
};
extern Network* network_14D4ECF30;
extern void Error_1408DDB70(const char*, ...);
extern void NewArray_141062040(VM*, int);
extern void PushInt_141061C70(VM*, int);
extern void Append_1410621F0(VM*, int);

static FORCEINLINE int ReadInt(const Value& arg)
{
    int value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return value;
}
}

// @decomp va=0x140cb5690 symbol=ScriptNodeDataSlots_140CB5690 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptNodeDataSlots_140CB5690(VM* vm)
{
    if (!network_14D4ECF30)
    {
        Error_1408DDB70("AIN is not loaded yet");
        return 0;
    }
    if (vm->top - *reinterpret_cast<int*>(vm->pad + 0x54) != 4)
    {
        Error_1408DDB70("Expected 3 parameter");
        return 0;
    }
    int index = ReadInt(vm->args[1]);
    if (index < 0 || index >= network_14D4ECF30->count)
    {
        Error_1408DDB70("%d is not a valid index into the array of AI Script Nodes. Must be in interval [ 0, %d )",
                       index, network_14D4ECF30->count);
        return 0;
    }
    Node& node = network_14D4ECF30->nodes[index];
    int start = ReadInt(vm->args[2]);
    int count = ReadInt(vm->args[3]);
    int end = start + count;
    if (unsigned(start) <= 63)
    {
        if (unsigned(end) <= 64)
        {
            NewArray_141062040(vm, 0);
            for (int i = start; i < end; ++i)
            {
                if (node.bits[i >> 5] & (1u << (i & 31)))
                {
                    PushInt_141061C70(vm, i);
                    Append_1410621F0(vm, -2);
                }
            }
            return 1;
        }
        Error_1408DDB70("dataSlotsCount(%d) out of valid range from dataSlotsStart(%d). Must be in interval [ 0, %d )",
                       count, start, 64);
        return 0;
    }
    Error_1408DDB70("dataSlotStart(%d) is not a valid index. Must be in interval [ 0, %d )", start, 64);
    return 0;
}
