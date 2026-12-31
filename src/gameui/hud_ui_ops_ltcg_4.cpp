// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/dbg.h"
#include "gameui/hud_script.h"
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include <stdint.h>
#include <cstring>
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include "codecs/miles/sound_event_lookup.h"

// --- Merged from hud_ui_ops_ltcg_17.cpp ---
namespace ag_u0 {
// HUD script binding: EmitSoundOnEntityForLocalPlayerWithSeek.

namespace
{
struct EntityObj
{
    void** vtbl;
    u8     pad_008[0x30];
    u32    m_nEntIndex; // +0x38
};

struct SoundParams
{
    u8    pad_00[0x04];
    s32   m_nMode;     // +0x04
    u32   m_nArg0;     // +0x08
    u8    pad_0C[0x04];
    float m_flSeek;    // +0x10
    u8    pad_14[0x0C];
    u32   m_nEntIndex; // +0x20
};

extern "C"
{
    extern SoundParams g_SoundParams_1655B9640;

    const char* Entity_GetDebugName_1407DC230(EntityObj* ent);
    u64         Sound_Dispatch_140956660(u16 arg);
}

static DECOMP_NOINLINE void Sound_SetName_14095B480(const char* name)
{
    SoundEvents::SetName(name);
}
} // namespace

extern "C" volatile int g_Mode_1655B9644;
extern "C" int g_Source_1655B9648;
extern "C" Vector g_Position_1655B9664;
extern "C" Vector g_EndPosition_1655B9670;
extern "C" float g_Radius_1655B967C;
extern "C" int LookupSource_1409A7410(int);

// @decomp va=0x1409a7380 symbol=EmitSoundAtPosition_1409A7380 status=cleaned name=EmitSoundAtPosition subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u64 EmitSoundAtPosition_1409A7380(int id, const volatile Vector* point, const char* name)
{
    if (!*name)
    {
        DevWarning_8ddb70("%s: Sound name was empty string!\n", "EmitSoundAtPosition_Internal");
        return 0x11cb22cb33cb4402ULL;
    }
    g_Mode_1655B9644 = 1;
    g_Position_1655B9664.x = *PointerOps::ThroughCarry(&point->x);
    const float y = point->y;
    std::memcpy(&g_Position_1655B9664.y, &y, sizeof(y));
    g_Position_1655B9664.z = point->z;
    Sound_SetName_14095B480(name);
    g_Source_1655B9648 = LookupSource_1409A7410(id);
    return Sound_Dispatch_140956660(1);
}

// @decomp va=0x1409a74b0 symbol=EmitProjectileWhizby_1409A74B0 status=cleaned name=EmitProjectileWhizbyForLocalPlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u64 EmitProjectileWhizby_1409A74B0(int id, const volatile Vector* point, const volatile Vector* end, const char* name)
{
    if (!*name)
    {
        DevWarning_8ddb70("%s: Sound name was empty string!\n", "EmitProjectileWhizbyForLocalPlayer");
        return 0x11cb22cb33cb4402ULL;
    }
    g_Mode_1655B9644 = 4;
    g_Position_1655B9664.x = *PointerOps::ThroughCarry(&point->x);
    const float y = point->y;
    std::memcpy(&g_Position_1655B9664.y, &y, sizeof(y));
    g_Position_1655B9664.z = point->z;
    const float endx = end->x;
    std::memcpy(&g_EndPosition_1655B9670.x, &endx, sizeof(endx));
    const float endy = end->y;
    std::memcpy(&g_EndPosition_1655B9670.y, &endy, sizeof(endy));
    const float endz = end->z;
    std::memcpy(&g_EndPosition_1655B9670.z, &endz, sizeof(endz));
    g_Radius_1655B967C = 0.45f;
    Sound_SetName_14095B480(name);
    g_Source_1655B9648 = LookupSource_1409A7410(id);
    return Sound_Dispatch_140956660(1);
}

// @decomp va=0x1409a7600 size=139 symbol=EmitSoundOnEntityForLocalPlayerWithSeek status=cleaned name=EmitSoundOnEntityForLocalPlayerWithSeek subsys=hud_and_rui
extern "C" u64 EmitSoundOnEntityForLocalPlayerWithSeek(EntityObj* ent, const char* soundName, float seek)
{
    if (soundName[0] == '\0')
    {
        if (ent)
        {
            DevWarning_8ddb70(
                "%s: Sound name was empty string! Associated entity debugName is '%s'\n",
                "EmitSoundOnEntityForLocalPlayerWithSeek",
                Entity_GetDebugName_1407DC230(ent));
        }
        else
        {
            DevWarning_8ddb70("%s: Sound name was empty string!\n", "EmitSoundOnEntityForLocalPlayerWithSeek");
        }
        return 0x11cb22cb33cb4402ULL;
    }
    *reinterpret_cast<volatile s32*>(&g_SoundParams_1655B9640.m_nMode) = 3;
    g_SoundParams_1655B9640.m_nEntIndex = ent->m_nEntIndex;
    Sound_SetName_14095B480(soundName);
    g_SoundParams_1655B9640.m_flSeek = seek;
    return Sound_Dispatch_140956660(1);
}
} // namespace ag_u0

// --- Merged from hud_ui_ops_ltcg_18.cpp ---
namespace ag_u1 {
// HUD key press handler Squirrel binding (hud_and_rui).

using namespace ScriptNumeric;

namespace AgW5kHudLtcgSq
{
using ScriptBinding::SQTypeTag;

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
    extern SQTypeTag g_OtherTypeTag;
    extern s32       g_nNullUserDataWarnCount;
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
    HudElem* elem = (first.type == 0x01000001u) ? nullptr : reinterpret_cast<HudElem*>(SQ_CastObject(vm, &first, &g_HudElementType_142337A70));
    if (elem)
        ScriptHud_AddKeyPressHandler(elem, pHandler);
    else
        DevWarning_8ddb70("First parameter is not a hud element");
    return Finish(vm, 0);
}

extern "C" void HudMethod_140986D10(void*, int, const Value*);

// @decomp va=0x1409b7a60 symbol=SQ_HudInvoke_1409B7A60 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409B7A60(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value handler = args[3];
    Value arg = args[1];
    const Value* callback = handler.type == 0x01000001 ? nullptr : &handler;
    int key = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = SQ_CastObject(vm, &arg, &g_HudElementType_142337A70)))
        HudMethod_140986D10(instance, key, callback);
    else
        DevWarning_8ddb70("First parameter is not a hud element");
    return Finish(vm, 0);
}

extern "C" void HudMethod_140986E20(void*, int, const Value*);

// @decomp va=0x1409b79a0 symbol=SQ_HudInvoke_1409B79A0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409B79A0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value handler = args[3];
    Value arg = args[1];
    const Value* callback = handler.type == 0x01000001 ? nullptr : &handler;
    int key = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = SQ_CastObject(vm, &arg, &g_HudElementType_142337A70)))
        HudMethod_140986E20(instance, key, callback);
    else
        DevWarning_8ddb70("First parameter is not a hud element");
    return Finish(vm, 0);
}
} // namespace ag_u1

// --- Merged from hud_ui_ops_ltcg_2.cpp ---
namespace ag_u2 {
// HUD element Squirrel bindings, panel sibling/button helpers, and
// BaseModUI sibling open notification.


namespace AgS4bHudBindings
{

static const u32 OT_NULL          = 0x01000001u;
static const u32 OT_INTEGER       = 0x05000002u;
static const u32 OT_FLOAT         = 0x05000004u;
static const u32 SQOBJECT_NUMERIC = 0x04000000u;

using ScriptBinding::SQTypeTag;

struct SQClass
{
    u8         pad_00[0xA8];
    SQTypeTag* m_pTypeTag; // +0xA8
};

struct SQInstance
{
    u8       pad_00[0x48];
    SQClass* m_pClass;       // +0x48
    void*    m_pUserPointer; // +0x50
};

struct SQObject
{
    u32 _type;
    u32 _pad;
    union
    {
        s32         _int;
        float       _float;
        void*       _ptr;
        SQInstance* _instance;
    } _unVal;
}; // size 0x10

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8    pad_4430[0x08];
    s32   m_nErrorFlag;    // +0x4438
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            _stackbase;    // +0x54
    SQObject*      _stackbasePtr; // +0x58
    SQSharedState* _sharedstate;  // +0x60
    u8             pad_68[0x10];
    s32            _top;          // +0x78
};

struct HudScriptElem
{
    u8    pad_00[0x28];
    void* m_pPanel; // +0x28
};

struct ButtonPanel
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(ButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    bool IsButton()
    {
        typedef bool (*Fn)(ButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x610))(this);
    }
    bool ButtonAction8D8()
    {
        typedef bool (*Fn)(ButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x8D8))(this);
    }
    void SetButtonState8E0(bool val)
    {
        typedef void (*Fn)(ButtonPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8E0))(this, val);
    }
    bool ButtonAction8F8()
    {
        typedef bool (*Fn)(ButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
};

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32& caseInsensitive, const char* name, bool bCreate)
    {
        typedef s32 (*Fn)(IKeyValuesSystem*, s32&, const char*, bool);
        return (*(Fn*)((u8*)vtable + 0x50))(this, caseInsensitive, name, bCreate);
    }
};

struct KeyValues
{
    u32 m_iKeyName;
    u32 pad_04;
    u64 m_u08;
    u64 m_u10;
    u64 m_u18;
    u8  pad_20[0x08];
    s32 m_iDataType;
    u32 pad_2C;
    u64 m_u30;
    u64 m_u38;
    u64 m_u40;
    u8  pad_48[0x08];
}; // size 0x50

extern "C"
{
    extern SQTypeTag        g_TargetTypeTag;
    extern s32              g_NullUserDataWarnCount_169924FF8;
    extern IKeyValuesSystem g_KeyValuesSystem;

    bool CSquirrelVM_PopPendingError(void* handler, SQVM* vm);

    void PanelSlot_Set180(void* panel, void* other);
    void PanelSlot_Set1A8(void* panel, void* other);
    void PanelSlot_Set1D0(void* panel, void* other);
    void PanelSlot_Set1F8(void* panel, void* other);

    void HudElement_Anim_140985320(void* hudElem, s32 x, s32 y, float duration, s32 interp);
    void HudElement_AnimOffsetXY(void* hudElem, s32 x, s32 y, float duration, s32 interp);

    void HudElement_140987790(HudScriptElem* elem, const char* text);
    void HudElement_140981270(HudScriptElem* elem, const char* text);

    void HudElement_140983ab0(HudScriptElem* elem, void* target, const float* color, float a4, float a5, s32 mode);

    void BaseModPanel_OnFocusBase(void* self);
    void BaseModPanel_PostActionDelayed(void* self, KeyValues* msg, float delay);
}

static DECOMP_NOINLINE void* SQ_CastObject_141056980(const void* unused, const SQObject* obj, const SQTypeTag* targetType)
{
    if (!obj)
    {
        if (g_NullUserDataWarnCount_169924FF8 < 1)
            g_NullUserDataWarnCount_169924FF8++;
        return nullptr;
    }
    if ((obj->_type & 0x00408000U) == 0)
        return nullptr;
    SQInstance* pInst = obj->_unVal._instance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (targetType)
    {
        SQTypeTag* pTag = pInst->m_pClass->m_pTypeTag;
        if (pTag == targetType)
            goto success;
        if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
            return nullptr;
        for (SQTypeTag* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
        {
            if (pBase == targetType)
                goto success;
        }
        return nullptr;
    }
success:
    return pUserPtr;
}

static __forceinline HudScriptElem* ResolveHudElem(const void* unused, const SQObject* obj)
{
    if (!obj)
        return nullptr;
    return reinterpret_cast<HudScriptElem*>(SQ_CastObject_141056980(unused, obj, &g_HudElementType_142337A70));
}

template <void (*SetFn)(void*, void*)>
static __forceinline void SetHudSiblingPanel(const SQObject* a, const SQObject* b)
{
    HudScriptElem* elemA = ResolveHudElem(a, a);
    if (!elemA)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return;
    }
    HudScriptElem* elemB = ResolveHudElem(a, b);
    if (elemB)
        SetFn(elemA->m_pPanel, elemB->m_pPanel);
    else
        SetFn(elemA->m_pPanel, nullptr);
}

// @decomp va=0x1409820d0 symbol=HudScript_SetPanelSlot180 status=cleaned name=HudScript_SetPanelSlot180 subsys=hud_and_rui
extern "C" void HudScript_SetPanelSlot180(const SQObject* a, const SQObject* b) { SetHudSiblingPanel<PanelSlot_Set180>(a, b); }
// @decomp va=0x140982180 symbol=HudScript_SetPanelSlot1A8 status=cleaned name=HudScript_SetPanelSlot1A8 subsys=hud_and_rui
extern "C" void HudScript_SetPanelSlot1A8(const SQObject* a, const SQObject* b) { SetHudSiblingPanel<PanelSlot_Set1A8>(a, b); }
// @decomp va=0x140982230 symbol=HudScript_SetPanelSlot1D0 status=cleaned name=HudScript_SetPanelSlot1D0 subsys=hud_and_rui
extern "C" void HudScript_SetPanelSlot1D0(const SQObject* a, const SQObject* b) { SetHudSiblingPanel<PanelSlot_Set1D0>(a, b); }
// @decomp va=0x1409822e0 symbol=HudScript_SetPanelSlot1F8 status=cleaned name=HudScript_SetPanelSlot1F8 subsys=hud_and_rui
extern "C" void HudScript_SetPanelSlot1F8(const SQObject* a, const SQObject* b) { SetHudSiblingPanel<PanelSlot_Set1F8>(a, b); }

// @decomp va=0x140983150 symbol=HudScript_ButtonAction8D8 status=cleaned name=HudScript_ButtonAction8D8 subsys=hud_and_rui
extern "C" bool HudScript_ButtonAction8D8(const SQObject* obj)
{
    HudScriptElem* elem = ResolveHudElem(obj, obj);
    if (!elem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        DevWarning_8ddb70("No Button element with name '%s'.", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
        return false;
    }
    return reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->ButtonAction8D8();
}

// @decomp va=0x1409843e0 symbol=HudScript_ButtonAction8F8 status=cleaned name=HudScript_ButtonAction8F8 subsys=hud_and_rui
extern "C" bool HudScript_ButtonAction8F8(const SQObject* obj)
{
    HudScriptElem* elem = ResolveHudElem(obj, obj);
    if (!elem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        DevWarning_8ddb70("Hud element is not a button. (%s)", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
        return false;
    }
    return reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->ButtonAction8F8();
}

template <bool State>
static __forceinline bool HudScript_SetButtonState(const SQObject* obj)
{
    HudScriptElem* elem = ResolveHudElem(obj, obj);
    if (!elem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        DevWarning_8ddb70("No Button element with name '%s'.", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
        return false;
    }
    reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->SetButtonState8E0(State);
    return true;
}

// @decomp va=0x1409831d0 symbol=HudScript_SetButtonStateTrue status=cleaned name=HudScript_SetButtonStateTrue subsys=hud_and_rui
extern "C" bool HudScript_SetButtonStateTrue(const SQObject* obj) { return HudScript_SetButtonState<true>(obj); }
// @decomp va=0x140983250 symbol=HudScript_SetButtonStateFalse status=cleaned name=HudScript_SetButtonStateFalse subsys=hud_and_rui
extern "C" bool HudScript_SetButtonStateFalse(const SQObject* obj) { return HudScript_SetButtonState<false>(obj); }

static __forceinline s32 ReadSQInt(const SQObject& o)
{
    if (o._type == OT_FLOAT)
        return static_cast<s32>(o._unVal._float);
    return o._unVal._int;
}

static __forceinline float ReadSQFloat(const SQObject& o)
{
    if (o._type == OT_INTEGER)
        return static_cast<float>(o._unVal._int);
    return o._unVal._float;
}

template <void (*AnimFn)(void*, s32, s32, float, s32)>
static __forceinline s32 SQ_HudAnimXYAdapter(void* hudElem, SQVM* vm)
{
    SQObject* base = vm->_stackbasePtr;
    s32 x, y;
    float duration;
    s32 interp = 0;

    if (base[1]._type & SQOBJECT_NUMERIC)
        x = ReadSQInt(base[1]);
    if (base[2]._type & SQOBJECT_NUMERIC)
        y = ReadSQInt(base[2]);
    if (base[3]._type & SQOBJECT_NUMERIC)
        duration = ReadSQFloat(base[3]);

    if (vm->_top - vm->_stackbase >= 5 && (base[4]._type & SQOBJECT_NUMERIC))
        interp = ReadSQInt(base[4]);

    AnimFn(hudElem, x, y, duration, interp);
    return 0;
}

// @decomp va=0x140985250 symbol=SQ_HudElement_Anim140985320 status=cleaned name=SQ_HudElement_Anim140985320 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_Anim140985320(void* hudElem, SQVM* vm) { return SQ_HudAnimXYAdapter<HudElement_Anim_140985320>(hudElem, vm); }
// @decomp va=0x140985500 symbol=SQ_HudElement_AnimOffsetXY status=cleaned name=SQ_HudElement_AnimOffsetXY subsys=hud_and_rui
extern "C" s32 SQ_HudElement_AnimOffsetXY(void* hudElem, SQVM* vm) { return SQ_HudAnimXYAdapter<HudElement_AnimOffsetXY>(hudElem, vm); }

template <void (*StrFn)(HudScriptElem*, const char*)>
static __forceinline s32 SQ_HudStringAdapter(SQVM* vm)
{
    SQObject* base = vm->_stackbasePtr;
    SQObject elemObj = base[1];
    const SQObject* pElem = (elemObj._type == OT_NULL) ? nullptr : &elemObj;
    const char* str = reinterpret_cast<const char*>(base[2]._unVal._ptr);

    if (pElem)
    {
        HudScriptElem* elem = reinterpret_cast<HudScriptElem*>(SQ_CastObject_141056980(vm, pElem, &g_HudElementType_142337A70));
        if (elem)
        {
            StrFn(elem, str + 0x40);
            goto done;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");

done:
    SQSharedState* ss = vm->_sharedstate;
    if (!ss->m_nErrorFlag)
        return 0;
    CSquirrelVM_PopPendingError(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409b72e0 symbol=SQ_HudElement_140987790 status=cleaned name=SQ_HudElement_140987790 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_140987790(SQVM* vm) { return SQ_HudStringAdapter<HudElement_140987790>(vm); }
// @decomp va=0x1409b8fc0 symbol=SQ_HudElement_140981270 status=cleaned name=SQ_HudElement_140981270 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_140981270(SQVM* vm) { return SQ_HudStringAdapter<HudElement_140981270>(vm); }

struct HudImagePanel
{
    byte reserved[0x118];
    byte first;
    byte second;
};

extern "C" void SetPanelImage_1404C95F0(HudImagePanel*, const char*, byte, byte);

static __forceinline void SetHudImage(HudScriptElem* elem, const char* image)
{
    auto* panel = static_cast<HudImagePanel*>(elem->m_pPanel);
    SetPanelImage_1404C95F0(panel, image, panel->second, panel->first);
}

// @decomp va=0x1409b92e0 symbol=SQ_SetPanelImage_1409B92E0 status=cleaned subsys=hud_and_rui
extern "C" s32 SQ_SetPanelImage_1409B92E0(SQVM* vm)
{
    return SQ_HudStringAdapter<SetHudImage>(vm);
}

extern "C" void HudSetLabelImage_140986990(HudScriptElem*, const char*, bool);
static __forceinline s32 SQ_HudImageAdapter(SQVM* vm)
{
    SQObject* base = vm->_stackbasePtr;
    SQObject elemObj = base[1];
    const SQObject* pElem = (elemObj._type == OT_NULL) ? nullptr : &elemObj;
    s32 raw = base[3]._unVal._int;
    const char* str = PointerOps::ThroughCarry(reinterpret_cast<const char*>(base[2]._unVal._ptr));

    if (pElem)
    {
        HudScriptElem* elem = reinterpret_cast<HudScriptElem*>(SQ_CastObject_141056980(vm, pElem, &g_HudElementType_142337A70));
        if (elem)
        {
            HudSetLabelImage_140986990(elem, str + 0x40, raw != 0);
            goto done;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");

done:
    SQSharedState* ss = vm->_sharedstate;
    if (!ss->m_nErrorFlag)
        return 0;
    CSquirrelVM_PopPendingError(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409b8f10 symbol=SQ_SetLabelImage_1409B8F10 status=cleaned subsys=hud_and_rui
extern "C" s32 SQ_SetLabelImage_1409B8F10(SQVM* vm)
{
    return SQ_HudImageAdapter(vm);
}

template <s32 Mode>
static __forceinline s32 SQ_HudTargetAnimAdapter(SQVM* vm)
{
    SQObject* base = vm->_stackbasePtr;
    SQObject elemObj = base[1];
    float f5 = (base[5]._type == OT_FLOAT) ? base[5]._unVal._float : static_cast<float>(base[5]._unVal._int);
    float f4 = (base[4]._type == OT_FLOAT) ? base[4]._unVal._float : static_cast<float>(base[4]._unVal._int);
    SQObject targetObj = base[2];
    void* target = SQ_CastObject_141056980(vm, &targetObj, &g_TargetTypeTag);

    if (elemObj._type != OT_NULL)
    {
        HudScriptElem* elem = reinterpret_cast<HudScriptElem*>(SQ_CastObject_141056980(vm, &elemObj, &g_HudElementType_142337A70));
        if (elem)
        {
            HudElement_140983ab0(elem, target, reinterpret_cast<const float*>(&base[3]._pad), f4, f5, Mode);
            goto done;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");

done:
    SQSharedState* ss = vm->_sharedstate;
    if (!ss->m_nErrorFlag)
        return 0;
    CSquirrelVM_PopPendingError(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409ba1e0 symbol=SQ_HudElement_TargetAnimMode2 status=cleaned name=SQ_HudElement_TargetAnimMode2 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_TargetAnimMode2(SQVM* vm) { return SQ_HudTargetAnimAdapter<2>(vm); }
// @decomp va=0x1409ba2d0 symbol=SQ_HudElement_TargetAnimMode1 status=cleaned name=SQ_HudElement_TargetAnimMode1 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_TargetAnimMode1(SQVM* vm) { return SQ_HudTargetAnimAdapter<1>(vm); }

static __forceinline KeyValues* KeyValues_Ctor(KeyValues* msg, const char* name)
{
    msg->m_iKeyName &= 0xFF000000u;
    reinterpret_cast<u8*>(msg)[3] = 0;
    s32 caseInsensitive = -1;
    msg->m_iDataType = 0;
    msg->m_u38 = 0;
    msg->m_u30 = 0;
    msg->m_u40 = 0;
    msg->m_u08 = 0;
    msg->m_u10 = 0;
    msg->m_u18 = 0;
    s32 sym = g_KeyValuesSystem.GetSymbolForStringCaseSensitive(caseInsensitive, name, true);
    msg->m_iKeyName = (msg->m_iKeyName & 0xFF000000u) | (static_cast<u32>(caseInsensitive) & 0xFFFFFFu);
    reinterpret_cast<u8*>(msg)[3] = static_cast<u8>(sym);
    reinterpret_cast<u16*>(msg)[0x2A / 2] = static_cast<u16>(sym >> 8);
    return msg;
}

// @decomp va=0x140949100 symbol=BaseModPanel_OnSiblingOpened status=cleaned name=shared_vfunc_949100 subsys=hud_and_rui
extern "C" void BaseModPanel_OnSiblingOpened(void* self)
{
    BaseModPanel_OnFocusBase(self);

    KeyValues* raw = reinterpret_cast<KeyValues*>(g_KeyValuesSystem.AllocKeyValuesMemory(0x50));
    KeyValues* msg = raw ? KeyValues_Ctor(raw, "OnSiblingHybridButtonOpened") : nullptr;

    BaseModPanel_PostActionDelayed(self, msg, 0.0f);
}

} // namespace AgS4bHudBindings
} // namespace ag_u2

// --- Merged from hud_ui_ops_ltcg_3.cpp ---
namespace ag_u3 {
// HUD panel user-data/flag helpers, allocator wrappers, event queue record
// insertion, and point-push client update.


namespace AgS4cHudCore
{

struct IMemAlloc
{
    void** vtable;
    void* AllocDebug(size_t size, const char* file, s32 line)
    {
        typedef void* (*Fn)(IMemAlloc*, size_t, const char*, s32);
        return (*(Fn*)((u8*)vtable + 0x00))(this, size, file, line);
    }
    void FreeDebug(void* ptr, const char* file, s32 line)
    {
        typedef void (*Fn)(IMemAlloc*, void*, const char*, s32);
        (*(Fn*)((u8*)vtable + 0x20))(this, ptr, file, line);
    }
};

struct HudNode
{
    u8       pad_00[0x30];
    void*    m_pUserData; // +0x30
    u8       pad_38[0x08];
    void*    m_pOwner;    // +0x40
    u8       pad_48[0x08];
    HudNode* m_pNext;     // +0x50
    HudNode* m_pPrev;     // +0x58
};

struct HudCtx
{
    u8  pad_00[0xFA28];
    s32 m_nSlot; // +0xFA28
};

struct HudPanel
{
    void** vtable;
    void* GetChildList()
    {
        typedef void* (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x170))(this);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    bool IsButton()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x610))(this);
    }
    bool ButtonAction8F8()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
    bool HasOverrideColor()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x628))(this);
    }
    void GetOverrideColor(u32* outColor)
    {
        typedef void (*Fn)(HudPanel*, u32*);
        (*(Fn*)((u8*)vtable + 0x790))(this, outColor);
    }
    u8  pad_008[0xD8];
    u32 m_BaseColor; // +0xE0
    u8  pad_0E4[0x58];
    s32 m_nPosX;     // +0x13C
    s32 m_nPosY;     // +0x140
};

struct HudElemWrapper
{
    u8        pad_00[0x28];
    HudPanel* m_pPanel; // +0x28
    u8        pad_30[0x08];
    HudCtx*   m_pCtx;   // +0x38
    u8        pad_40[0x08];
    HudNode*  m_pHead;  // +0x48
};

struct FlagTarget
{
    u8 pad_00[0x108];
    u8 m_nFlags; // +0x108
};

struct FlagHolder
{
    FlagTarget* m_pTarget; // +0x00
};

struct GlobalHolder
{
    u8         pad_00[0x50];
    FlagTarget m_DefaultTarget; // +0x50
};

struct HudEventEntry
{
    const char* m_pName;   // +0x00
    char*       m_pData;   // +0x08
    u8          m_bArg0;   // +0x10
    u8          m_bArg1;   // +0x11
    s8          m_nLen;    // +0x12
    u8          pad_13[0x05];
}; // size 0x18

struct HudEventQueue
{
    HudEventEntry m_Entries[0x100]; // +0x0000
    char          m_Buffer[0x800];  // +0x1800
    s32           m_nCount;         // +0x2000
    s32           m_nUsed;          // +0x2004
};

struct PushBase
{
    void** vtable;
    void PreUpdate()
    {
        typedef void (*Fn)(PushBase*);
        (*(Fn*)((u8*)vtable + 0x48))(this);
    }
    void PostUpdate()
    {
        typedef void (*Fn)(PushBase*);
        (*(Fn*)((u8*)vtable + 0x40))(this);
    }
    void SetNextThink(float time)
    {
        typedef void (*Fn)(PushBase*, float);
        (*(Fn*)((u8*)vtable + 0x3A0))(this, time);
    }
};

struct GlobalVarsSim
{
    u8    pad_00[0x10];
    float m_flCurTime; // +0x10
};

struct PushIntervalCfg
{
    u8    pad_00[0x68];
    float m_flInterval; // +0x68
};

struct HudVTableHolder
{
    void* vtable;
};

extern "C"
{
    extern IMemAlloc*       g_pMemAlloc;           // 0x14d40b538
    extern IMemAlloc*       CreateMemAlloc_140462930();
    extern void             Hud_Anim_140985320(void* elem, s32 x, s32 y, float duration, s32 mode);
    extern GlobalHolder*    g_pDefaultFlagHolder;  // 0x1693c2a98
    extern HudNode*         Hud_FindNode_14098dc90(void* ctx, void* panel, const char* name);
    extern PushIntervalCfg* g_pPushInterval;       // 0x142334828
    extern GlobalVarsSim*   g_pGlobalVars;         // 0x14171f448
    extern void*            g_HudSimpleVTable;     // 0x16721d310
    extern void*            CRT_memmove(void* dst, const void* src, size_t len);
}

static IMemAlloc* EnsureMemAlloc()
{
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc)
    {
        alloc = CreateMemAlloc_140462930();
        g_pMemAlloc = alloc;
    }
    return alloc;
}

static FlagTarget* ResolveFlagTarget(FlagHolder* holder)
{
    if (holder->m_pTarget)
        return holder->m_pTarget;
    GlobalHolder* def = g_pDefaultFlagHolder;
    return def ? &def->m_DefaultTarget : nullptr;
}

// @decomp va=0x14097b4c0 symbol=Hud_SetFlag10 status=cleaned name=Hud_SetFlag10 subsys=hud_and_rui
extern "C" void Hud_SetFlag10(FlagHolder* holder)
{
    ResolveFlagTarget(holder)->m_nFlags |= 0x10;
}

// @decomp va=0x14097b4f0 symbol=Hud_ClearFlag10 status=cleaned name=Hud_ClearFlag10 subsys=hud_and_rui
extern "C" void Hud_ClearFlag10(FlagHolder* holder)
{
    ResolveFlagTarget(holder)->m_nFlags &= ~0x10;
}

// @decomp va=0x1409592b0 symbol=Hud_InitVTableRetTrue status=cleaned name=Hud_InitVTableRetTrue subsys=hud_and_rui
extern "C" s32 Hud_InitVTableRetTrue(HudVTableHolder* self)
{
    self->vtable = g_HudSimpleVTable;
    return 1;
}

// @decomp va=0x1409854d0 symbol=HudElement_AnimAtCurrentPos status=cleaned name=HudElement_AnimAtCurrentPos subsys=hud_and_rui
extern "C" void HudElement_AnimAtCurrentPos(HudElemWrapper* elem, float duration, s32 mode)
{
    HudPanel* p = elem->m_pPanel;
    Hud_Anim_140985320(elem, p->m_nPosX, p->m_nPosY, duration, mode);
}

// @decomp va=0x14098dd80 symbol=Hud_LookupPanelUserData status=cleaned name=Hud_LookupPanelUserData subsys=hud_and_rui
extern "C" void* Hud_LookupPanelUserData(FlagHolder* holder, const char* name)
{
    HudNode* node = Hud_FindNode_14098dc90(holder, ResolveFlagTarget(holder), name);
    if (!node)
        return nullptr;
    return node->m_pUserData;
}

// @decomp va=0x140951ce0 symbol=C_Portal_PointPush_Update status=cleaned name=C_Portal_PointPush::vfunc_2 subsys=hud_and_rui
extern "C" void C_Portal_PointPush_Update(u8* selfIface)
{
    PushBase* self = (PushBase*)(selfIface - 0x20);
    self->PreUpdate();
    self->PostUpdate();
    self->SetNextThink(g_pPushInterval->m_flInterval + g_pGlobalVars->m_flCurTime);
}

// @decomp va=0x14098e0f0 symbol=Hud_GetChildPanelUserData status=cleaned name=Hud_GetChildPanelUserData subsys=hud_and_rui
extern "C" void* Hud_GetChildPanelUserData(HudElemWrapper* elem)
{
    void* list = elem->m_pPanel->GetChildList();
    if (!list)
        return nullptr;
    s32 slot = elem->m_pCtx->m_nSlot;
    HudNode* node = *(HudNode**)((u8*)list + (s64)slot * 8 + 0x150);
    if (!node)
        return nullptr;
    return node->m_pUserData;
}

// @decomp va=0x140982c30 symbol=Hud_GetAlpha status=cleaned name=Hud_GetAlpha subsys=hud_and_rui
extern "C" u32 Hud_GetAlpha(HudElemWrapper* elem)
{
    u32 color;
    if (elem->m_pPanel->HasOverrideColor())
    {
        elem->m_pPanel->GetOverrideColor(&color);
    }
    else
    {
        color = elem->m_pPanel->m_BaseColor;
    }
    return color >> 24;
}

// @decomp va=0x140984460 symbol=Hud_ButtonAction8F8 status=cleaned name=Hud_ButtonAction8F8 subsys=hud_and_rui
extern "C" bool Hud_ButtonAction8F8(HudElemWrapper* elem)
{
    if (!elem->m_pPanel->IsButton())
    {
        DevWarning_8ddb70("Hud element is not a button. (%s)", elem->m_pPanel->GetName());
        return false;
    }
    return elem->m_pPanel->ButtonAction8F8();
}

// @decomp va=0x1409592c0 symbol=Hud_MemAllocWrapper status=cleaned name=Hud_MemAllocWrapper subsys=hud_and_rui
extern "C" void* Hud_MemAllocWrapper(size_t size, const char* file, s32 line)
{
    return EnsureMemAlloc()->AllocDebug(size, file, line);
}

// @decomp va=0x14098de40 symbol=Hud_LinkAndGetUserData status=cleaned name=Hud_LinkAndGetUserData subsys=hud_and_rui
extern "C" void* Hud_LinkAndGetUserData(HudElemWrapper* elem, const char* name)
{
    HudNode* node = Hud_FindNode_14098dc90(elem->m_pCtx, elem->m_pPanel, name);
    if (!node)
        return nullptr;
    if (!node->m_pOwner)
    {
        node->m_pOwner = elem;
        if (elem->m_pHead)
            elem->m_pHead->m_pNext = node;
        node->m_pPrev = elem->m_pHead;
        elem->m_pHead = node;
    }
    return node->m_pUserData;
}

// @decomp va=0x140959320 symbol=Hud_MemFreeDebug status=cleaned name=Hud_MemFreeDebug subsys=hud_and_rui
extern "C" void Hud_MemFreeDebug(void* ptr, void* unused, const char* file, s32 line)
{
    if (!ptr)
        return;
    EnsureMemAlloc()->FreeDebug(ptr, file, line);
}

// @decomp va=0x14098f880 symbol=Hud_AppendEventRecord status=cleaned name=Hud_AppendEventRecord subsys=hud_and_rui
extern "C" bool Hud_AppendEventRecord(HudEventQueue* queue, const char* name, u8 arg0, u8 arg1, s8 len, const void* data)
{
    if ((s32)len > (0x800 - queue->m_nUsed))
        return false;
    s32 idx = queue->m_nCount;
    if (idx == 0x100)
        return false;
    HudEventEntry* entry = &queue->m_Entries[idx];
    queue->m_nCount = idx + 1;
    entry->m_pName = name;
    entry->m_bArg1 = arg1;
    entry->m_bArg0 = arg0;
    entry->m_nLen = len;
    char* dst = queue->m_Buffer + queue->m_nUsed;
    entry->m_pData = dst;
    CRT_memmove(dst, data, (size_t)(s64)len);
    queue->m_nUsed += (s32)len;
    return true;
}

} // namespace AgS4cHudCore
} // namespace ag_u3

// --- Merged from hud_ui_ops_ltcg_4.cpp ---
namespace ag_u4 {
// HUD button state/input/think handlers, progress bar entity binding, binding
// cleanup, entity animation flag check, and button disable helper.


namespace AgS4cHudWidgets
{

struct HudButtonPanel
{
    void** vtable;
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(HudButtonPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x88))(this, alpha);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void SetEnabled(bool enabled)
    {
        typedef void (*Fn)(HudButtonPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x1F0))(this, enabled);
    }
    bool IsDepressed()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool HasFocus()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    bool IsProgressBar()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x630))(this);
    }
    void SetSelected(bool selected)
    {
        typedef void (*Fn)(HudButtonPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, selected);
    }
    bool IsSelected()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x8D0))(this);
    }
    void SetStateSlot(s32 slot, bool flag)
    {
        typedef void (*Fn)(HudButtonPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, slot, flag);
    }
    u8    pad_008[0x308];
    u32   m_hProgressEntity; // +0x310
    u8    pad_314[0x174];
    u8    m_bForceHandle;    // +0x488
    u8    pad_489[0x07];
    s32   m_nThinkMode;      // +0x490
    s32   m_nActionType;     // +0x494
    u8    pad_498[0x70];
    s32   m_nRepeatCount;    // +0x508
    float m_flNextRepeat;    // +0x50C
};

struct HudCtx
{
    u8    pad_00[0xFA20];
    void* m_pScriptState; // +0xFA20
};

struct HudElemWrapper
{
    u8              pad_00[0x28];
    HudButtonPanel* m_pPanel;   // +0x28
    u8              pad_30[0x08];
    HudCtx*         m_pCtx;     // +0x38
    u8              pad_40[0x228];
    u32*            m_pBinding; // +0x268
};

struct SoundEntRef
{
    u8  pad_00[0x08];
    u32 m_nRef; // +0x08
};

struct EntityObj
{
    void** vtable;
    void* GetBaseAnim()
    {
        typedef void* (*Fn)(EntityObj*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
    u8  pad_008[0x30];
    u32 m_nEntIndex; // +0x38
};

struct EntitySlot
{
    u8         pad_00[0x08];
    EntityObj* m_pEntity; // +0x08
    u8         pad_10[0x10];
}; // size 0x20

struct EntitySlotAlt
{
    u8         pad_00[0x28];
    EntityObj* m_pEntity; // +0x28
};

struct BaseAnimObj
{
    u8    pad_00[0x2220];
    void* m_pData; // +0x2220
};

struct EngineCheckIface
{
    void** vtable;
    bool CheckFlagC28(void* data)
    {
        typedef bool (*Fn)(EngineCheckIface*, void*);
        return (*(Fn*)((u8*)vtable + 0xC28))(this, data);
    }
};

struct ILocalizeIface
{
    void** vtable;
    const char* Find(const char* token)
    {
        typedef const char* (*Fn)(ILocalizeIface*, const char*);
        return (*(Fn*)((u8*)vtable + 0x58))(this, token);
    }
    void ConvertANSIToUnicode(const char* ansi, u16* unicode, s32 bufBytes)
    {
        typedef void (*Fn)(ILocalizeIface*, const char*, u16*, s32);
        (*(Fn*)((u8*)vtable + 0x70))(this, ansi, unicode, bufBytes);
    }
};

extern "C"
{
    extern u8                g_bGlobalInputFlag;   // 0x14d410873
    extern ILocalizeIface*   g_pLocalize;          // 0x14d40b388
    extern u8                g_EntitySlotsBase[];  // 0x141f33f50
    extern EngineCheckIface* g_pEngineCheck;       // 0x14d415040
    extern void              HudButton_FinishSetSelected_140948760(HudButtonPanel* self);
    extern s32               KeyCode_ToButton_1402298b0(s32 code);
    extern bool              HudButton_HandleKey_140926900(HudButtonPanel* self, s32 btn, bool flag);
    extern void              HudButton_BaseKeyPressed_140499fa0(HudButtonPanel* self, s32 code);
    extern void              HudButton_TriggerAction_1409447e0(HudButtonPanel* self);
    extern s32               HudButton_GetActionState_140944f10(HudButtonPanel* self);
    extern double            Plat_FloatTime_140466c00();
    extern void              HudButton_BaseThink_1404c6a70(HudButtonPanel* self);
    extern void              Binding_Unregister_140b34440(void* table, void* binding);
    extern void              CRT_delete_sized_14117fcf0(void* ptr, size_t size);
    extern void*             __dynamic_cast_14119fa5c(void* ptr, s32 vfdelta, void* srcType, void* dstType, s32 isRef);
    extern u8                g_SrcType_142883450;  // 0x142883450
    extern u8                g_DstType_14288dc98;  // 0x14288dc98
}

// @decomp va=0x140948870 symbol=HudButton_SetSelectedState status=cleaned name=shared_vfunc_948870 subsys=hud_and_rui
extern "C" void HudButton_SetSelectedState(HudButtonPanel* self, bool selected)
{
    if (self->HasFocus())
        self->SetAlpha(0);

    if (selected)
    {
        self->SetStateSlot(1, true);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, false);
    }
    else
    {
        self->SetStateSlot(1, false);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, true);
    }
    HudButton_FinishSetSelected_140948760(self);
}

// @decomp va=0x140948940 symbol=HudButton_OnKeyCodePressed status=cleaned name=shared_vfunc_948940 subsys=hud_and_rui
extern "C" void HudButton_OnKeyCodePressed(HudButtonPanel* self, s32 code)
{
    bool force = (self->m_bForceHandle != 0 || g_bGlobalInputFlag != 0);
    if (self->HasFocus() && force)
    {
        if (HudButton_HandleKey_140926900(self, KeyCode_ToButton_1402298b0(code), false))
            return;
    }

    bool wasSelected = self->IsSelected();
    HudButton_BaseKeyPressed_140499fa0(self, code);
    if (wasSelected && !self->IsSelected())
    {
        self->SetSelected(true);
    }
}

// @decomp va=0x1409468b0 symbol=HudButton_OnThink status=cleaned name=shared_vfunc_9468b0 subsys=hud_and_rui
extern "C" void HudButton_OnThink(HudButtonPanel* self)
{
    switch (self->m_nThinkMode)
    {
    case 1:
        self->SetEnabled(true);
        break;
    case 2:
        if (self->IsDepressed())
            HudButton_TriggerAction_1409447e0(self);
        break;
    }

    if (self->m_nActionType == 10 && HudButton_GetActionState_140944f10(self) == 2)
    {
        float now = (float)Plat_FloatTime_140466c00();
        if (now > self->m_flNextRepeat + 0.08f)
        {
            self->m_nRepeatCount++;
            self->m_flNextRepeat = now;
        }
    }

    HudButton_BaseThink_1404c6a70(self);
}

// @decomp va=0x140980230 symbol=HudProgressBar_SetEntity status=cleaned name=HudProgressBar_SetEntity subsys=hud_and_rui
extern "C" void HudProgressBar_SetEntity(HudElemWrapper* elem, SoundEntRef* ent)
{
    if (!elem->m_pPanel->IsProgressBar())
    {
        DevWarning_8ddb70("Hud element is not a progress bar. (%s)", elem->m_pPanel->GetName());
        return;
    }
    if (ent)
        elem->m_pPanel->m_hProgressEntity = ent->m_nRef;
    else
        elem->m_pPanel->m_hProgressEntity = 0xFFFFFFFFu;
}

// @decomp va=0x140986c40 symbol=HudElement_ClearBindingHandler status=cleaned name=HudElement_ClearBindingHandler subsys=hud_and_rui
extern "C" void HudElement_ClearBindingHandler(HudElemWrapper* elem)
{
    u32* binding = elem->m_pBinding;
    if (!binding)
    {
        DevWarning_8ddb70("Tried to clear binding handler on hud element that has no binding handler");
        binding = elem->m_pBinding;
        if (!binding)
        {
            elem->m_pBinding = nullptr;
            return;
        }
    }
    if (*binding & 0x08000000u)
    {
        void* state = elem->m_pCtx->m_pScriptState;
        void* vm = *(void**)((u8*)state + 0x08);
        void* ss = *(void**)((u8*)vm + 0x60);
        Binding_Unregister_140b34440((u8*)ss + 0x4050, binding);
    }
    CRT_delete_sized_14117fcf0(binding, 0x10);
    elem->m_pBinding = nullptr;
}

// @decomp va=0x1409a8320 symbol=Hud_CheckEntityFlagC28 status=cleaned name=Hud_CheckEntityFlagC28 subsys=hud_and_rui
extern "C" bool Hud_CheckEntityFlagC28(s32 entIndex)
{
    EntityObj* ent = nullptr;
    s32 shifted = entIndex + 1;
    if (shifted <= -2)
    {
        s32 idx = 0x3FFE - shifted;
        ent = ((EntitySlot*)(g_EntitySlotsBase + (s64)idx * 0x20))->m_pEntity;
    }
    else if (shifted >= 0)
    {
        ent = ((EntitySlotAlt*)(g_EntitySlotsBase + (s64)entIndex * 0x20))->m_pEntity;
    }
    if (!ent)
        return false;
    BaseAnimObj* anim = (BaseAnimObj*)ent->GetBaseAnim();
    if (!anim)
        return false;
    return g_pEngineCheck->CheckFlagC28(anim->m_pData);
}

// @decomp va=0x1409447e0 symbol=Demo_DisableButton status=cleaned name=Demo_DisableButton subsys=hud_and_rui
extern "C" void Demo_DisableButton(void* panel)
{
    HudButtonPanel* btn = (HudButtonPanel*)__dynamic_cast_14119fa5c(panel, 0, &g_SrcType_142883450, &g_DstType_14288dc98, 0);
    if (btn)
    {
        btn->SetEnabled(false);
        const char* localized = g_pLocalize->Find("#L4D360UI_MainMenu_DemoVersion");
        if (!localized)
            localized = "";
        u16 wideBuf[0x100];
        g_pLocalize->ConvertANSIToUnicode(localized, wideBuf, sizeof(wideBuf));
    }
}

} // namespace AgS4cHudWidgets
} // namespace ag_u4

// --- Merged from hud_ui_ops_ltcg_5.cpp ---
namespace ag_u5 {
// HUD and BaseModUI helpers: progress bar setters, element color/visibility
// synchronization, hierarchy attachment, script vector removal, loading
// progress completion, and video options selection handler.


namespace AgS4dHudCore
{

struct HudPanel
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void Invalidate()
    {
        typedef void (*Fn)(HudPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetColor218(u32 c)
    {
        typedef void (*Fn)(HudPanel*, u32);
        (*(Fn*)((u8*)vtable + 0x218))(this, c);
    }
    void SetFlag470(bool b)
    {
        typedef void (*Fn)(HudPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x470))(this, b);
    }
    bool IsImagePanel()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x628))(this);
    }
    bool IsProgressBar()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x630))(this);
    }
    void SetBarRange(s32 a, s32 b)
    {
        typedef void (*Fn)(HudPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, a, b);
    }
    void SetImageColor(u32 c)
    {
        typedef void (*Fn)(HudPanel*, u32);
        (*(Fn*)((u8*)vtable + 0x798))(this, c);
    }
    void OnFinish838()
    {
        typedef void (*Fn)(HudPanel*);
        (*(Fn*)((u8*)vtable + 0x838))(this);
    }
    u8  pad_008[0x2D8];
    f32 m_flProgress; // +0x2E0
    u32 m_nZeroA;     // +0x2E4
    u32 m_nZeroB;     // +0x2E8
    u32 m_nZeroC;     // +0x2EC
};

struct IVGuiPanelMgr
{
    void** vtable;
    void Func250(bool b)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, bool);
        (*(Fn*)((u8*)vtable + 0x250))(this, b);
    }
};

struct HudElemWrapper
{
    u8        pad_00[0x28];
    HudPanel* m_pPanel; // +0x28
};

struct HudNode
{
    u8       pad_00[0x28];
    void*    m_pPanel;    // +0x28
    u8       pad_30[0x10];
    HudNode* m_pOwner;    // +0x40
    u8       pad_48[0x18];
    char     m_szName[1]; // +0x60
};

struct HudPanelHolder
{
    void* m_pPanel; // +0x00
};

struct GlobalHolder
{
    u8   pad_00[0x50];
    char m_DefaultPanel[1]; // +0x50
};

struct PanelMgr
{
    u8  pad_00[0x2E4];
    u16 m_nSlot; // +0x2E4
};

struct ColorRGBA
{
    u8 r, g, b, a;
};

struct ScriptVal20
{
    u32 m_a;
    u32 m_b;
    u32 m_c;
    u32 m_d;
    u32 m_e;
}; // size 0x14

struct ScriptVec
{
    ScriptVal20* m_pData; // +0x00
    u8           pad_08[0x10];
    s32          m_nCount; // +0x18
};

struct VideoMode
{
    s32 w;
    s32 h;
};

struct MatSys
{
    void** vtable;
    VideoMode* GetCurrentMode()
    {
        typedef VideoMode* (*Fn)(MatSys*);
        return (*(Fn*)((u8*)vtable + 0x180))(this);
    }
};

struct VideoOptsPanel
{
    void** vtable;
    void OnApply848()
    {
        typedef void (*Fn)(VideoOptsPanel*);
        (*(Fn*)((u8*)vtable + 0x848))(this);
    }
    u8    pad_008[0x3E8];
    void* m_pResCombo;     // +0x3F0
    void* m_pAspectCombo;  // +0x3F8
    void* m_pModeCombo;    // +0x400
};

struct HybridButton
{
    void** vtable;
    u8    pad_08[0x458];
    u32   m_nFlags; // +0x460 bit 5
    u8    pad_464[0x244];
    void* m_pSubA;  // +0x6A8
    void* m_pSubB;  // +0x6B0
    void* m_pSubC;  // +0x6B8
};

extern "C"
{
    extern u8             g_bLoadFlag_14d4d975e;
    extern u8*            g_pLoadObj_14d4dcfc0;
    extern HudPanel*      g_pLoadPanel_14d4dcfe8;
    extern IVGuiPanelMgr* g_pSurface_14d40b3b0;
    extern GlobalHolder*  g_pGlobalHolder_1693c2a98;
    extern MatSys*        g_pMatSys_14d40b378;

    extern void      HudScriptError_1408ddb70(const char* fmt, ...);
    extern void*     FindChildByName_1404c4d30(void* parent, const char* name, s32 flags);
    extern void      AttachNode_14097da90(HudNode* node, void* panel);
    extern void      LoadProg_14094afe0(HudPanel* self);
    extern PanelMgr* GetPanelMgr_1404847a0();
    extern void      PanelInvalidate_140487c80(PanelMgr* mgr, HudPanel* p, u16 slot, u16 maxSlot);
    extern void      ScriptReleaseVal_1408ad630(void* p);
    extern int       sscanf_1401dbd60(const char* s, const char* fmt, ...);
    extern void      Video_UpdateMode_1409ad2f0(VideoOptsPanel* self);
}

// @decomp va=0x14097fd60 symbol=sub_14097fd60 status=cleaned name=sub_14097fd60 subsys=hud_and_rui
void sub_14097fd60(HudElemWrapper* self, s32 a, s32 b)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        HudScriptError_1408ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->SetBarRange(a, b);
}

// @decomp va=0x14098db30 symbol=sub_14098db30 status=cleaned name=sub_14098db30 subsys=hud_and_rui
void sub_14098db30(HudPanelHolder* holder, HudNode* node)
{
    if (node->m_pPanel)
        return;
    void* parent;
    if (node->m_pOwner)
    {
        sub_14098db30(holder, node->m_pOwner);
        parent = node->m_pOwner->m_pPanel;
        if (!parent)
            return;
    }
    else
    {
        parent = holder->m_pPanel;
        if (!parent)
        {
            GlobalHolder* g = g_pGlobalHolder_1693c2a98;
            parent = g ? g->m_DefaultPanel : nullptr;
        }
    }
    void* child = FindChildByName_1404c4d30(parent, node->m_szName, 0);
    if (child)
        AttachNode_14097da90(node, child);
}

// @decomp va=0x14097f9b0 symbol=sub_14097f9b0 status=cleaned name=sub_14097f9b0 subsys=hud_and_rui
void sub_14097f9b0(HudElemWrapper* self, f32 val)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        HudScriptError_1408ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    HudPanel* p = self->m_pPanel;
    p->m_flProgress = val;
    p->m_nZeroA = 0;
    p->m_nZeroB = 0;
    p->m_nZeroC = 0;
    p->Invalidate();
}

// @decomp va=0x14094af70 symbol=BaseModUI_LoadingProgress_vfunc_268 status=cleaned name=BaseModUI::LoadingProgress::vfunc_268 subsys=hud_and_rui
void BaseModUI_LoadingProgress_vfunc_268(HudPanel* self)
{
    g_pLoadObj_14d4dcfc0[0x406] = 0;
    if (g_bLoadFlag_14d4d975e)
    {
        g_bLoadFlag_14d4d975e = 0;
        self->SetFlag470(true);
        g_pSurface_14d40b3b0->Func250(true);
        g_pLoadPanel_14d4dcfe8->SetFlag470(true);
    }
    LoadProg_14094afe0(self);
    self->OnFinish838();
}

// @decomp va=0x140982390 symbol=sub_140982390 status=cleaned name=sub_140982390 subsys=hud_and_rui
void sub_140982390(HudElemWrapper* self, u8 r, u8 g, u8 b, u8 a)
{
    ColorRGBA c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    u32 packed = *(u32*)&c;
    if (self->m_pPanel->IsImagePanel())
        self->m_pPanel->SetImageColor(packed);
    else
        self->m_pPanel->SetColor218(packed);
    HudPanel* p = self->m_pPanel;
    PanelMgr* mgr = GetPanelMgr_1404847a0();
    PanelInvalidate_140487c80(mgr, p, mgr->m_nSlot, 0xFFFF);
}

// @decomp va=0x1409b0db0 symbol=sub_1409b0db0 status=cleaned name=sub_1409b0db0 subsys=hud_and_rui
void sub_1409b0db0(ScriptVec* vec, s32 idx)
{
    ScriptReleaseVal_1408ad630((u8*)(vec->m_pData + idx) + 8);
    s32 count = vec->m_nCount;
    if (count > 0)
    {
        if (idx != count - 1)
        {
            vec->m_pData[idx] = vec->m_pData[count - 1];
            count = vec->m_nCount;
        }
        vec->m_nCount = count - 1;
    }
}

// @decomp va=0x1409af5b0 symbol=VideoOptionsPanel_vfunc_266 status=cleaned name=VideoOptionsPanel::vfunc_266 subsys=hud_and_rui
void VideoOptionsPanel_vfunc_266(VideoOptsPanel* self, void* combo, const char* text)
{
    if (combo == self->m_pResCombo)
    {
        VideoMode* mode = g_pMatSys_14d40b378->GetCurrentMode();
        s32 w = 0, h = 0;
        sscanf_1401dbd60(text, "%i x %i", &w, &h);
        if (mode->w != w || mode->h != h)
            self->OnApply848();
    }
    else if (combo == self->m_pModeCombo)
    {
        Video_UpdateMode_1409ad2f0(self);
    }
    else if (combo == self->m_pAspectCombo)
    {
        self->OnApply848();
    }
}

// @decomp va=0x140948760 symbol=sub_140948760 status=cleaned name=sub_140948760 subsys=hud_and_rui
void sub_140948760(HybridButton* self)
{
    typedef bool (*FnBool)(void*);
    typedef void (*FnSetBool)(void*, bool);
    typedef void (*FnState)(void*, s32, bool);

    if (self->m_pSubA)
    {
        ((FnSetBool)(*(void***)self->m_pSubA)[0x1F0 / 8])(self->m_pSubA, ((FnBool)self->vtable[0x1F8 / 8])(self));
        ((FnSetBool)(*(void***)self->m_pSubA)[0xA08 / 8])(self->m_pSubA, ((self->m_nFlags >> 5) & 1) != 0);
    }
    if (self->m_pSubB)
    {
        ((FnSetBool)(*(void***)self->m_pSubB)[0x1F0 / 8])(self->m_pSubB, ((FnBool)self->vtable[0x1F8 / 8])(self));
        ((FnSetBool)(*(void***)self->m_pSubB)[0xA08 / 8])(self->m_pSubB, ((self->m_nFlags >> 5) & 1) != 0);
    }
    if (self->m_pSubC)
    {
        ((FnSetBool)(*(void***)self->m_pSubC)[0x1F0 / 8])(self->m_pSubC, ((FnBool)self->vtable[0x1F8 / 8])(self));
        if (((FnBool)(*(void***)self->m_pSubC)[0x610 / 8])(self->m_pSubC))
            ((FnState)(*(void***)self->m_pSubC)[0x9A8 / 8])(self->m_pSubC, 5, ((self->m_nFlags >> 5) & 1) != 0);
    }
}

} // namespace AgS4dHudCore
} // namespace ag_u5

// --- Merged from hud_ui_ops_ltcg_6.cpp ---
namespace ag_u6 {
// HUD and RUI matched functions (< 400 B).


namespace AgS4eHudCore {

// ---------------------------------------------------------------------------
// 0x14096d500 (180 B) sub_14096d500
// ---------------------------------------------------------------------------
struct GameState {
    u8  pad_00[0x1FF];
    u8  m_bActive;     // +0x1FF
    u8  pad_200[0x10];
    u8  m_Entries[0xF0A4];
    s32 m_nCount;      // +0xF2B4
};

struct PlayerEnt {
    u8  pad_00[0x2220];
    u64 m_nKey;        // +0x2220
};

struct IEngine {
    void** vtable;
    bool IsFlag348() {
        typedef bool (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0x348))(this);
    }
    bool IsFlag7E8() {
        typedef bool (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0x7E8))(this);
    }
    GameState* GetStateD58() {
        typedef GameState* (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0xD58))(this);
    }
};

static inline bool HasPlayerEntry(GameState* st, PlayerEnt* player) {
    for (s32 i = 0; i < st->m_nCount; ++i) {
        u8* e = (u8*)st + i * 0x1D8;
        if (e[0x210] && *(u64*)(e + 0x318) == player->m_nKey)
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x14095bb10 (218 B) sub_14095bb10
// ---------------------------------------------------------------------------
struct FnvEntry {
    u32 next;          // +0x00
    u32 pad04;
    u64 hash;          // +0x08
    u8  pad10[0x20];
}; // size 0x30

struct StrObj {
    u32         pad00;
    s32         type;  // +0x04
    u8          pad08[0x410];
    const char* name;  // +0x418
};

// ---------------------------------------------------------------------------
// 0x140985fc0 (171 B) sub_140985fc0
// ---------------------------------------------------------------------------
static const u32 OT_INTEGER       = 0x05000002u;
static const u32 OT_FLOAT         = 0x05000004u;
static const u32 SQOBJECT_NUMERIC = 0x04000000u;

struct SQObject {
    u32 _type;
    u32 _pad;
    union {
        s32   _int;
        float _float;
        void* _ptr;
    } _unVal;
}; // size 0x10

struct SQVM {
    u8        pad_00[0x54];
    s32       _stackbase;    // +0x54
    SQObject* _stackbasePtr; // +0x58
    void*     _sharedstate;  // +0x60
    u8        pad_68[0x10];
    s32       _top;          // +0x78
};

static __forceinline s32 ReadSQInt(const SQObject& o) {
    if (o._type == OT_FLOAT)
        return static_cast<s32>(o._unVal._float);
    return o._unVal._int;
}

static __forceinline float ReadSQFloat(const SQObject& o) {
    if (o._type == OT_INTEGER)
        return static_cast<float>(o._unVal._int);
    return o._unVal._float;
}

extern "C" {
    extern IEngine*    g_pEngine_14d415040;
    extern u32         g_FnvBuckets_14d4e0ae8[];
    extern FnvEntry*   g_FnvEntries_14d4e4ae8;
    extern u64         g_FnvCountA_14d4df248;
    extern u64         g_FnvCountB_14d4df250;
    extern const char  g_szFnPrefix_14149b290[];
    extern const char  g_szTooManyArgs_14149b240[];

    void HudOp_140986540(void* ctx, s32 a, float b, float zero, s32 d);
    void Error_1408ddb70(const char* fmt, const char* funcName);
}

// @decomp va=0x14096d500 symbol=sub_14096d500 status=cleaned name=Hud_IsPlayerActive subsys=hud_and_rui
bool sub_14096d500(void* a, PlayerEnt* player) {
    if (!a || !player)
        return false;
    if (g_pEngine_14d415040->IsFlag348())
        return false;
    if (g_pEngine_14d415040->IsFlag7E8())
        return false;
    GameState* st = g_pEngine_14d415040->GetStateD58();
    if (!st || !st->m_bActive)
        return false;
    if (st->m_nCount <= 1)
        return false;
    return HasPlayerEntry(st, player);
}

// @decomp va=0x14095bb10 symbol=sub_14095bb10 status=cleaned name=Rui_LookupHashEntry subsys=hud_and_rui
void sub_14095bb10(StrObj* obj) {
    if (obj->type != 2)
        return;

    const char* s = obj->name;
    u64 hash = 0xcbf29ce484222325ULL;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s) {
        if ((u8)(c - 'A') <= 25)
            c += 0x20;
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ULL) ^ c;
    }

    FnvEntry* entries = g_FnvEntries_14d4e4ae8;
    u32 idx = g_FnvBuckets_14d4e0ae8[hash & 0xfff];
    FnvEntry* e = &entries[idx];
    while (e->hash != hash) {
        if (e->next == 0)
            return;
        e = &entries[e->next];
    }

    u32 a = 0;
    while (a != g_FnvCountA_14d4df248)
        a++;
    u32 b = 0;
    while (b != g_FnvCountB_14d4df250)
        b++;
}

// @decomp va=0x140985fc0 symbol=sub_140985fc0 status=cleaned name=Hud_ScriptOp_140985fc0 subsys=hud_and_rui
s32 sub_140985fc0(void* ctx, SQVM* vm) {
    SQObject* base = vm->_stackbasePtr;
    s32 x;
    float dur;
    s32 interp = 0;

    if (base[1]._type & SQOBJECT_NUMERIC)
        x = ReadSQInt(base[1]);
    if (base[2]._type & SQOBJECT_NUMERIC)
        dur = ReadSQFloat(base[2]);

    if (vm->_top - vm->_stackbase >= 4 && (base[3]._type & SQOBJECT_NUMERIC))
        interp = ReadSQInt(base[3]);

    HudOp_140986540(ctx, x, dur, 0.0f, interp);
    return 0;
}

// @decomp va=0x14098ffc0 symbol=BuildRemoteFuncSignature status=cleaned name=BuildRemoteFuncSignature subsys=hud_and_rui
bool BuildRemoteFuncSignature(void* unused, char* outBuf, s32 unused3, const u8* argTypes, s32 numArgs, const char* funcName) {
    (void)unused;
    (void)unused3;
    struct __declspec(align(16)) S16 { u64 a, b; };
    *(S16*)outBuf = *(const S16*)g_szFnPrefix_14149b290;
    *(u16*)(outBuf + 16) = *(const u16*)(g_szFnPrefix_14149b290 + 16);
    s32 len = 17;
    s64 count = numArgs;
    if (count > 0) {
        s64 i = 0;
        char* p = outBuf + 17;
        do {
            if (len > 0x3ec) {
                Error_1408ddb70(g_szTooManyArgs_14149b240, funcName);
                return false;
            }
            if (i > 0) {
                len++;
                *p++ = ',';
            }
            u8 t = argTypes[i++];
            switch (t) {
            case 1:
                memcpy(p, "float", 6);
                len += 5;
                p += 5;
                i += 0xc;
                break;
            case 3:
                memcpy(p, "vector", 7);
                len += 6;
                p += 6;
                i += 0xc;
                break;
            case 5:
                memcpy(p, "int", 4);
                len += 3;
                p += 3;
                i += 8;
                break;
            case 6:
                memcpy(p, "bool", 5);
                len += 4;
                p += 4;
                break;
            case 0x28:
                memcpy(p, "entity", 7);
                len += 6;
                p += 6;
                break;
            }
        } while (i < count);
    }
    outBuf[len] = ')';
    outBuf[len + 1] = '\0';
    return true;
}

} // namespace AgS4eHudCore
} // namespace ag_u6

// --- Merged from hud_ui_ops_ltcg_7.cpp ---
namespace ag_u7 {
// HUD and cockpit material proxy elements: CClientScriptHudElement,
// CHudProgressBar, and CCockpitScreenMaterialProxy.


namespace AgW4bHudElements {

struct SQObject {
    u32 _type;
    u32 _pad;
    u64 _val;
};

struct HudOwner {
    u8 pad_00[0xFA20];
    void* m_pScriptVM; // +0xFA20
};

struct ListItemSlot {
    u8 pad_00[0x20];
    const char* m_pText; // +0x20
    u8 pad_28[0x10];
    void* m_pSub;        // +0x38
    u8 pad_40[0x08];
}; // size 0x48

struct HudElemPanel {
    void** vtable;
    u8 pad_08[0xD8];
    u32 m_fgColor;         // +0xE0
    u8 pad_E4[0x6C];
    void* m_pListeners[2]; // +0x150
    u8 pad_160[0x128];
    void* m_pTextCtx;      // +0x288
    u8 pad_290[0x66];
    u8 m_flag2F6;          // +0x2F6
    u8 m_flag2F7;          // +0x2F7
    u8 m_pad2F8;
    u8 m_flag2F9;          // +0x2F9
    u8 m_flag2FA;          // +0x2FA
    u8 m_flag2FB;          // +0x2FB
    u8 m_flag2FC;          // +0x2FC
    u8 pad_2FD[0x1AB];
    s32 m_nSelectedIdx;    // +0x4A8
    u8 pad_4AC[0x9C];
    ListItemSlot* m_pItems;// +0x548

    void InvalidateLayout() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this);
    }
    const char* GetName() {
        typedef const char* (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0xC0))(this);
    }
    void SetTextBounds(s32 a, s32 b) {
        typedef void (*Fn)(HudElemPanel*, s32, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x240))(this, a, b);
    }
    void UpdateTextState() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x458))(this);
    }
    bool IsLabel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x608))(this);
    }
    bool IsDialogListButton() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x618))(this);
    }
    bool IsImagePanel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x628))(this);
    }
    bool IsListPanel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x640))(this);
    }
    void GetImageColor(u32* out) {
        typedef void (*Fn)(HudElemPanel*, u32*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x790))(this, out);
    }
    s32 GetListCount() {
        typedef s32 (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x810))(this);
    }
    void SetTextRaw(void* text, s32 flags) {
        typedef void (*Fn)(HudElemPanel*, void*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x818))(this, text, flags);
    }
    void SetTextFormatted(s32 a, void* text, s32 b) {
        typedef void (*Fn)(HudElemPanel*, s32, void*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x828))(this, a, text, b);
    }
    void ClearText() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x850))(this);
    }
    void SetTextMode(s32 mode) {
        typedef void (*Fn)(HudElemPanel*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x870))(this, mode);
    }
};

struct ILocalize {
    void** vtable;
    void* FindSafe(const char* token, s32 flags) {
        typedef void* (*Fn)(ILocalize*, const char*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x38))(this, token, flags);
    }
};

struct ScriptVMWrap {
    u8 pad_00[0x08];
    struct Inner {
        u8 pad_00[0x60];
        u8* m_pSS;
    }* m_pInner;
};

struct CClientScriptHudElement {
    u8 pad_00[0x28];
    HudElemPanel* m_pPanel;     // +0x28
    u64 m_scriptHandle;         // +0x30
    HudOwner* m_pOwner;         // +0x38
    u8 pad_40[0xDF];
    u8 m_bInUpdate;             // +0x11F
    u8 pad_120[0x48];
    SQObject* m_handlers[7][4]; // +0x168
    u8 pad_248[0x20];
    void* m_pBindingHandler;    // +0x268
};

struct IMaterialVar {
    void** vtable;
    void SetType(s32 t) {
        typedef void (*Fn)(IMaterialVar*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x70))(this, t);
    }
    void SetTextureValue(void* tex, bool b) {
        typedef void (*Fn)(IMaterialVar*, void*, bool);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x80))(this, tex, b);
    }
};

struct IMaterial {
    void** vtable;
    IMaterialVar* FindVar(const char* name, bool bComplain) {
        typedef IMaterialVar* (*Fn)(IMaterial*, const char*, bool);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x378))(this, name, bComplain);
    }
};

struct IMemAlloc {
    void** vtable;
    void* Alloc(s32 size) {
        typedef void* (*Fn)(IMemAlloc*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x08))(this, size);
    }
};

struct IMatRef {
    void** vtable;
    void Release(void* p) {
        typedef void (*Fn)(IMatRef*, void*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this, p);
    }
};

struct IAudioSys {
    void** vtable;
    void ReleaseHandle(s32 h) {
        typedef void (*Fn)(IAudioSys*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x578))(this, h);
    }
};

struct CockpitTexObj {
    void* vtable;
    s32 refcount; // +0x08
    void OnInit() {
        typedef void (*Fn)(CockpitTexObj*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this);
    }
};

struct CockpitScreenMaterialProxy {
    u8 pad_00[0x08];
    void* m_pMaterial;        // +0x08
    IMaterialVar* m_pVar;     // +0x10
    CockpitTexObj* m_pTexObj; // +0x18
};

struct CHudProgressBar {
    void* vtable;
    u8 pad_08[0x3B0];
    s32 m_handles[4]; // +0x3B8
    void* m_ptrs[4];  // +0x3C8
    s32 m_flags[4];   // +0x3E8
};

struct IKeyValuesSystem {
    void** vtable;
    const char* GetStringForSymbol(s32 sym) {
        typedef const char* (*Fn)(IKeyValuesSystem*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x20))(this, sym);
    }
};

extern IMaterial* g_pMatProxyLookup;
extern IMemAlloc* g_pMemAlloc;
extern void* g_CockpitTexVtable;
extern void* g_CHudProgressBarVtable;
extern IAudioSys* g_pAudioSys;
extern ILocalize* g_pLocalize;
extern IKeyValuesSystem g_KeyValuesSystem;

extern "C" {
IMemAlloc* CreateMemAlloc();
void SQ_ReleaseObject(void* ss, SQObject* obj);
void MemFreeSize(void* ptr, size_t size);
void Panel_BaseDtor(void* self);
CClientScriptHudElement* SQUserData_CastType(void* vm, void* obj, void* tag);
void* Sq_BindHandler10595e0(void* vm, void* fn);
void TextCtx_Update1(void* ctx);
void TextCtx_Update2(void* ctx);
}

static __forceinline IMemAlloc* GetMemAlloc() {
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateMemAlloc();
    return g_pMemAlloc;
}

static __forceinline CClientScriptHudElement* UnwrapHudElem(void* obj) {
    return obj ? SQUserData_CastType(obj, obj, &g_HudElementType_142337A70) : nullptr;
}

extern "C" {

// @decomp va=0x140986e20 symbol=AgW4b_HudElem_RemoveEventHandler status=cleaned name=CClientScriptHudElement::RemoveEventHandler subsys=hud_and_rui
void AgW4b_HudElem_RemoveEventHandler(CClientScriptHudElement* self, s32 eventType, const SQObject* handler) {
    ScriptVMWrap* vm = static_cast<ScriptVMWrap*>(self->m_pOwner->m_pScriptVM);
    for (u32 i = 0; i < 4; ++i) {
        SQObject* cur = self->m_handlers[eventType][i];
        if (cur && handler && cur->_val == handler->_val && cur->_type == handler->_type && cur->_pad == handler->_pad) {
            if ((cur->_type & 0x08000000u) != 0) {
                SQ_ReleaseObject(vm->m_pInner->m_pSS + 0x4050, cur);
            }
            MemFreeSize(cur, 0x10);
            self->m_handlers[eventType][i] = nullptr;
            return;
        }
    }
    DevWarning_8ddb70("This event handler not found on \"%s\"", self->m_pPanel->GetName());
}

// @decomp va=0x140968200 symbol=AgW4b_CockpitScreenMaterialProxy_Init status=cleaned name=CCockpitScreenMaterialProxy::Init subsys=hud_and_rui
bool AgW4b_CockpitScreenMaterialProxy_Init(CockpitScreenMaterialProxy* self, void* material) {
    IMaterialVar* var = g_pMatProxyLookup->FindVar("cockpitscreen", true);
    self->m_pVar = var;
    if (!var)
        return false;
    var->SetType(-1);
    CockpitTexObj* obj = static_cast<CockpitTexObj*>(GetMemAlloc()->Alloc(0x50));
    if (obj) {
        obj->vtable = &g_CockpitTexVtable;
        obj->refcount = 1;
    } else {
        obj = nullptr;
    }
    self->m_pTexObj = obj;
    obj->OnInit();
    self->m_pVar->SetTextureValue(self->m_pTexObj, true);
    self->m_pMaterial = material;
    return true;
}

// @decomp va=0x1409775b0 symbol=AgW4b_CHudProgressBar_ScalarDtor status=cleaned name=CHudProgressBar::ScalarDeletingDestructor subsys=hud_and_rui
CHudProgressBar* AgW4b_CHudProgressBar_ScalarDtor(CHudProgressBar* self, u32 flags) {
    self->vtable = &g_CHudProgressBarVtable;
    for (s32 i = 0; i < 4; ++i) {
        if (self->m_handles[i] != -1) {
            g_pAudioSys->ReleaseHandle(self->m_handles[i]);
        }
        void* ptr = self->m_ptrs[i];
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateMemAlloc();
        reinterpret_cast<IMatRef*>(g_pMemAlloc)->Release(ptr);
        self->m_flags[i] = 0;
    }
    Panel_BaseDtor(self);
    if (flags & 1) {
        MemFreeSize(self, 0x3F8);
    }
    return self;
}

// @decomp va=0x140984c30 symbol=AgW4b_Script_HudElem_ListGetCount status=cleaned name=Script_HudElem_ListGetCount subsys=hud_and_rui
s32 AgW4b_Script_HudElem_ListGetCount(void* obj) {
    if (obj) {
        CClientScriptHudElement* elem = SQUserData_CastType(obj, obj, &g_HudElementType_142337A70);
        if (elem) {
            if (!elem->m_pPanel->IsListPanel()) {
                DevWarning_8ddb70("Hud element is not a listPanel. (%s)", elem->m_pPanel->GetName());
                return -1;
            }
            return elem->m_pPanel->GetListCount();
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return -1;
}

// @decomp va=0x140982bb0 symbol=AgW4b_Script_HudElem_GetAlpha status=cleaned name=Script_HudElem_GetAlpha subsys=hud_and_rui
u32 AgW4b_Script_HudElem_GetAlpha(void* obj) {
    if (obj) {
        CClientScriptHudElement* elem = SQUserData_CastType(obj, obj, &g_HudElementType_142337A70);
        if (elem) {
            if (elem->m_pPanel->IsImagePanel()) {
                u32 c;
                elem->m_pPanel->GetImageColor(&c);
                return c >> 24;
            }
            volatile u32* pCol = &elem->m_pPanel->m_fgColor;
            return (*pCol) >> 24;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x140986bb0 symbol=AgW4b_HudElem_SetBindingHandler status=cleaned name=CClientScriptHudElement::SetBindingHandler subsys=hud_and_rui
void AgW4b_HudElem_SetBindingHandler(CClientScriptHudElement* self, void* handler) {
    if (self->m_pBindingHandler)
        DevWarning_8ddb70("Tried to set binding handler on hud element that already has a binding handler");
    void* vm = self->m_pOwner->m_pScriptVM;
    self->m_pBindingHandler = Sq_BindHandler10595e0(vm, handler);
}

// @decomp va=0x140983480 symbol=AgW4b_Script_HudElem_SetSelectedIndex status=cleaned name=Script_HudElem_SetSelectedIndex subsys=hud_and_rui
void AgW4b_Script_HudElem_SetSelectedIndex(void* obj, s32 idx) {
    CClientScriptHudElement* elem = UnwrapHudElem(obj);
    if (!elem) {
        DevWarning_8ddb70("First parameter is not a hud element");
        return;
    }
    if (!elem->m_pPanel->IsDialogListButton()) {
        DevWarning_8ddb70("No DialogListButton element with name '%s'.", elem->m_pPanel->GetName());
        return;
    }
    HudElemPanel* p = elem->m_pPanel;
    if (p->m_nSelectedIdx == idx)
        return;
    p->m_nSelectedIdx = idx;
    for (s32 i = 0; i < 2; ++i) {
        void* l = p->m_pListeners[i];
        if (l)
            (*(void(**)(void*, s32))((u8*)(*(void***)l) + 0x08))(l, 3);
    }
}

// @decomp va=0x140984ad0 symbol=AgW4b_Script_HudElem_ListGetSelectedKey status=cleaned name=Script_HudElem_ListGetSelectedKey subsys=hud_and_rui
const char* AgW4b_Script_HudElem_ListGetSelectedKey(CClientScriptHudElement* self) {
    if (!self->m_pPanel->IsListPanel()) {
        DevWarning_8ddb70("Hud element is not a listPanel. (%s)", self->m_pPanel->GetName());
        return "";
    }
    HudElemPanel* p = self->m_pPanel;
    if (!self->m_bInUpdate) {
        self->m_bInUpdate = 1;
        (*(void(**)(HudElemPanel*))((u8*)p->vtable + 0x108))(p);
        self->m_bInUpdate = 0;
    }
    s32 id = (*(s32(**)(HudElemPanel*, s32))((u8*)p->vtable + 0x8E8))(p, 0);
    if (id < 0)
        return "";
    void** item = (*(void**(**)(HudElemPanel*, s32))((u8*)p->vtable + 0x840))(p, id);
    if (!item || !*item)
        return "";
    u8* kv = (u8*)*item;
    s32 sym = ((s32)(*(u16*)(kv + 0x2A)) << 8) | kv[3];
    return g_KeyValuesSystem.GetStringForSymbol(sym);
}

// @decomp va=0x140983550 symbol=AgW4b_Script_HudElem_GetSelectedOptionName status=cleaned name=Script_HudElem_GetSelectedOptionName subsys=hud_and_rui
const char* AgW4b_Script_HudElem_GetSelectedOptionName(void* obj) {
    CClientScriptHudElement* elem = UnwrapHudElem(obj);
    if (!elem) {
        DevWarning_8ddb70("First parameter is not a hud element");
        return "";
    }
    if (!elem->m_pPanel->IsDialogListButton()) {
        DevWarning_8ddb70("No DialogListButton element with name '%s'.", elem->m_pPanel->GetName());
        return "";
    }
    HudElemPanel* p = elem->m_pPanel;
    ListItemSlot* slot = &p->m_pItems[p->m_nSelectedIdx];
    if (!slot->m_pSub)
        return "";
    return slot->m_pText;
}

// @decomp va=0x140986990 symbol=AgW4b_HudElem_SetLabelImage status=cleaned name=CClientScriptHudElement::SetLabelImage subsys=hud_and_rui
void AgW4b_HudElem_SetLabelImage(CClientScriptHudElement* self, const char* text, bool raw) {
    if (!self->m_pPanel->IsLabel()) {
        DevWarning_8ddb70("SetLabelImage() - Not valid on non-label element '%s'.", self->m_pPanel->GetName());
        return;
    }
    HudElemPanel* p = self->m_pPanel;
    p->ClearText();
    if (raw) {
        void** v = p->vtable;
        void* s = g_pLocalize->FindSafe(text, 0);
        (*(void(**)(HudElemPanel*, void*, s32))((u8*)v + 0x818))(p, s, 0);
    } else {
        void* s = g_pLocalize->FindSafe(text, 0);
        p->SetTextMode(1);
        p->SetTextFormatted(0, s, 0);
    }
    p->m_flag2FA = p->m_flag2F9;
    p->m_flag2FC = p->m_flag2FB;
    p->SetTextBounds(0, 0);
    p->InvalidateLayout();
    p->UpdateTextState();
    if (p->m_flag2F6 || p->m_flag2F7)
        TextCtx_Update1(p->m_pTextCtx);
    TextCtx_Update2(p->m_pTextCtx);
}

} // extern "C"

} // namespace AgW4bHudElements
} // namespace ag_u7
