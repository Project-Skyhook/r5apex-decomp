#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct MapGlobals
{
    u8 pad_00[0x58];
    const char* m_pszMapName;
};

extern "C" MapGlobals* gpGlobals_14D4EC368;
extern "C" const char g_DefaultMap_141324120[];
extern "C" char g_MapNameBuf_16A31CDC0[64];
extern "C" char* strncpy_1411BD6D0(char* dst, const char* src, size_t count);
extern "C" char* strlwr_1411C1878(char* str);
extern "C" RefCounted* SQ_InternString_140B34C60(void*, const char*, int);
}

static FORCEINLINE s32 PushMapName(VM* vm)
{
    const char* mapName = gpGlobals_14D4EC368->m_pszMapName ? gpGlobals_14D4EC368->m_pszMapName : g_DefaultMap_141324120;
    strncpy_1411BD6D0(g_MapNameBuf_16A31CDC0, mapName, 64);
    g_MapNameBuf_16A31CDC0[63] = '\0';
    strlwr_1411C1878(g_MapNameBuf_16A31CDC0);

    SharedState* shared = vm->shared;
    RefCounted* string = SQ_InternString_140B34C60(*reinterpret_cast<void**>(reinterpret_cast<byte*>(shared) + 0x4048), g_MapNameBuf_16A31CDC0, -1);
    Value value;
    value.object = string;
    value.tag = 0x8000010;
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(string) + 0x28) = shared;
    _addcarry_u32(0, string->refs, 1, &string->refs);
    const u32 index = vm->top;
    ++vm->top;
    Value* dest = &vm->stack[index];
    ++string->refs;
    ReplaceSlot(*dest, value);

    if (--string->refs == 0)
        string->Release();
    shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140c86670 size=280 symbol=Script_GetMapName_140C86670 status=cleaned name=Script_GetMapName subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetMapName_140C86670(VM* vm)
{
    return PushMapName(vm);
}
