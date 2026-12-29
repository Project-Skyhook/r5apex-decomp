#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetDamageSymbol, HasDamageFlags.
// ---------------------------------------------------------------------------

namespace ClientDamage
{
using namespace ScriptBinding;

struct DamageInfo
{
    byte padding[0x34];
    u16 symbol;
    byte reserved[0x3e];
    int flags;
};

struct Entry
{
    byte data[16];
    const char* text;
};

extern "C" const SQTypeTag g_DamageInfoType_142317F20;
extern "C" const char g_InvalidDamageInfo_14143F260[];
extern "C" u16 g_InvalidSymbol_14286B4D8;
extern "C" Entry* g_Entries_142327DE8;
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

// @decomp va=0x140843840 symbol=GetDamageSymbol_140843840 status=cleaned name=GetDamageSymbol subsys=client_entities
extern "C" DECOMP_NOINLINE int GetDamageSymbol_140843840(VM* vm)
{
    Value arg = vm->args[1];
    void* instance;
    const char* name;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142317F20)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        const char* text;
        if (info && info->symbol != g_InvalidSymbol_14286B4D8 && (text = g_Entries_142327DE8[info->symbol].text))
            name = text + 6;
        else
            name = nullptr;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
        name = nullptr;
    }
    SQ_PushString_141061A50(vm, name, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140843900 symbol=HasDamageFlags_140843900 status=cleaned name=HasDamageFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int HasDamageFlags_140843900(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int mask = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    int result;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142317F20)))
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
