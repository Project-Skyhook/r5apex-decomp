// @decomp-ltcg
// HUD key press handler Squirrel binding (hud_and_rui).
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace AgW5kHudLtcgSq
{
struct SQTypeTag
{
    u8         pad00[0x18];
    SQTypeTag* m_pBase;
};

struct SQClass
{
    u8         pad00[0xA8];
    SQTypeTag* m_pTypeTag;
};

struct SQInstance
{
    u8       pad00[0x48];
    SQClass* m_pClass;
    void*    m_pUserPointer;
};

struct HudElem
{
    u8    pad00[0x28];
    void* panel;
};

extern "C"
{
    extern SQTypeTag g_HudElemTypeTag;
    extern SQTypeTag g_OtherTypeTag;
    extern s32       g_nNullUserDataWarnCount;
    void DevWarning_8ddb70(const char* fmt, ...);
    void ScriptHud_AddKeyPressHandler(void* elem, const Value* fn);
}

static DECOMP_NOINLINE void* SQ_CastObject(const void* unused, const Value* obj, const SQTypeTag* targetType)
{
    if (!obj)
    {
        if (g_nNullUserDataWarnCount < 1)
            g_nNullUserDataWarnCount++;
        return nullptr;
    }
    if ((obj->type & 0x00408000u) == 0)
        return nullptr;
    SQInstance* inst = reinterpret_cast<SQInstance*>(obj->object);
    void* userPtr = inst->m_pUserPointer;
    if (!userPtr)
        return nullptr;
    if (!targetType)
        return userPtr;
    SQTypeTag* tag = inst->m_pClass->m_pTypeTag;
    if (tag == targetType)
        return userPtr;
    if ((reinterpret_cast<u64>(tag) & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTag* base = tag->m_pBase; base; base = base->m_pBase)
    {
        if (base == targetType)
            return userPtr;
    }
    return nullptr;
}

static FORCEINLINE s32 Finish(VM* vm, s32 count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" __declspec(dllexport) void* __keep_cast_other(const void* u, const Value* o)
{
    return SQ_CastObject(u, o, &g_OtherTypeTag);
}
} // namespace AgW5kHudLtcgSq

using namespace AgW5kHudLtcgSq;

// @decomp va=0x1409b7760 size=169 symbol=HudScript_AddKeyPressHandler_1409B7760 status=cleaned name=sub_1409b7760 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 HudScript_AddKeyPressHandler_1409B7760(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value handler = args[2];
    Value first = args[1];
    const Value* pHandler = (handler.type == 0x01000001u) ? nullptr : &handler;
    HudElem* elem = (first.type == 0x01000001u) ? nullptr : reinterpret_cast<HudElem*>(SQ_CastObject(vm, &first, &g_HudElemTypeTag));
    if (elem)
        ScriptHud_AddKeyPressHandler(elem, pHandler);
    else
        DevWarning_8ddb70("First parameter is not a hud element");
    return Finish(vm, 0);
}
