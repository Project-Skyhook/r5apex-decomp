#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

static FORCEINLINE void Reset(Value& v)
{
    const u32 owned = v.type & 0x8000000;
    v.type = 0x1000001;
    reinterpret_cast<u32*>(&v)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owned)))
    {
        RefCounted* old = v.object;
        v.object = nullptr;
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        v.object = nullptr;
}

// @decomp va=0x140b2fea0 symbol=SQ_ClearObjArray7_140B2FEA0 status=cleaned subsys=particles
extern "C" void SQ_ClearObjArray7_140B2FEA0(void*, Value* slots)
{
    Reset(slots[0]);
    Reset(slots[1]);
    Reset(slots[2]);
    Reset(slots[3]);
    Reset(slots[4]);
    Reset(slots[5]);
    Reset(slots[6]);
}
