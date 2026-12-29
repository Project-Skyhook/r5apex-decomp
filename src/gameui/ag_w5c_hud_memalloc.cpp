// @decomp-ltcg
// HUD memory-allocated list helpers.

#include <string.h>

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
