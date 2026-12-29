// @decomp-flags /fp:precise
// Server-side Squirrel Vector3 query bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct Vec3 { f32 x, y, z; };

extern "C" void Entity_GetNamedVec3(Vec3* out, void* a, void* b, void* c);
extern "C" void Entity_GetVec3ByFloat(void* ent, Vec3* out, f32 arg);

static FORCEINLINE s32 PushVec3(VM* vm, const Vec3& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// Resolves a Vector3 by string key using entity sub-pointers (+0x5F08, *+0x5F10).
// @decomp va=0x140e75230 symbol=SQ_Server_GetNamedVec3 status=cleaned name=SQ_Server_GetNamedVec3 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNamedVec3(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    void* a = *reinterpret_cast<void**>(ent + 0x5f08);
    void* b = **reinterpret_cast<void***>(ent + 0x5f10);
    const char* name = reinterpret_cast<const char*>(vm->args[1].object) + 0x40;
    Vec3 out;
    Entity_GetNamedVec3(&out, a, b, const_cast<char*>(name));
    return PushVec3(vm, out);
}

// Computes and pushes a Vector3 parameterized by a single float argument.
// @decomp va=0x140c87a60 symbol=SQ_Server_GetVec3ByFloat status=cleaned name=SQ_Server_GetVec3ByFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetVec3ByFloat(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 fv = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    Vec3 out;
    Entity_GetVec3ByFloat(raw, &out, fv);
    return PushVec3(vm, out);
}
