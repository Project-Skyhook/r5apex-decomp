// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

namespace ScriptNumeric
{
namespace
{
struct Instance : RefCounted
{
    byte pad[0x50 - sizeof(RefCounted)];
    void* entity;
};

struct StackInfo
{
    const char* name;
    const char* source;
    int line;
};

extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" const char* Miles_GetTypeName_1410665D0(u32);
extern "C" int StackInfos_1410832C0(VM*, int, StackInfo*, int);
extern "C" void* StudioLog_CtorFormat(void**, const char*, ...);

FORCEINLINE const char* Caller(VM* vm, StackInfo& info, int depth)
{
    if (depth > 0 && StackInfos_1410832C0(vm, 0, &info, depth) >= 0)
        return info.name ? info.name : "unknown function";
    return "unknown function";
}
}

// @decomp va=0x1410586e0 symbol=SQ_GetReceiver_1410586E0 status=cleaned name=sq_getentity subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQ_GetReceiver_1410586E0(VM* vm, void** entity)
{
    Value& arg = vm->args[0];
    void* resolved;
    int result;
    if (!(arg.type & 0x408000))
    {
        result = Miles_RaiseError_1410651E0(vm, "the object is not a class instance");
        std::memcpy(&resolved, entity, sizeof(resolved));
    }
    else
    {
        resolved = static_cast<Instance*>(arg.object)->entity;
        *entity = resolved;
        result = 0;
    }

    _ReadWriteBarrier();
    if (result < 0)
        *entity = nullptr;
    else if (resolved)
        return true;

    const u32 type = vm->args[0].type;
    struct
    {
        StackInfo stack;
        void* message[35];
    } scratch;
    StackInfo& info = scratch.stack;
    void** message = scratch.message;
    void* text;
    if (!(type & 0x408000))
        text = StudioLog_CtorFormat(message, "Given object is not an entity (type = %s)", Miles_GetTypeName_1410665D0(type));
    else
    {
        int depth;
        std::memcpy(&depth, vm->pad + 0x50, sizeof(depth));
        if (type & 0x400000)
            text = StudioLog_CtorFormat(message, "Attempted to call %s on invalid entity", Caller(vm, info, depth));
        else
            text = StudioLog_CtorFormat(message, "Attempted to call %s on invalid instance", Caller(vm, info, depth));
    }
    Miles_RaiseError_1410651E0(vm, static_cast<char*>(text) + 9);
    return false;
}
} // namespace ScriptNumeric
