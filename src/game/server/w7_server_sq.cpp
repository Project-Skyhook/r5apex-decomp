// Server-side Squirrel entity string-table and sub-object float getter bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct CEntityEdict
{
    u8 pad_00[0x58];
    s16 m_nEdict; // +0x58
};

struct IServerStringTable
{
    void** vtable;
    const char* GetStr418(u16 idx) { return reinterpret_cast<const char*(*)(IServerStringTable*, u16)>(vtable[0x418 / 8])(this, idx); }
    const char* GetStr420(u16 idx) { return reinterpret_cast<const char*(*)(IServerStringTable*, u16)>(vtable[0x420 / 8])(this, idx); }
};

extern "C" IServerStringTable* g_pServerNetStrings;
extern "C" u32 g_nSubFloatOffsetA;
extern "C" u32 g_nSubFloatOffsetB;
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

static FORCEINLINE s32 Finish(VM* vm, s32 nret)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return nret;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Queries server string table vfunc +0x420 with the entity's edict index and pushes the string.
// @decomp va=0x140e72ab0 symbol=SQ_Server_GetNetString420 status=cleaned name=SQ_Server_GetNetString420 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNetString420(VM* vm)
{
    CEntityEdict* ent;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    const char* s = g_pServerNetStrings->GetStr420(static_cast<u16>(ent->m_nEdict));
    SQ_PushString_141061A50(vm, s, -1);
    return Finish(vm, 1);
}

// Queries server string table vfunc +0x418 with the entity's edict index and pushes the string.
// @decomp va=0x140e72b50 symbol=SQ_Server_GetNetString418 status=cleaned name=SQ_Server_GetNetString418 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNetString418(VM* vm)
{
    CEntityEdict* ent;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    const char* s = g_pServerNetStrings->GetStr418(static_cast<u16>(ent->m_nEdict));
    SQ_PushString_141061A50(vm, s, -1);
    return Finish(vm, 1);
}

// Reads the float at sub-object (+0x5F08) + g_nSubFloatOffsetA and pushes it.
// @decomp va=0x140e79f30 symbol=SQ_Server_GetSubFloatA status=cleaned name=SQ_Server_GetSubFloatA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetSubFloatA(VM* vm)
{
    return GetFloat(vm, [](void* p) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(p) + 0x5f08);
        return *reinterpret_cast<f32*>(sub + g_nSubFloatOffsetA);
    });
}

// Reads the float at sub-object (+0x5F08) + g_nSubFloatOffsetB and pushes it.
// @decomp va=0x140e79ff0 symbol=SQ_Server_GetSubFloatB status=cleaned name=SQ_Server_GetSubFloatB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetSubFloatB(VM* vm)
{
    return GetFloat(vm, [](void* p) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(p) + 0x5f08);
        return *reinterpret_cast<f32*>(sub + g_nSubFloatOffsetB);
    });
}
