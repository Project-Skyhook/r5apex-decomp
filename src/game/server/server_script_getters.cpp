// Server-side Squirrel entity string-table and scalar getter bindings.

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
    const char* GetStr410(u16 idx) { return reinterpret_cast<const char*(*)(IServerStringTable*, u16)>(vtable[0x410 / 8])(this, idx); }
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

extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

static FORCEINLINE int SQ_Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" bool Entity_QueryBoolFlag(void*);
extern "C" f32 g_ServerDefaultFloat;

// Returns the byte field at entity+0x308 promoted to int.
// @decomp va=0x140d19160 symbol=SQ_Server_GetByteField308 status=cleaned name=SQ_Server_GetByteField308 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetByteField308(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(*reinterpret_cast<u8*>(static_cast<u8*>(p) + 0x308)); });
}

// Evaluates Entity_QueryBoolFlag on the receiver and returns it as an int.
// @decomp va=0x140d20c90 symbol=SQ_Server_GetBoolFlag status=cleaned name=SQ_Server_GetBoolFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBoolFlag(VM* vm)
{
    return GetInt(vm, [](void* p) { return static_cast<s32>(Entity_QueryBoolFlag(p)); });
}

// Pushes the global server float constant g_ServerDefaultFloat.
// @decomp va=0x140d25f20 symbol=SQ_Server_GetGlobalFloat status=cleaned name=SQ_Server_GetGlobalFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetGlobalFloat(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = g_ServerDefaultFloat;
    return Push(vm, result);
}

// Returns the constant float 1.0f for the entity receiver.
// @decomp va=0x140e6aa70 symbol=SQ_Server_GetConstOneFloat status=cleaned name=SQ_Server_GetConstOneFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetConstOneFloat(VM* vm)
{
    return GetFloat(vm, [](void*) { return 1.0f; });
}

// Queries server string table vfunc +0x410 with the entity's edict index and pushes the string.
// @decomp va=0x140e72bf0 symbol=SQ_Server_GetNetString410 status=cleaned name=SQ_Server_GetNetString410 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNetString410(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(ent) + 0x58);
    const char* s = g_pServerNetStrings->GetStr410(idx);
    SQ_PushString_141061A50(vm, s, -1);
    return SQ_Finish(vm, 1);
}
