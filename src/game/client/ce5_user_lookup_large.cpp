#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptFindUser.
// ---------------------------------------------------------------------------

namespace ClientUserLookup
{
using namespace ScriptBinding;
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" int FindUser_14078D2D0(VM*, const char*, u64, void*);
extern "C" byte g_Users_14D4E7368[];

static DECOMP_NOINLINE u64 ParseUserId_14047C4B0(const char* text)
{
    u64 id = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        while (*text)
        {
            char c = *text++;
            if (c >= '0' && c <= '9')
                id = id * 16 + c - '0';
            else if (c >= 'a' && c <= 'f')
                id = id * 16 + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                id = id * 16 + c - 'A' + 10;
            else
                break;
        }
    }
    else if (text[0] == 39)
        return text[1];
    else
    {
        while (*text >= '0' && *text <= '9')
            id = id * 10 + *text++ - '0';
    }
    return id;
}

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}

static FORCEINLINE int Lookup(VM* vm)
{
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        SQ_ReportError_1408DDB70("Function takes 2 parameters - hardware and uid");
        return 0;
    }
    Value type;
    const char* hardware;
    if (!StringAt(vm, 1, hardware, type) || !hardware[0])
    {
        SQ_ReportError_1408DDB70("First parameter should be hardware name");
        return 0;
    }
    const char* uid;
    if (!StringAt(vm, 2, uid, type))
    {
        SQ_ReportError_1408DDB70("Second parameter should be the userId");
        return 0;
    }
    u64 id = ParseUserId_14047C4B0(uid);
    if (!id)
        return 0;
    return FindUser_14078D2D0(vm, hardware, id, g_Users_14D4E7368);
}

// @decomp va=0x1407a79c0 symbol=ScriptFindUser_1407A79C0 status=cleaned name=ScriptFindUser subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptFindUser_1407A79C0(VM* vm)
{
    int result = Lookup(vm);
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
