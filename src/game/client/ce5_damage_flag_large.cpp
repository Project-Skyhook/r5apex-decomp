#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetDamageFlag.
// ---------------------------------------------------------------------------

namespace ClientDamageFlag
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
    const byte* dataBytes;
};

extern "C" const SQTypeTag g_DamageInfoType_142317F20;
extern "C" const char g_InvalidDamageInfo_14143F260[];
extern "C" u16 g_InvalidSymbol_14286B4D8;
extern "C" Entry* g_Entries_142327DE8;

// @decomp va=0x14082b190 symbol=GetDamageFlag_14082B190 status=cleaned name=GetDamageFlag subsys=client_entities
extern "C" DECOMP_NOINLINE byte GetDamageFlag_14082B190(Value* arg)
{
    void* instance;
    if (arg && (instance = CastType(arg, arg, &g_DamageInfoType_142317F20)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        const byte* data;
        if (info && info->symbol != g_InvalidSymbol_14286B4D8 && (data = g_Entries_142327DE8[info->symbol].dataBytes))
            return data[0x26d];
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    }
    return 0;
}
}
