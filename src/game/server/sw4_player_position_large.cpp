// Server get player position.
#include "vscript/script_instance.h"

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern bool IsLunging_140BF45D0(void*);
extern void Error_1408DDB70(const char*, ...);
extern Vector fallback_167215060;
extern void GetVehiclePosition_140BF15D0(void*, Vector*);
extern void UpdateTransform_140D00790(void*);

static FORCEINLINE int PushVector(VM* vm, const Vector& direction)
{
    VectorValue value;
    value.x = direction.x;
    value.y = direction.y;
    value.z = direction.z;
    value.type = 0x40000;
    return Push(vm, reinterpret_cast<const Value&>(value));
}
}
using namespace ScriptView;

// @decomp va=0x140e766c0 symbol=GetPlayerPosition_140E766C0 status=cleaned name=GetPlayerPosition subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerPosition_140E766C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto player = static_cast<byte*>(receiver);
    Vector value;
    if (player[0x308] == 12)
        GetVehiclePosition_140BF15D0(player, &value);
    else
    {
        if (byte(*reinterpret_cast<unsigned*>(player + 0x230) >> 11) & 1)
            UpdateTransform_140D00790(player);
        double xy = *reinterpret_cast<double*>(player + 0x450);
        int z = *reinterpret_cast<int*>(player + 0x458);
        *reinterpret_cast<double*>(&value.x) = xy;
        *reinterpret_cast<int*>(&value.z) = z;
    }
    return PushVector(vm, value);
}
