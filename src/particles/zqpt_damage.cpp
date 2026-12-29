#include "vscript/script_instance.h"


namespace ServerDamage
{
using namespace ScriptBinding;

struct DamageInfo
{
    byte padding[0x34];
    u16 symbol;
    byte reserved[0x3e];
    int flags;
};

extern "C" const SQTypeTag g_DamageInfoType_142348D70;
extern "C" const char g_InvalidDamageInfo_14143F260[];

// @decomp va=0x140BC4E20 symbol=HasDamageFlags_140BC4E20 status=cleaned name=sub_140BC4E20 subsys=particles
extern "C" DECOMP_NOINLINE int HasDamageFlags_140BC4E20(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int mask = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    int result;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        result = (info->flags & mask) == mask;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
        result = 0;
    }
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
}
