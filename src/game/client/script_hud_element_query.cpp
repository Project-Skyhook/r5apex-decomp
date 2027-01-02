#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace HudScriptResult
{
struct Shared
{
    byte pad[0x4050];
    byte objects[0x3d8];
    void* handler;
    byte reserved[8];
    int error;
};
struct VM
{
    byte reserved[0x58];
    byte* stack;
    Shared* shared;
};
struct Value
{
    union { u32* data; const char* text; float number; int integer; };
    int length;
    u16 flags;
    u16 type;
};
extern "C" void PushValue_141059A60(VM*, Value*);
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE int PushResult(VM* vm, __m128 arg)
{
    alignas(16) Value value;
    _mm_store_ps(reinterpret_cast<float*>(&value), arg);
    PushValue_141059A60(vm, &value);
    if (value.type == 0x23)
    {
        u32* data = value.data;
        if (data && (value.flags & 2))
        {
            if (*data & 0x8000000)
                Unlink_140B34440(vm->shared->objects, data);
            _ReadWriteBarrier();
            if (value.flags & 1)
                Free_14117FCF0(data, 8);
        }
    }
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}
using namespace HudScriptResult;

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" byte g_HudElementType_142337A70[];
extern "C" void* SQ_CastObject_141056980(VM*, Value*, byte*);
extern "C" Value* HudElement_Query_140982910(void*, Value*);

static FORCEINLINE __m128 Query(VM* vm)
{
    Value arg;
    __m128 object = _mm_loadu_ps(reinterpret_cast<const float*>(vm->stack + 16));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), object);
    void* elem;
    if (_mm_cvtsi128_si32(_mm_castps_si128(object)) != 0x01000001 && (elem = SQ_CastObject_141056980(vm, &arg, g_HudElementType_142337A70)))
        HudElement_Query_140982910(elem, &arg);
    else
    {
        ScriptError_1408DDB70("First parameter is not a hud element");
        arg.flags = arg.type = 0;
        arg.data = nullptr;
    }
    return _mm_loadu_ps(reinterpret_cast<const float*>(&arg));
}

// @decomp va=0x1409b8cf0 symbol=Script_HudElementQuery_1409B8CF0 status=cleaned name=Script_HudElementQuery subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Script_HudElementQuery_1409B8CF0(VM* vm)
{
    return PushResult(vm, Query(PointerOps::ThroughCarry(vm)));
}
