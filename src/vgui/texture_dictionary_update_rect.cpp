#include "tier0/platform.h"

namespace
{
struct TexEntry {
    u64 m_f00;
    u32 m_f08;
    u32 m_f0C;
    void* m_pMat;     // +0x10
    void* m_pTex;     // +0x18
    u32 m_hash;       // +0x20
    u32 m_f24;
    u32 m_f28;
    s32 m_w;          // +0x2C
    s32 m_h;          // +0x30
    s32 m_f34;
    u32 m_flags;      // +0x38
    u32 pad3C;
    void* m_pCtx;     // +0x40
    u16 m_prev;       // +0x48
    u16 m_next;       // +0x4A
    u32 pad4C;
}; // 0x50

struct TexList {
    TexEntry* m_pMemory; // +0x00
    u8 pad08[0x10];
    u16 m_tail;             // +0x18
    u16 m_head;             // +0x1A
    u16 pad1C;
    u16 m_count;            // +0x1E
};

struct TexDict {
    void** vtbl;
    TexList m_textures; // +0x08
};
extern "C" void Tex_BuildRect_140538D70(void* obj, void* dstRect, void* src, void* uvRect, s32 flags);
static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }
}

// @decomp va=0x140539ff0 size=215 status=cleaned symbol=TextureDictionary_UpdateRect name=TextureDictionary::UpdateRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextureDictionary_UpdateRect(
    TexDict* self, s32 id, s32 x, s32 y, const void* rgba, s32 w, s32 h, s32 flags) {
    if (!reinterpret_cast<bool (*)(void*, s32)>(self->vtbl[0x18 / 8])(self, id)) {
        return;
    }
    TexEntry* e = &self->m_textures.m_pMemory[static_cast<u16>(id)];
    if (!e->m_pMat || !e->m_pTex || !(e->m_flags & 1)) {
        return;
    }
    void* tex = e->m_pTex;
    s32 dstRect[4];
    s32 srcRect[4];
    dstRect[2] = w;
    dstRect[3] = h;
    srcRect[0] = 0;
    srcRect[1] = 0;
    srcRect[2] = e->m_w;
    s32 height = e->m_h;

    void* ctx = static_cast<volatile TexEntry*>(e)->m_pCtx;
    srcRect[3] = height;
    dstRect[0] = x;
    dstRect[1] = y;
    Tex_BuildRect_140538D70(ctx, dstRect, const_cast<void*>(rgba), srcRect, flags);
    reinterpret_cast<void (*)(void*, s32*, s32, s32)>(VT(tex)[0x88 / 8])(tex, dstRect, 0, 0);
}
