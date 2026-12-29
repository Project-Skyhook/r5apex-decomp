// Register the client script callback and validate the registration phase.
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int SQVM_RaiseError(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}

extern "C" int phase_1427B6928;
extern "C" u64 registered_1427B6930;
extern "C" bool ReadClientArgs(VM*, const char*, int, byte*, int*);
extern "C" int RegisterClient(const char*, bool, byte, byte*);

static DECOMP_NOINLINE bool ReadArguments_1408DE150(VM* vm, const char* name, int, int top, byte* args, int* count)
{
    return ReadClientArgs(vm, name, top, args, count);
}

static DECOMP_NOINLINE int RegisterFunction_140E41B30(void*, const char* name, bool required, byte count, byte* args)
{
    return RegisterClient(name, required, count, args);
}

extern "C" __declspec(dllexport) bool ReadClientArguments(VM* vm, const char* name, int top, byte* args, int* count)
{
    return ReadArguments_1408DE150(vm, name, 0, top, args, count);
}

extern "C" __declspec(dllexport) int RegisterClientCallback(const char* name, bool required, byte count, byte* args)
{
    return RegisterFunction_140E41B30(nullptr, name, required, count, args);
}
}

// Reuse the incoming context slot for the argument count.
union RegistrationContext
{
    void* context;
    int count;
};

// @decomp va=0x140e42340 symbol=RegisterClientFunction_140E42340 status=cleaned name=RegisterClientFunction subsys=server_and_world
extern "C" int RegisterClientFunction_140E42340(RegistrationContext context, VM* vm, bool required)
{
    const char* name = Name(vm, 1);
    if (phase_1427B6928 < 1)
    {
        DevWarning_8ddb70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
        return -1;
    }
    if (phase_1427B6928 > 2 && (required || phase_1427B6928 != 3))
    {
        DevWarning_8ddb70("Can't register '%s' - Already called BeginRegisteringFunctions().", name);
        return -1;
    }

    byte args[256];
    int& count = context.count;
    count = 0;
    if (!ReadArguments_1408DE150(vm, name, 0, vm->top - *reinterpret_cast<int*>(vm->pad + 0x54), args, &count))
        return -1;
    int result = RegisterFunction_140E41B30(nullptr, name, required, byte(count), args);
    if (result == 2)
    {
        DevWarning_8ddb70("Couldn't register '%s' - not enough room left in buffer", name);
        return -1;
    }
    if (result == 3)
    {
        DevWarning_8ddb70("Client function '%s' already registered.", name);
        return -1;
    }
    if (result == 1)
    {
        DevWarning_8ddb70("Client function '%s' name is too long.", name);
        return -1;
    }
    ++registered_1427B6930;
    return 0;
}
