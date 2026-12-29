// Source Engine: Engine core utility, UTF-8 encoding, hashing, key bindings, and client helpers.
#include "tier0/platform.h"

// =============================================================================
// 0x1404725d0 - 8-byte table hash (16-bit result)
// =============================================================================
extern const u32 g_HashTable256[256]; // 0x141314aa0

// @decomp va=0x1404725d0 symbol=Hash8_Table16 status=cleaned name=sub_1404725d0 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 __fastcall Hash8_Table16(const u32* data)
{
    u32 d0 = data[0];
    u32 d1 = data[1];
    u32 h = g_HashTable256[(d0 >> 8) & 0xff];
    h = g_HashTable256[h ^ (d0 >> 24)];
    h = g_HashTable256[(h ^ (d0 >> 16)) & 0xff];
    h = g_HashTable256[(h ^ (d0 >> 8)) & 0xff];
    h = g_HashTable256[h ^ (d0 & 0xff)];
    h = g_HashTable256[h ^ (d1 >> 24)];
    h = g_HashTable256[(h ^ (d1 >> 16)) & 0xff];
    u32 h1 = g_HashTable256[(h ^ (d1 >> 8)) & 0xff];
    u32 h0 = g_HashTable256[h1 ^ (d1 & 0xff)];
    return (h1 << 8) | h0;
}

// =============================================================================
// 0x1401f3300 - Encode Unicode code point as UTF-8 into cursor buffer
// =============================================================================
struct Utf8OutCursor
{
    u8* base;
    u8* cur; // +0x08
};

// @decomp va=0x1401f3300 symbol=Utf8_EncodeCodePoint status=cleaned name=sub_1401f3300 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall Utf8_EncodeCodePoint(Utf8OutCursor* out, u32 cp)
{
    if (cp <= 0x7f)
    {
        *out->cur++ = (u8)cp;
    }
    else if (cp <= 0x7ff)
    {
        *out->cur++ = (u8)(0xc0 | (cp >> 6));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
    else if (cp <= 0xffff)
    {
        *out->cur++ = (u8)(0xe0 | (cp >> 12));
        *out->cur++ = (u8)(0x80 | ((cp >> 6) & 0x3f));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
    else
    {
        *out->cur++ = (u8)(0xf0 | (cp >> 18));
        *out->cur++ = (u8)(0x80 | ((cp >> 12) & 0x3f));
        *out->cur++ = (u8)(0x80 | ((cp >> 6) & 0x3f));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
}

// =============================================================================
// 0x1401e1740 - CScriptLib::vfunc_0
// =============================================================================
struct ScriptLibObj
{
    u8 pad00[0x29];
    u8 flags; // +0x29
};

struct IScriptSubSys
{
    u8 pad00[0x08];
    struct Vtbl {
        u8 pad00[0x70];
        bool (__fastcall *Query)(void* self, void* a2, void* a3, ScriptLibObj* obj, void* a5, void* a6, void* a7);
    }* vtbl;
};

extern IScriptSubSys* g_pScriptSubSys; // 0x14d40b390

// @decomp va=0x1401e1740 symbol=CScriptLib_vfunc_0 status=cleaned name=CScriptLib::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool __fastcall CScriptLib_vfunc_0(void* /*self*/, void* a2, ScriptLibObj* obj, bool enable)
{
    IScriptSubSys* sub = (IScriptSubSys*)((u8*)g_pScriptSubSys + 8);
    auto vtbl = *(IScriptSubSys::Vtbl**)sub;
    if (!vtbl->Query(sub, a2, nullptr, obj, nullptr, nullptr, nullptr))
        return false;
    if (enable)
    {
        obj->flags |= 1;
        obj->flags |= 4;
    }
    else
    {
        obj->flags &= ~1;
        obj->flags &= ~4;
    }
    return true;
}

// =============================================================================
// 0x1402af6e0 - Schedule job callback on flag transition
// =============================================================================
struct JobQueueSlot
{
    u8  pad00[8];
    u8* base;    // +0x08
    u32 offset;  // +0x10
};

struct JobTarget2af6e0
{
    u8 pad00[0x10b];
    u8 flags; // +0x10b
};

extern void (__fastcall *g_pfnJobCallback)(void*);                  // 0x1402af4a0
extern void (__fastcall *g_pfnJobQueueOwner)(void*);                // 0x1402a0370
extern JobQueueSlot* (__fastcall *g_pfnAllocJob)(void*, s32, s32);  // 0x14c1df318
extern void (__fastcall *g_pfnSubmitJob)(s32);                      // 0x14c1df328

// @decomp va=0x1402af6e0 symbol=JobTarget_Schedule status=cleaned name=sub_1402af6e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall JobTarget_Schedule(JobTarget2af6e0* self)
{
    if (!(self->flags & 2))
        return;
    self->flags = (self->flags & ~2) | 1;
    JobQueueSlot* slot = g_pfnAllocJob((void*)&g_pfnJobQueueOwner, 16, 7);
    void** payload = (void**)(slot->base + slot->offset);
    payload[0] = (void*)&g_pfnJobCallback;
    payload[1] = self;
    g_pfnSubmitJob(16);
}

// =============================================================================
// 0x140474f90 - KeyValues::SetColor
// =============================================================================
struct Color4Bytes { u8 r, g, b, a; };

struct KeyValues474
{
    u8 pad00[0x18];
    u8 color[4]; // +0x18
    u8 pad1c[0x0c];
    u8 type;     // +0x28
};

extern "C" KeyValues474* __fastcall KeyValues_FindKey(void* self, const char* name, bool create); // 0x1404744e0

// @decomp va=0x140474f90 symbol=KeyValues_SetColor status=cleaned name=sub_140474f90 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall KeyValues_SetColor(void* self, const char* name, Color4Bytes c)
{
    KeyValues474* kv = KeyValues_FindKey(self, name, true);
    if (kv)
    {
        kv->type = 6;
        kv->color[0] = c.r;
        kv->color[1] = c.g;
        kv->color[2] = c.b;
        kv->color[3] = c.a;
    }
}

// =============================================================================
// 0x140203e10 - CEngineClient::vfunc_48
// =============================================================================
struct RenderItem58
{
    u8  pad00[0x48];
    u16 id;    // +0x48
    u8  pad4a[6];
    void* ptr; // +0x50
};

struct RenderList203
{
    u8 pad00[0x160];
    RenderItem58* items; // +0x160
    s32 count;           // +0x168
};

extern RenderList203* g_pRenderList203; // 0x141740d58

// @decomp va=0x140203e10 symbol=CEngineClient_vfunc_48 status=cleaned name=CEngineClient::vfunc_48 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_48(void* /*self*/, s32 id, void* ptr)
{
    s32 n = g_pRenderList203->count;
    for (s32 i = 0; i < n; ++i)
    {
        if (g_pRenderList203->items[i].id == id)
            g_pRenderList203->items[i].ptr = ptr;
    }
}

// =============================================================================
// 0x140204340 - CGameUIFuncs::GetBindingForButtonCode
// =============================================================================
extern const char* g_ButtonBindings[310][5]; // 0x160676ee0
extern const char g_szEmpty204[];            // 0x141324120

// @decomp va=0x140204340 symbol=CGameUIFuncs_GetBindingForButtonCode status=cleaned name=CGameUIFuncs::GetBindingForButtonCode subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall CGameUIFuncs_GetBindingForButtonCode(
    void* /*self*/, s32 code, s32 slot)
{
    if (code < 0 || code > 0x135)
        return g_szEmpty204;
    const char* s = g_ButtonBindings[code][slot];
    return s ? s : g_szEmpty204;
}

// =============================================================================
// 0x140241f00 - Get button binding string
// =============================================================================
// @decomp va=0x140241f00 symbol=Key_GetBinding status=cleaned name=sub_140241f00 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall Key_GetBinding(s32 code, s32 slot)
{
    if (code < 0 || code > 0x135)
        return g_szEmpty204;
    const char* s = g_ButtonBindings[code][slot];
    if (!s)
        return g_szEmpty204;
    return s;
}

// =============================================================================
// 0x1401ff960 - CEngineClient::vfunc_351
// =============================================================================
struct IEngineSlotMgr202
{
    u8 pad00[0x28];
    s32 (__fastcall *GetActiveSlot)(void* self);
};

extern struct { IEngineSlotMgr202* vtbl; } g_EngineSlotMgr202; // 0x14180a080
extern s64 g_SlotFieldOffsets351[];                            // 0x1635172f0
extern u8  g_SlotBase351[];                                    // 0x14180a3d8

static inline s64 ResolveSlotIdx351(s32 slotIdx)
{
    if (slotIdx == -1)
        return g_EngineSlotMgr202.vtbl->GetActiveSlot(&g_EngineSlotMgr202);
    return slotIdx;
}

// @decomp va=0x1401ff960 symbol=CEngineClient_vfunc_351 status=cleaned name=CEngineClient::vfunc_351 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CEngineClient_vfunc_351(void* /*self*/, s32 slotIdx, s64 fieldIdx)
{
    s64 slotOff = ResolveSlotIdx351(slotIdx) * 0x34a28;
    s64 fieldOff = g_SlotFieldOffsets351[fieldIdx * 4];
    return g_SlotBase351 + slotOff + fieldOff;
}
