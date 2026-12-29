// Server-side Squirrel entity vector query bindings.
#include "vscript/script_instance.h"

namespace AgW2KSrvSqVec
{
using namespace ScriptBinding;

struct Vec3 { float x, y, z; };
extern "C" Vec3 g_origin_167215060;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool CheckEntity_140BF45D0(u8* ent);
extern "C" const char g_szWarnA_14145A640[];
extern "C" const char g_szWarnB_14145A690[];
extern "C" const char g_szWarnC_14145A858[];
extern "C" const char g_szWarnD_14145A5F0[];

static FORCEINLINE void PushVec3(VM* vm, const Vec3& point)
{
    struct VectorValue { u32 tag; float x, y, z; };
    VectorValue value = { 0x40000, point.x, point.y, point.z };
    PushValue(vm, reinterpret_cast<const Value&>(value));
}

static FORCEINLINE Vec3 LookupVecA(u8* receiver)
{
    if (!CheckEntity_140BF45D0(receiver))
    {
        Warning_1408DDB70(g_szWarnA_14145A640);
        return g_origin_167215060;
    }
    if (!CheckEntity_140BF45D0(receiver) || receiver[0x6efc] != 0)
    {
        Warning_1408DDB70(g_szWarnB_14145A690);
        return g_origin_167215060;
    }
    return *reinterpret_cast<Vec3*>(receiver + 0x6f0c);
}

static FORCEINLINE Vec3 LookupVecB(u8* receiver)
{
    if (!CheckEntity_140BF45D0(receiver))
    {
        Warning_1408DDB70(g_szWarnC_14145A858);
        return g_origin_167215060;
    }
    if (!CheckEntity_140BF45D0(receiver) || receiver[0x6efc] == 0)
    {
        Warning_1408DDB70(g_szWarnD_14145A5F0);
        return g_origin_167215060;
    }
    return *reinterpret_cast<Vec3*>(receiver + 0x6f00);
}

// @decomp va=0x140e71ac0 size=289 status=cleaned symbol=SQ_GetEntVecA_140E71AC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEntVecA_140E71AC0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushVec3(vm, LookupVecA(static_cast<u8*>(receiver)));
    return Finish(vm, 1);
}

// @decomp va=0x140e721b0 size=289 status=cleaned symbol=SQ_GetEntVecB_140E721B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEntVecB_140E721B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushVec3(vm, LookupVecB(static_cast<u8*>(receiver)));
    return Finish(vm, 1);
}
} // namespace AgW2KSrvSqVec
