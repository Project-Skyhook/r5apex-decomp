#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::VM;
struct EmbeddedRui
{
    u64 size;
    byte reserved[24];
};
struct Size { float x, y; };
extern "C" EmbeddedRui g_Embedded_14D4152D8[];
extern "C" int GetEmbeddedRuiIndex_140722CC0(VM*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Script_SetError_141055B50(void*, VM*);

static FORCEINLINE bool IsFinite(const float& value)
{
    u32 bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return (bits & 0x7f800000u) != 0x7f800000u;
}
}

// @decomp va=0x1407a7c70 symbol=SetEmbeddedRuiSize_1407A7C70 status=cleaned name=SetEmbeddedRuiSize subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEmbeddedRuiSize_1407A7C70(VM* vm)
{
    const int index = GetEmbeddedRuiIndex_140722CC0(vm);
    int result;
    if (index == -1)
    {
        Warning_1408DDB70("Can't set the size of an invalid embedded rui.\n");
        result = -1;
    }
    else
    {
        const byte* values = reinterpret_cast<const byte*>(vm->args);
        const float& x = *reinterpret_cast<const float*>(values + 0x24);
        const float& y = *reinterpret_cast<const float*>(values + 0x28);
        if (!IsFinite(x) || !IsFinite(y))
        {
            Warning_1408DDB70("Tried to set a NAN.");
            result = -1;
        }
        else
        {
            Size pt = {x, y};
            u64 packed;
            std::memcpy(&packed, &pt, sizeof(pt));
            g_Embedded_14D4152D8[u32(index)].size = packed;
            result = 0;
        }
    }
    if (!vm->shared->hasError)
        return result;
    Script_SetError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
