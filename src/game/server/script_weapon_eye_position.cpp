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

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}

struct Vector { float x, y, z; };
struct VectorValue { u32 type; Vector vector; };
extern "C" Vector g_Origin_167215060;
extern "C" void PlayerEyePosition_140BF4C00(Entity*, Vector*);

static_assert(sizeof(VectorValue) == sizeof(Value), "VM vector slot layout");
}

// @decomp va=0x141028d20 size=318 symbol=ScriptWeaponEyePosition_141028D20 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeaponEyePosition_141028D20(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(PointerOps::ThroughSimd(vm), &receiver))
        return -1;

    Entity* player = Resolve(*reinterpret_cast<u32*>(static_cast<byte*>(receiver) + 0x11f0));
    union { Vector eye; VectorValue result; } scratch;
    Vector& eye = *new (&scratch.eye) Vector;
    Vector position;
    if (player && player->methods->IsPlayer(player))
    {
        PlayerEyePosition_140BF4C00(player, PointerOps::ThroughSimd(&eye));
        position = eye;
    }
    else
    {
        SQ_ReportError_1408DDB70("This only works on player owned weapons");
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
