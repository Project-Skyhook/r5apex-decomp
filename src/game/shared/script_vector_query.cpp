#include "tier0/pointer_bits.h"
#include "game/shared/script_vector_getters.h"

namespace
{
using namespace ScriptVector;

extern "C" Position* CalcVec_1408ED2E0(Position* out, const char* a, const char* b, Position fallback);
extern "C" Position* CalcVec_140C7D600(Position* out, const char* a, const char* b, Position fallback);
template<Position* (*Query)(Position*, const char*, const char*, Position)>
static FORCEINLINE int ReadVector(VM* vm)
{
    // The two-name form leaves the fallback vector unspecified.
    Position fallback;
    Value* args = vm->args;
    Position out;
    Query(&out, reinterpret_cast<const char*>(PointerOps::ThroughCarry(args)[1].object) + 0x40,
          reinterpret_cast<const char*>(args[2].object) + 0x40, fallback);
    return PushVectorResult(vm, &out);
}
}

// @decomp va=0x1408f6050 symbol=Script_VecQuery_1408F6050 status=cleaned name=Script_ClientVectorQuery subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_VecQuery_1408F6050(VM* vm)
{
    return ReadVector<CalcVec_1408ED2E0>(vm);
}

// @decomp va=0x140c834a0 symbol=Script_VecQuery_140C834A0 status=cleaned name=Script_ServerVectorQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_VecQuery_140C834A0(VM* vm)
{
    return ReadVector<CalcVec_140C7D600>(vm);
}
