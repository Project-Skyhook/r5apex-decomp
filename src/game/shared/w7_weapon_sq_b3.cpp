// @decomp-flags /fp:precise
// Shared weapon Squirrel networked setters with bounds validation.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x28];
    f32 curtime;            // +0x28
    u8 pad2c[0x4c];
    CEdictFlags* m_pEdicts; // +0x78
};

struct CLimitConfig
{
    u8 pad00[0x10];
    s32 maxVal; // +0x10
};

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" CGlobalVars* g_pGlobals;
extern "C" CLimitConfig* g_pMaxValLimit;
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" const char g_ErrBoundedMax[];
extern "C" const char g_ErrNonNegInt[];
extern "C" const char g_ErrByteRange[];
extern "C" const char g_ErrBoundedInt4[];

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Stamps g_pGlobals->curtime into networked float at +0x144C and notifies the listener at +0x1340.
// @decomp va=0x141025ed0 symbol=SQ_Weapon_StampCurTime144C status=cleaned name=SQ_Weapon_StampCurTime144C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_StampCurTime144C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pGlobals->curtime;
    struct Entity { u8 reserved[0x144c]; f32 field; };
    auto* entity = static_cast<Entity*>(raw);
    if (entity->field != now)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x1340);
        listener->NetworkStateChanged(&KeepPtr(entity)->field);
        entity->field = now;
    }
    return FinishVoid(vm);
}

// Validates val in [-1, g_pMaxValLimit->maxVal) and stores it at networked field +0xB38.
// @decomp va=0x1410284e0 symbol=SQ_Weapon_SetBoundedMaxB38 status=cleaned name=SQ_Weapon_SetBoundedMaxB38 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedMaxB38(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < -1 || val >= g_pMaxValLimit->maxVal)
    {
        ScriptLogWarning(g_ErrBoundedMax);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0xb38);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Validates val >= 0 and updates networked field +0x155C when guard field +0x1560 is zero.
// @decomp va=0x1410286c0 symbol=SQ_Weapon_SetNonNegInt155C status=cleaned name=SQ_Weapon_SetNonNegInt155C subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetNonNegInt155C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNegInt);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        if (*reinterpret_cast<s32*>(ent + 0x1560) == 0)
        {
            s32* field = reinterpret_cast<s32*>(ent + 0x155c);
            if (*field != val)
            {
                MarkEdictChanged(ent);
                *field = val;
            }
        }
    }
    return FinishVoid(vm);
}

// Validates val in [0, 255] and stores it at networked field +0x1218.
// @decomp va=0x140fe2580 symbol=SQ_Weapon_SetByteRange1218 status=cleaned name=SQ_Weapon_SetByteRange1218 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetByteRange1218(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 255)
    {
        ScriptLogWarning(g_ErrByteRange, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1218);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Validates val in [0, 4] and stores it at networked field +0x1214.
// @decomp va=0x140fe29e0 symbol=SQ_Weapon_SetBoundedInt4_1214 status=cleaned name=SQ_Weapon_SetBoundedInt4_1214 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedInt4_1214(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning(g_ErrBoundedInt4, 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x1214);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}
