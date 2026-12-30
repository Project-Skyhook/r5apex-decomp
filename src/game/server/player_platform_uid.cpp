// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_instance.h"
#include "vscript/native_calls.h"

namespace
{
using namespace ScriptNumeric;
struct Player
{
    byte pad[0x5ee8];
    u64 platformUid;
};
extern "C" char g_UIDBuf_16A331860[32];
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" RefCounted* InternScriptString_140B34C60(void*, const char*, int);

static FORCEINLINE void PushString(VM* vm, const char* text, int length)
{
    SharedState* state = vm->shared;
    void* table = *reinterpret_cast<void**>(reinterpret_cast<u8*>(state) + 0x4048);
    RefCounted* str = InternScriptString_140B34C60(table, text, length);
    Value value;
    value.tag = 0x08000010;
    value.object = str;
    _ReadBarrier();
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(str) + 0x28) = state;
    ++value.object->refs;
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++str->refs;
    ReplaceSlot(slot, value);
    _addcarry_u32(0, str->refs, 0xffffffffu, &str->refs);
    if (!str->refs)
        str->Release();
}
}

// @decomp va=0x140e6fff0 size=290 symbol=CPlayer_Script_GetPlatformUID status=cleaned name=CPlayer::Script_GetPlatformUID subsys=server_and_world
extern "C" int CPlayer_Script_GetPlatformUID(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Player* player = static_cast<Player*>(receiver);
    Format_14047CBE0(g_UIDBuf_16A331860, 32, "%llu", player->platformUid);
    _ReadBarrier();
    int result = -1;
    PushString(vm, g_UIDBuf_16A331860, -1);
    if (!vm->shared->hasError)
        result = 1;
    else
        ScriptNative::PopPendingError(vm->shared->errorHandler, vm);
    return result;
}
