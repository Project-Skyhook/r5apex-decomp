#include <new>
#include "tier0/pointer_bits.h"
// @decomp-flags /volatile:iso
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
#include <intrin.h>

namespace
{
struct Entity;
struct OwnerMethods
{
    void* other[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    OwnerMethods* methods;
    u32 handle;
};

struct Vector { float x, y, z; };
struct VectorValue { u32 type; Vector vector; };
extern "C" Vector g_Origin_167215060;
extern "C" u8 g_Global_1423A29D0[];
extern "C" void CBaseEntity_CalcAbsolutePosition_140D00790(void* ent);

static_assert(sizeof(VectorValue) == sizeof(Value), "VM vector slot layout");
}

// @decomp va=0x141023520 size=318 symbol=ScriptBeginStationOriginForZiplineGrenade_141023520 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptBeginStationOriginForZiplineGrenade_141023520(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;

    union { Value arg; VectorValue result; } scratch;
    Value& arg = *new (&scratch.arg) Value(vm->args[1]);
    auto* player = static_cast<Entity*>(SQ_GetInstance_141056980(arg.tagLane, PointerOps::ThroughSimd(&arg), PointerOps::ThroughSimd(g_Global_1423A29D0)));
    Vector position;
    if (player && player->methods->IsPlayer(player))
    {
        auto* data = reinterpret_cast<u8*>(player);
        if (u8(*reinterpret_cast<u32*>(data + 0x230) >> 11) & 1)
            CBaseEntity_CalcAbsolutePosition_140D00790(player);
        position = *reinterpret_cast<Vector*>(data + 0x450);
    }
    else
    {
        SQ_ReportError_1408DDB70("No player given");
        position = g_Origin_167215060;
    }

    VectorValue& result = *new (&scratch.result) VectorValue;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    const volatile Vector& source = position;
    result.vector.x = source.x;
    result.vector.y = source.y;
    result.vector.z = source.z;
    result.type = 0x40000;
    Value output;
    std::memcpy(&output, &result, sizeof(output));
    ReplaceSlot(slot, output);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
