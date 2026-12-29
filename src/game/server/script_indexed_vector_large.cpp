// Server script indexed vector lookup helper.
#include "vscript/script_instance.h"

namespace ServerIndexedVector
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Receiver
{
    u8 reserved[0xb38];
    Vector points[8];
};
extern Vector g_origin; // 0x167215060
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE Vector Lookup(Receiver* self, int index)
{
    if (static_cast<unsigned>(index) <= 7)
        return self->points[index];
    ScriptError_1408DDB70("Given index %d is not in range [0,%d).\n", index, 8);
    return g_origin;
}

static FORCEINLINE void Push(VM* vm, const Vector& point)
{
    struct VectorValue { u32 tag; float x, y, z; };
    VectorValue value = { 0x40000, point.x, point.y, point.z };
    PushValue(vm, reinterpret_cast<const Value&>(value));
}
}

using namespace ServerIndexedVector;

// @decomp va=0x140c8ad20 symbol=SQ_GetIndexedVector_140C8AD20 status=cleaned name=SQ_GetIndexedVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetIndexedVector_140C8AD20(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Push(vm, Lookup(static_cast<Receiver*>(receiver), index));
    return Finish(vm, 1);
}
