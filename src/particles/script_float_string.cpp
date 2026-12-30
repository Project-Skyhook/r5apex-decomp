#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "vscript/script_instance.h"

extern "C" u8 CheckStr_140B657A0(const char* str);

// @decomp va=0x140bc9d30 symbol=SQ_SetFloatAndStr_140BC9D30 status=cleaned name=sub_140bc9d30 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_SetFloatAndStr_140BC9D30(ScriptBinding::VM* vm)
{
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(vm));
    vm = reinterpret_cast<ScriptBinding::VM*>(_mm_cvtsi128_si64(address));
    void* receiver;
    if (!ScriptBinding::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptBinding::Value& arg = vm->args[1];
    f32 value = arg.type == 0x05000004 ? arg.number : f32(arg.integer);
    u8* ent = static_cast<u8*>(receiver);
    const char* str = *reinterpret_cast<const char**>(reinterpret_cast<u8*>(&vm->args[2]) + 0x08) + 0x40;
    *reinterpret_cast<f32*>(ent + 0x24c8) = value;
    ent[0x24c4] = 1;
    if (*str)
    {
        ent[0x24c5] = 1;
        ent[0x24c6] = CheckStr_140B657A0(str);
    }
    else
    {
        ent[0x24c5] = 0;
    }
    return ScriptBinding::Finish(vm, 0);
}
