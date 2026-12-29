// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>

// --- Merged from hud_ui_ops_ltcg.cpp ---
namespace ag_u0 {
// HUD script binding: EmitSoundOnEntityForLocalPlayer.

namespace AgNm1HudScript
{
struct EntityObj
{
    void** vtable;
    u8 pad_008[0x30];
    u32 m_nEntIndex; // +0x38
};

struct Vec3
{
    float x, y, z;
};

struct SoundParams
{
    u8 pad_00[0x04];
    s32 m_nMode;     // +0x04
    u32 m_nArg0;     // +0x08
    u8 pad_0C[0x04];
    float m_flSeek;  // +0x10
    u8 pad_14[0x0C];
    u32 m_nEntIndex; // +0x20
    Vec3 m_vPos;     // +0x24
};

extern "C"
{
    extern void Warning_1408ddb70(const char* fmt, ...);
    extern const char* Entity_GetDebugName_1407dc230(EntityObj* ent);
    extern void Sound_SetName_14095b480(const char* name);
    extern u64 Sound_Dispatch_140956660(u16 arg);
    extern SoundParams g_SoundParams;
}

// @decomp va=0x1409a7570 symbol=EmitSoundOnEntityForLocalPlayer status=cleaned name=EmitSoundOnEntityForLocalPlayer subsys=hud_and_rui
extern "C" u64 EmitSoundOnEntityForLocalPlayer(EntityObj* ent, const char* soundName)
{
    if (soundName[0] == '\0')
    {
        if (ent)
        {
            Warning_1408ddb70(
                "%s: Sound name was empty string! Associated entity debugName is '%s'\n",
                "EmitSoundOnEntityForLocalPlayer",
                Entity_GetDebugName_1407dc230(ent));
        }
        else
        {
            Warning_1408ddb70("%s: Sound name was empty string!\n", "EmitSoundOnEntityForLocalPlayer");
        }
        return 0x11cb22cb33cb4402ULL;
    }
    *reinterpret_cast<volatile s32*>(&g_SoundParams.m_nMode) = 3;
    g_SoundParams.m_nEntIndex = ent->m_nEntIndex;
    Sound_SetName_14095b480(soundName);
    return Sound_Dispatch_140956660(1);
}
} // namespace AgNm1HudScript
} // namespace ag_u0

// --- Merged from hud_ui_ops_ltcg_10.cpp ---
namespace ag_u1 {
// HUD memory-allocated list helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_hm {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    IMemAlloc_hm* g_pMemAlloc_hm;
    IMemAlloc_hm* CreateGlobalMemAlloc_hm();
    void* CRT_strncpy_hm(char* dst, const char* src, size_t count);
    void V_snprintf_hm(char* dst, size_t sz, const char* fmt, ...);
}

static __forceinline void MemFree_Pre_hm(void* ptr) {
    IMemAlloc_hm* p = g_pMemAlloc_hm;
    if (!p) {
        p = CreateGlobalMemAlloc_hm();
        g_pMemAlloc_hm = p;
    }
    p->Free(ptr);
}

static __forceinline IMemAlloc_hm* EnsureMemAlloc_hm() {
    IMemAlloc_hm* p = g_pMemAlloc_hm;
    if (!p) {
        p = CreateGlobalMemAlloc_hm();
        g_pMemAlloc_hm = p;
    }
    return p;
}

struct StrNode_9a29b0_hm {
    char m_szText[0x100];
    s32 m_nLen;
    u8 pad104[0x0C];
    StrNode_9a29b0_hm* m_pNext;
}; // size 0x118

// @decomp va=0x1409a29b0 size=185 status=cleaned symbol=StrList_PushSlice
extern "C" DECOMP_NOINLINE void StrList_PushSlice(StrNode_9a29b0_hm** head, const char* str, s32 start, s32 end) {
    s32 len = end - start + 1;
    if (len < 1) {
        return;
    }
    if (len + 1 > 0x100) {
        len = 0xFF;
    }
    StrNode_9a29b0_hm* node = static_cast<StrNode_9a29b0_hm*>(EnsureMemAlloc_hm()->Alloc(sizeof(StrNode_9a29b0_hm)));
    node->m_pNext = *head;
    *head = node;
    node->m_nLen = len + 1;
    s64 copySz = static_cast<s64>(len) + 1;
    CRT_strncpy_hm(node->m_szText, str + start, copySz);
    if (copySz > 0) {
        node->m_szText[copySz - 1] = '\0';
    }
}

struct HudStrArr_hm {
    void** vtbl;
    u8 pad08[0x3C0];
    char* m_pszBufs[4]; // +0x3C8
    s32 m_nCaps[4];     // +0x3E8
};

// @decomp va=0x140979030 size=276 status=cleaned symbol=HudStrArr_Set
extern "C" DECOMP_NOINLINE void HudStrArr_Set(HudStrArr_hm* self, const char* text, s32 slot) {
    s64 sz = static_cast<s64>(strlen(text)) + 1;
    char* cur = self->m_pszBufs[slot];
    if (cur && static_cast<s64>(self->m_nCaps[slot]) < sz) {
        MemFree_Pre_hm(cur);
        self->m_pszBufs[slot] = nullptr;
        self->m_nCaps[slot] = 0;
    }
    if (!self->m_pszBufs[slot]) {
        self->m_pszBufs[slot] = static_cast<char*>(EnsureMemAlloc_hm()->Alloc(sz));
        self->m_nCaps[slot] = static_cast<s32>(sz);
    }
    V_snprintf_hm(self->m_pszBufs[slot], sz, "%s%s", "", text);
    using Fn = void (__fastcall*)(void*, s32, bool);
    reinterpret_cast<Fn>(self->vtbl[0x240 / 8])(self, 0, true);
}
} // namespace ag_u1
