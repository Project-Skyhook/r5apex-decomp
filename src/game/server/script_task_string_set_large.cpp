// Server script task string setter.
#include "vscript/script_instance.h"
#include <intrin.h>
#include <string.h>

namespace ServerMutableTasks
{
struct Data
{
    u8 reserved[0x58];
    volatile u16 entityIndex;
    u8 gap[0xcec - 0x5a];
    char fields[13][64];
};

struct Globals
{
    u8 reserved[0x78];
    short* flags;
};
extern Globals* g_globals; // 0x14d4ec368

template<int Index>
static FORCEINLINE char* Modify(Data* self)
{
    char* result = self->fields[Index];
    int number = self->entityIndex;
    if (short(number) != -1)
        _InterlockedOr16(g_globals->flags + short(number) + 32, 0x200);
    return result;
}
}

using namespace ServerMutableTasks;

static DECOMP_NOINLINE char* LookupText(Data* self, int index)
{
    if (index < 0 || index >= 13)
        return nullptr;
    switch (index)
    {
    case 1: return Modify<1>(self);
    case 2: return Modify<2>(self);
    case 3: return Modify<3>(self);
    case 4: return Modify<4>(self);
    case 5: return Modify<5>(self);
    case 6: return Modify<6>(self);
    case 7: return Modify<7>(self);
    case 8: return Modify<8>(self);
    case 9: return Modify<9>(self);
    case 10: return Modify<10>(self);
    case 11: return Modify<11>(self);
    case 12: return Modify<12>(self);
    default: return Modify<0>(self);
    }
}

using namespace ScriptBinding;

extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140c8c180 symbol=SQ_SetTaskString_140C8C180 status=cleaned name=SQ_SetTaskString subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetTaskString_140C8C180(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    const char* text = vm->args[2].stringObject + 0x40;
    char* field = LookupText(static_cast<Data*>(receiver), index);
    if (!field)
        ScriptError_1408DDB70("Given index %d not in range [0,%d).\n", index, 13);
    else
    {
        strncpy(field, text, 64);
        field[63] = 0;
    }
    return Finish(vm, 0);
}
