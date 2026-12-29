// Client entity script key-value setter.
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include <intrin.h>

namespace AgW6kSetKv
{

struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Variant
{
    u64 value;
    u32 type;
    u32 flags;
};

struct ScriptVariant
{
    Variant data;
    int* refs;
};

static IMemAlloc* g_pMemAlloc; // 0x14d40b538

extern "C"
{
    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void ReadVariant_1410598c0(ScriptNumeric::Value*, ScriptVariant*);
    bool SetValue_1407d6230(void*, const char*, const Variant&);
    void PushBool_141061cd0(ScriptNumeric::VM*, int);
    void Release_1405a8e60(ScriptVariant*);
    void Delete_14117fcf0(void*, size_t);
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

} // namespace AgW6kSetKv

using namespace AgW6kSetKv;

// @decomp va=0x1406aae30 symbol=sub_1406aae30 status=cleaned name=sub_1406aae30 subsys=client_entities
extern "C" DECOMP_NOINLINE int sub_1406aae30(ScriptNumeric::VM* vm)
{
    void* receiver;
    if (!ScriptNumeric::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptVariant value;
    value.data.flags = 0;
    value.data.value = 0;
    value.refs = nullptr;
    __declspec(align(16)) union { __m128 vec; ScriptNumeric::Value arg; } tempA;
    tempA.vec = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->args[2]));
    ReadVariant_1410598c0(&tempA.arg, &value);
    int status = 1;
    int* refs;
    if (value.data.flags & 1)
    {
        refs = static_cast<int*>(MemAlloc()->Alloc(sizeof(int)));
        _ReadWriteBarrier();
        value.refs = refs;
        *refs = 1;
    }
    else
    {
        refs = value.refs;
    }
    __declspec(align(16)) Variant copy;
    _mm_storeu_ps(reinterpret_cast<float*>(&copy), _mm_loadu_ps(reinterpret_cast<const float*>(&value.data)));
    const char* key = vm->args[1].stringObject + 0x40;
    PushBool_141061cd0(vm, SetValue_1407d6230(receiver, key, copy));
    if (refs && --*refs == 0)
    {
        Release_1405a8e60(&value);
        Delete_14117fcf0(value.refs, sizeof(int));
    }
    ScriptNumeric::SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
