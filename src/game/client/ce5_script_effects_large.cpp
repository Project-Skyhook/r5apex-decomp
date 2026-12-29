#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptGetGamemodeVar, ScriptSetEffectFlags, ScriptSetEffectTransform.
// ---------------------------------------------------------------------------

namespace ClientScriptEffects
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
extern "C" const char* GetCurrentPlaylistGamemodeByIndexVar_14082CA80(int, const char*, bool);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void SetEffectFlags_1407FA3A0(int, bool, bool);
extern "C" void SetEffectTransform_1407F9840(int, const Vector&, const Vector&, void*);
extern "C" byte g_Context_167215060;

static FORCEINLINE int Integer(const Value& value)
{
    return value.type == 0x5000002 ? value.integer : int(value.number);
}

static FORCEINLINE float Number(const Value& value)
{
    return value.type == 0x5000004 ? value.number : float(value.integer);
}

static FORCEINLINE const Vector& GetVector(const Value& value)
{
    return *reinterpret_cast<const Vector*>(reinterpret_cast<const byte*>(&value) + 4);
}

// @decomp va=0x1408487d0 symbol=ScriptGetGamemodeVar_1408487D0 status=cleaned name=ScriptGetGamemodeVar subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptGetGamemodeVar_1408487D0(VM* vm)
{
    const Value* __restrict args = vm->args;
    int required = args[3].integer;
    const char* key = args[2].stringObject + 0x40;
    int index = Integer(args[1]);
    const char* value = GetCurrentPlaylistGamemodeByIndexVar_14082CA80(index, key, required != 0);
    SQ_PushString_141061A50(vm, value, -1);
    return Finish(vm, 1);
}

// @decomp va=0x1408495a0 symbol=ScriptSetEffectFlags_1408495A0 status=cleaned name=ScriptSetEffectFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetEffectFlags_1408495A0(VM* vm)
{
    const Value* __restrict args = vm->args;
    int second = args[3].integer;
    int first = args[2].integer;
    int index = Integer(args[1]);
    SetEffectFlags_1407FA3A0(index, first != 0, second != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140849920 symbol=ScriptSetEffectTransform_140849920 status=cleaned name=ScriptSetEffectTransform subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetEffectTransform_140849920(VM* vm)
{
    const Value* __restrict args = vm->args;
    int index = Integer(args[1]);
    const Vector& angles = GetVector(args[3]);
    Vector rotation;
    rotation.x = angles.x;
    rotation.y = angles.y;
    rotation.z = angles.z;
    SetEffectTransform_1407F9840(index, GetVector(args[2]), rotation, &g_Context_167215060);
    return Finish(vm, 0);
}
}
