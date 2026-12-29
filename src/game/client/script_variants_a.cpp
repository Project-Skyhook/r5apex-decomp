#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script binding: playlist membership check.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

namespace ClientBindings
{
struct GameRules
{
    u8 reserved[0xa3c];
    u32 flags;
};

struct PlaylistService;
struct PlaylistMethods
{
    void* slots[83];
    u8 (*HasPlaylist)(PlaylistService*, const char*);
};
struct PlaylistService
{
    PlaylistMethods* methods;
};

extern PlaylistService* playlists_14D415040;
extern GameRules* rules_168160A78;
extern void PushByteBool_141061CD0(VM*, u8);
extern void Warn_1408DDB70(const char*, ...);
extern void EntityFloats_14067C1D0(void*, float, float, float, float, float, float);
extern void EntityParams_1407D53E0(void*, int, int, bool, int, float, int, bool);

static FORCEINLINE int GetInt(const Value* arg)
{
    return arg->type == 0x05000002 ? arg->integer : int(arg->number);
}

static FORCEINLINE float GetFloat(const Value* arg)
{
    return arg->type == 0x05000004 ? arg->number : float(arg->integer);
}

static FORCEINLINE int Finish(VM* vm, int results)
{
    if (!vm->shared->hasError)
        return results;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
}
using namespace ClientBindings;

// @decomp va=0x1406a4240 symbol=SQ_ClientEntity_ApplySixFloats status=cleaned name=SQ_ClientEntity_ApplySixFloats subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientEntity_ApplySixFloats(VM* v)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(v, &ent))
        return -1;
    const Value* base = v->args;
    f32 f6 = GetFloat(&base[6]);
    f32 f5 = GetFloat(&base[5]);
    f32 f4 = GetFloat(&base[4]);
    f32 f3 = GetFloat(&base[3]);
    f32 f2 = GetFloat(&base[2]);
    f32 f1 = GetFloat(&base[1]);
    EntityFloats_14067C1D0(ent, f1, f2, f3, f4, f5, f6);
    return Finish(v, 0);
}

// @decomp va=0x1406a8a60 symbol=SQ_ClientEntity_ApplyParameters status=cleaned name=SQ_ClientEntity_ApplyParameters subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientEntity_ApplyParameters(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    const Value* base = vm->args;
    s32 g = base[7].integer;
    s32 f = GetInt(&base[6]);
    f32 e = GetFloat(&base[5]);
    s32 d = GetInt(&base[4]);
    s32 c = base[3].integer;
    s32 b = GetInt(&base[2]);
    s32 a = GetInt(&base[1]);
    EntityParams_1407D53E0(ent, a, b, c != 0, d, e, f, g != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140844e70 symbol=SQ_Client_HasPlaylist status=cleaned name=SQ_Client_HasPlaylist subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_HasPlaylist(VM* v) {
    const char* pKey = v->args[1].stringObject;
    u8 bFound = playlists_14D415040->methods->HasPlaylist(playlists_14D415040, pKey + 0x40);
    if (!bFound) {
        Warn_1408DDB70("There is no playlist called '%s'", pKey + 0x40);
    }
    PushByteBool_141061CD0(v, bFound);
    SharedState* pShared = v->shared;
    if (pShared->hasError == 0) {
        return 1;
    }
    SQ_HandleError_141055B50(pShared->errorHandler, v);
    return -1;
}

// @decomp va=0x1407ae1a0 symbol=SQ_Client_GameRulesHasFlag status=cleaned name=SQ_Client_GameRulesHasFlag subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_Client_GameRulesHasFlag(VM* vm)
{
    s32 bit = GetInt(&vm->args[1]);
    u32 b = (rules_168160A78->flags & (1u << bit)) != 0;
    SQ_PushBool_141061CD0(vm, b);
    return Finish(vm, 1);
}
