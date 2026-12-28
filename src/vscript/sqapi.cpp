#include <intrin.h>
// Squirrel VM object truthiness, handle lookup, and runtime helper routines

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// External runtime / engine interfaces & symbols
// ---------------------------------------------------------------------------

struct SQHashPair
{
    u64 key;
    u64 val;
};

struct SQObject
{
    u32 _type;
    u32 _pad;
    union
    {
        s32 _integer;
        f32 _float;
        u64 _raw;
    };
};

class IScriptCallbackVTable
{
public:
    virtual void Invoke() = 0;
};

extern "C" {
    extern SQHashPair g_SQPtrToHandleTable[0x2000];
    void Script_OperatorDelete(void* ptr, size_t size);
}

// ---------------------------------------------------------------------------
// Squirrel VM helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1410988c0 symbol=SQVM_LookupPtrHandle status=cleaned name=SQVM::LookupPtrHandle subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 SQVM_LookupPtrHandle(u64 ptr)
{
    if (!ptr)
        return 0;
    u64 base = ptr >> 4;
    u32 step = 0;
    s32 probe = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(base))) & 0x1fff;
    u32 idx = static_cast<u64>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(probe)));
    while (g_SQPtrToHandleTable[probe].val != ptr)
    {
        ++step;
        probe = static_cast<u32>(base + step) & 0x1fff;
        _addcarry_u32(0, probe, 0, &idx);
    }
    return g_SQPtrToHandleTable[idx].key;
}

#pragma float_control(precise, on, push)
// @decomp va=0x14109d020 symbol=SQVM_IsFalse status=cleaned name=SQVM::IsFalse subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_IsFalse(void* self, const SQObject* pObj)
{
    (void)self;
    u32 type = pObj->_type;
    if (type & 0x0Bu)
    {
        return pObj->_integer == 0;
    }
    if (type == 0x05000004u)
    {
        return pObj->_float == 0.0f;
    }
    return false;
}
#pragma float_control(pop)

// @decomp va=0x1410a7840 symbol=SQPtrHolder_Destroy status=cleaned name=SQPtrHolder::Destroy subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQPtrHolder_Destroy(void** self)
{
    void* ptr = *self;
    if (ptr)
    {
        Script_OperatorDelete(ptr, 8);
    }
}

// @decomp va=0x1410b10d0 symbol=SQCallback_InvokeAndZero status=cleaned name=SQCallback::InvokeAndZero subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQCallback_InvokeAndZero(IScriptCallbackVTable* self)
{
    self->Invoke();
    return 0;
}
