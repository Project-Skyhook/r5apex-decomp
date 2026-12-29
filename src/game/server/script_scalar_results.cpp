// Squirrel server query bindings returning scalar results.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" float Read_140C7D420(const char*, const char*, float);
extern "C" int Read_140C7D260(const char*, const char*);
extern "C" float Read_140C5BA00();
extern "C" float Read_140C42E60(float);
extern int g_count_165C4D0F8;
extern u8* g_globals_14D4EC368;

template<size_t Slot>
struct ScriptTarget
{
    struct Methods
    {
        void* reserved[Slot];
        int (*query)(ScriptTarget*);
    }* methods;
};

// @decomp va=0x140c83580 symbol=ServerScript_Query_C83580 status=cleaned name=ServerScript_Query_C83580 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C83580(VM* vm)
{
    Value result;
    result.tag = 0x05000004;
    Value* args = vm->args;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Read_140C7D420(args[1].stringObject + 0x40, args[2].stringObject + 0x40, 0.0f);
    return Push(vm, result);
}

// @decomp va=0x140c83630 symbol=ServerScript_Query_C83630 status=cleaned name=ServerScript_Query_C83630 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C83630(VM* vm)
{
    Value result;
    result.tag = 0x05000002;
    Value* args = vm->args;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = Read_140C7D260(args[1].stringObject + 0x40, args[2].stringObject + 0x40);
    return Push(vm, result);
}

// @decomp va=0x140c839f0 symbol=ServerScript_Query_C839F0 status=cleaned name=ServerScript_Query_C839F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C839F0(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_140C5BA00();
    return Push(vm, result);
}

// @decomp va=0x140c85bf0 symbol=ServerScript_Query_C85BF0 status=cleaned name=ServerScript_Query_C85BF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C85BF0(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_140C42E60(*reinterpret_cast<float*>(g_globals_14D4EC368 + 0x28));
    return Push(vm, result);
}

// @decomp va=0x140c85c90 symbol=ServerScript_Query_C85C90 status=cleaned name=ServerScript_Query_C85C90 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C85C90(VM* vm)
{
    Value result;
    const Value& arg = vm->args[1];
    float input = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_140C42E60(input);
    return Push(vm, result);
}

// @decomp va=0x140c86b80 symbol=ServerScript_Query_C86B80 status=cleaned name=ServerScript_Query_C86B80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_C86B80(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = g_count_165C4D0F8;
    return Push(vm, result);
}

// @decomp va=0x140d14c70 symbol=ServerScript_Query_D14C70 status=cleaned name=ServerScript_Query_D14C70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_D14C70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    auto data = static_cast<u8*>(receiver);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = *reinterpret_cast<signed char*>(data + 0x499);
    return Push(vm, result);
}

// @decomp va=0x140d18bd0 symbol=ServerScript_Query_D18BD0 status=cleaned name=ServerScript_Query_D18BD0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_D18BD0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    auto target = static_cast<ScriptTarget<186>*>(receiver);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = target->methods->query(target);
    return Push(vm, result);
}

// @decomp va=0x140d1d150 symbol=ServerScript_Query_D1D150 status=cleaned name=ServerScript_Query_D1D150 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_D1D150(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    auto target = static_cast<ScriptTarget<142>*>(receiver);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = target->methods->query(target);
    return Push(vm, result);
}

// @decomp va=0x140e6a520 symbol=ServerScript_Query_E6A520 status=cleaned name=ServerScript_Query_E6A520 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_E6A520(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    auto data = static_cast<u8*>(receiver);
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = *reinterpret_cast<signed char*>(data + 0x16f4);
    return Push(vm, result);
}

// @decomp va=0x140e74e50 symbol=ServerScript_Query_E74E50 status=cleaned name=ServerScript_Query_E74E50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_E74E50(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    auto data = static_cast<u8*>(receiver);
    short number = *reinterpret_cast<short*>(data + 0x58);
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = (number != -1 ? int(number) : 0) - 1;
    return Push(vm, result);
}

// @decomp va=0x140e75950 symbol=ServerScript_Query_E75950 status=cleaned name=ServerScript_Query_E75950 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_E75950(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = 4;
    return Push(vm, result);
}

// @decomp va=0x140e6ae70 symbol=ServerScript_Query_E6AE70 status=cleaned name=ServerScript_Query_E6AE70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ServerScript_Query_E6AE70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = 0;
    return Push(vm, result);
}
