// @decomp-ltcg
// HUD panel user-data/flag helpers, allocator wrappers, event queue record
// insertion, and point-push client update.

#include "tier0/platform.h"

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
    extern void             Warning_1408ddb70(const char* fmt, ...);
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
        Warning_1408ddb70("Hud element is not a button. (%s)", elem->m_pPanel->GetName());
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
