#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" u64 ParseNumber_1411ADDDC(const char*, char**, int);
extern "C" u64 OriginGetDefaultUser();
extern "C" s32 OriginRequestFriend(u64 user, u64 other, u32 timeout, void* callback, void* context);
extern "C" s32 Engine_ReturnZero32();

// @decomp va=0x140845420 symbol=SQ_RequestFriend_140845420 status=cleaned name=SQ_RequestFriend subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_RequestFriend_140845420(VM* vm)
{
    const char* text = vm->args[1].stringObject + 0x40;
    int requested;
    if (text)
    {
        const u64 other = ParseNumber_1411ADDDC(text, nullptr, 0);
        OriginRequestFriend(OriginGetDefaultUser(), other, 30000, reinterpret_cast<void*>(&Engine_ReturnZero32), nullptr);
        requested = true;
    }
    else
        requested = 0;
    SQ_PushBool_141061CD0(vm, requested);
    return Finish(vm, 1);
}
