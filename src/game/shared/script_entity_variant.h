#pragma once
#include "vscript/script_numeric.h"
#include "tier0/memalloc.h"
#include <cstring>

namespace EntityVariants
{
using ScriptNumeric::VM;
using ScriptNumeric::Value;

struct Variant
{
    u64 payload;
    u32 type;
    u32 flags;
};

struct ScriptVariant
{
    Variant value;
    int* references;
};

struct ScriptResult
{
    u32* data;
    int length;
    u16 flags;
    u16 type;
};

union alignas(16) ArgumentSlot
{
    Value value;
    Variant input;
    ScriptResult output;
};

static_assert(sizeof(ArgumentSlot) == 16, "Variant argument slot size");
static_assert(sizeof(ScriptVariant) == 24, "Script variant size");

extern "C" void ReadVariant_1410598C0(Value*, ScriptVariant*);
extern "C" ScriptResult* ReadEntityVariant_140B5C780(void*, ScriptResult*, const Variant*);
extern "C" ScriptResult* ReadEntityVariant_1407D68A0(void*, ScriptResult*, const Variant*);
extern "C" void PushVariant_141059A60(VM*, ScriptResult*);
extern "C" void UnlinkVariant_140B34440(void*, u32*);
extern "C" void ReleaseVariant_1405A8E60(ScriptVariant*);
extern "C" void DeleteSized_14117FCF0(void*, size_t);

template<bool Client>
static FORCEINLINE int ReadEntityVariant(VM* vm)
{
    void* receiver;
    if (!ScriptNumeric::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;

    ScriptVariant request;
    request.value.flags = 0;
    request.value.payload = 0;
    request.references = nullptr;
    ArgumentSlot argument;
    std::memcpy(&argument.value, &vm->args[1], sizeof(Value));
    ReadVariant_1410598C0(&argument.value, &request);

    int status = 1;
    int* references;
    if (request.value.flags & 1)
    {
        references = static_cast<int*>(MemAlloc_Get()->AllocImpl(sizeof(int)));
        request.references = references;
        _ReadBarrier();
        *references = 1;
    }
    else
    {
        references = request.references;
    }

    ScriptResult result;
    Variant input;
    auto* args = Client ? &input : &argument.input;
    _mm_storeu_ps(reinterpret_cast<float*>(args), _mm_loadu_ps(reinterpret_cast<const float*>(&request.value)));
    auto* response = Client ? ReadEntityVariant_1407D68A0(receiver, &result, args)
                            : ReadEntityVariant_140B5C780(receiver, &result, args);
    _mm_store_ps(reinterpret_cast<float*>(&argument.output), _mm_loadu_ps(reinterpret_cast<const float*>(response)));
    PushVariant_141059A60(vm, &argument.output);

    if (argument.output.type == 0x23)
    {
        u32* data = argument.output.data;
        if (data && (argument.output.flags & 2))
        {
            if (*data & 0x08000000)
                UnlinkVariant_140B34440(vm->shared->pad + 0x4050, data);
            _ReadBarrier();
            if (argument.output.flags & 1)
                DeleteSized_14117FCF0(data, 8);
        }
    }

    if (references && --*references == 0)
    {
        ReleaseVariant_1405A8E60(&request);
        DeleteSized_14117FCF0(request.references, sizeof(int));
    }

    auto* shared = vm->shared;
    if (shared->hasError)
    {
        ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
}
