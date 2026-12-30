#include "vscript/script_numeric.h"

extern "C" void* SQStructAlloc_140B364B0(void* owner, s32 count);

// @decomp va=0x140b365a0 symbol=SQStructInstance_CopyTo_140B365A0 status=cleaned name=sub_140b365a0 subsys=particles
extern "C" DECOMP_NOINLINE u8* SQStructInstance_CopyTo_140B365A0(u8* self, void* owner, s32 start, s32 count)
{
    u8* dst = static_cast<u8*>(SQStructAlloc_140B364B0(owner, count));
    using ScriptNumeric::Value;
    for (s32 i = 0; i < count; ++i)
    {
        Value& src = reinterpret_cast<Value*>(self + 0x48)[start + i];
        Value& slot = reinterpret_cast<Value*>(dst + 0x48)[i];
        if (src.type & 0x08000000)
            ++src.object->refs;
        ScriptNumeric::ReplaceSlot(slot, src);
    }
    return dst;
}
