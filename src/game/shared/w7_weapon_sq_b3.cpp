// @decomp-flags /fp:precise
// Shared weapon Squirrel networked setters with validation and handle assignment.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_WSB3
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_WSB3
{
    u8 pad00[0x28];
    f32 curtime;               // +0x28
    u8 pad2c[0x4c];
    CEdictFlags_WSB3* m_pEdicts; // +0x78
};

struct CLimit_10284e0
{
    u8 pad00[0x10];
    s32 maxVal; // +0x10
};

struct CEntInfo_WSB3
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

struct NetworkChangeListener_WSB3
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" CGlobals_WSB3* g_pGlobals_WSB3;
extern "C" CLimit_10284e0* g_pLimit_10284e0;
extern "C" CEntInfo_WSB3 g_EntList_WSB3[];
extern "C" void* g_TypeDesc_1022090;
extern "C" void* SQ_GetInstance_141056980(VM* vm, const Value* arg, void* typeDesc);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" const char g_Err_10284e0[];
extern "C" const char g_Err_10286c0[];
extern "C" const char g_Err_fe2580[];
extern "C" const char g_Err_fe29e0[];

template<typename T>
static FORCEINLINE T* KeepPtr_WSB3(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkChanged_WSB3(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_WSB3->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid_WSB3(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE void* Resolve_WSB3(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_WSB3* info = &g_EntList_WSB3[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

// @decomp va=0x141025ed0 symbol=SQ_StampCurTime_1025ed0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_StampCurTime_1025ed0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pGlobals_WSB3->curtime;
    struct Entity { u8 reserved[0x144c]; f32 field; };
    auto* entity = static_cast<Entity*>(raw);
    if (entity->field != now)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener_WSB3*>(entity->reserved + 0x1340);
        listener->NetworkStateChanged(&KeepPtr_WSB3(entity)->field);
        entity->field = now;
    }
    return FinishVoid_WSB3(vm);
}

// @decomp va=0x1410284e0 symbol=SQ_SetBoundedMax_10284e0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetBoundedMax_10284e0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < -1 || val >= g_pLimit_10284e0->maxVal)
    {
        LogWarning_1408ddb70(g_Err_10284e0);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0xb38);
        if (*field != val)
        {
            MarkChanged_WSB3(ent);
            *field = val;
        }
    }
    return FinishVoid_WSB3(vm);
}

// @decomp va=0x1410286c0 symbol=SQ_SetNonNegInt_10286c0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetNonNegInt_10286c0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        LogWarning_1408ddb70(g_Err_10286c0);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        if (*reinterpret_cast<s32*>(ent + 0x1560) == 0)
        {
            s32* field = reinterpret_cast<s32*>(ent + 0x155c);
            if (*field != val)
            {
                MarkChanged_WSB3(ent);
                *field = val;
            }
        }
    }
    return FinishVoid_WSB3(vm);
}

// @decomp va=0x140fe2580 symbol=SQ_SetByteRange_fe2580 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetByteRange_fe2580(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 255)
    {
        LogWarning_1408ddb70(g_Err_fe2580, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1218);
        if (*field != val)
        {
            MarkChanged_WSB3(ent);
            *field = val;
        }
    }
    return FinishVoid_WSB3(vm);
}

// @decomp va=0x140fe29e0 symbol=SQ_SetBoundedInt4_fe29e0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetBoundedInt4_fe29e0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        LogWarning_1408ddb70(g_Err_fe29e0, 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1214);
        if (*field != val)
        {
            MarkChanged_WSB3(ent);
            *field = val;
        }
    }
    return FinishVoid_WSB3(vm);
}
