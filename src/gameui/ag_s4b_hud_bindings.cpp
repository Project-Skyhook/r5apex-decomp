// @decomp-ltcg
// HUD element Squirrel bindings, panel sibling/button helpers, and
// BaseModUI sibling open notification.

#include "tier0/platform.h"

namespace AgS4bHudBindings
{

static const u32 OT_NULL          = 0x01000001u;
static const u32 OT_INTEGER       = 0x05000002u;
static const u32 OT_FLOAT         = 0x05000004u;
static const u32 SQOBJECT_NUMERIC = 0x04000000u;

struct SQTypeTag
{
    u8         pad_00[0x18];
    SQTypeTag* m_pBase; // +0x18
};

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
    extern SQTypeTag        g_HudElemTypeTag;
    extern SQTypeTag        g_TargetTypeTag;
    extern s32              g_nNullUserDataWarnCount;
    extern IKeyValuesSystem g_KeyValuesSystem;

    void SQ_CallErrorHandler(void* handler, SQVM* vm);
    void Warning_Msg(const char* fmt, ...);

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

static DECOMP_NOINLINE void* SQ_CastObject(const void* unused, const SQObject* obj, const SQTypeTag* targetType)
{
    if (!obj)
    {
        if (g_nNullUserDataWarnCount < 1)
            g_nNullUserDataWarnCount++;
        return nullptr;
    }
    if ((obj->_type & 0x00408000u) == 0)
        return nullptr;
    SQInstance* inst = obj->_unVal._instance;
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

static __forceinline HudScriptElem* ResolveHudElem(const void* unused, const SQObject* obj)
{
    if (!obj)
        return nullptr;
    return reinterpret_cast<HudScriptElem*>(SQ_CastObject(unused, obj, &g_HudElemTypeTag));
}

template <void (*SetFn)(void*, void*)>
static __forceinline void SetHudSiblingPanel(const SQObject* a, const SQObject* b)
{
    HudScriptElem* elemA = ResolveHudElem(a, a);
    if (!elemA)
    {
        Warning_Msg("First parameter is not a hud element");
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
        Warning_Msg("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        Warning_Msg("No Button element with name '%s'.", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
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
        Warning_Msg("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        Warning_Msg("Hud element is not a button. (%s)", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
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
        Warning_Msg("First parameter is not a hud element");
        return false;
    }
    ButtonPanel* panel = reinterpret_cast<ButtonPanel*>(elem->m_pPanel);
    if (!panel->IsButton())
    {
        Warning_Msg("No Button element with name '%s'.", reinterpret_cast<ButtonPanel*>(elem->m_pPanel)->GetName());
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
        HudScriptElem* elem = reinterpret_cast<HudScriptElem*>(SQ_CastObject(vm, pElem, &g_HudElemTypeTag));
        if (elem)
        {
            StrFn(elem, str + 0x40);
            goto done;
        }
    }
    Warning_Msg("First parameter is not a hud element");

done:
    SQSharedState* ss = vm->_sharedstate;
    if (!ss->m_nErrorFlag)
        return 0;
    SQ_CallErrorHandler(ss->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409b72e0 symbol=SQ_HudElement_140987790 status=cleaned name=SQ_HudElement_140987790 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_140987790(SQVM* vm) { return SQ_HudStringAdapter<HudElement_140987790>(vm); }
// @decomp va=0x1409b8fc0 symbol=SQ_HudElement_140981270 status=cleaned name=SQ_HudElement_140981270 subsys=hud_and_rui
extern "C" s32 SQ_HudElement_140981270(SQVM* vm) { return SQ_HudStringAdapter<HudElement_140981270>(vm); }

template <s32 Mode>
static __forceinline s32 SQ_HudTargetAnimAdapter(SQVM* vm)
{
    SQObject* base = vm->_stackbasePtr;
    SQObject elemObj = base[1];
    float f5 = (base[5]._type == OT_FLOAT) ? base[5]._unVal._float : static_cast<float>(base[5]._unVal._int);
    float f4 = (base[4]._type == OT_FLOAT) ? base[4]._unVal._float : static_cast<float>(base[4]._unVal._int);
    SQObject targetObj = base[2];
    void* target = SQ_CastObject(vm, &targetObj, &g_TargetTypeTag);

    if (elemObj._type != OT_NULL)
    {
        HudScriptElem* elem = reinterpret_cast<HudScriptElem*>(SQ_CastObject(vm, &elemObj, &g_HudElemTypeTag));
        if (elem)
        {
            HudElement_140983ab0(elem, target, reinterpret_cast<const float*>(&base[3]._pad), f4, f5, Mode);
            goto done;
        }
    }
    Warning_Msg("First parameter is not a hud element");

done:
    SQSharedState* ss = vm->_sharedstate;
    if (!ss->m_nErrorFlag)
        return 0;
    SQ_CallErrorHandler(ss->m_pErrorHandler, vm);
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
