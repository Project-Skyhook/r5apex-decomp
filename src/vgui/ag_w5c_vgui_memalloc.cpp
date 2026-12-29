// @decomp-ltcg
// VGUI memory-allocated destructors, string setters, and panel helpers.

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

struct IMemAlloc_vm {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct IKVSys_vm {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Free(void* p) = 0;
};

struct ISurface_vm {
    void** vtbl;
    void DeleteTextureByID(s32 id) {
        using Fn = void (__fastcall*)(ISurface_vm*, s32);
        reinterpret_cast<Fn>(vtbl[0x578 / 8])(this, id);
    }
};

struct ILocalize_vm {
    void** vtbl;
    void* Find(const char* token) {
        using Fn = void* (__fastcall*)(ILocalize_vm*, const char*);
        return reinterpret_cast<Fn>(vtbl[0x58 / 8])(this, token);
    }
    void ConvertUnicodeToANSI(void* unicode, char* ansi, s32 ansiBufferSize) {
        using Fn = void (__fastcall*)(ILocalize_vm*, void*, char*, s32);
        reinterpret_cast<Fn>(vtbl[0x70 / 8])(this, unicode, ansi, ansiBufferSize);
    }
};

extern "C" {
    IMemAlloc_vm* g_pMemAlloc_vm;
    IMemAlloc_vm* CreateGlobalMemAlloc_vm();
    void CRT_free_vm(void* p, size_t sz);
    void V_snprintf_vm(char* dst, size_t sz, const char* fmt, ...);

    void* Ctor_502070_vm(void* self, void* owner);
    void* Ctor_48b690_vm(void* self, void* a, void* b);
    void Call_48e710_vm(void* self, void* owner);
    void BaseDtor_4c3050_vm(void* self);
    void BaseDtor_4c8f60_vm(void* self, s32 flags);
    void BaseDtor_4ab150_vm(void* self);
    void Call_4e6a50_vm(void* self, s32 val);
    void BaseApplySettings_4ad440_vm(void* self, void* kv);
    const char* KV_GetString_vm(void* kv, const char* key, const char* defVal);
    void URLLabel_SetURL_vm(void* self, const char* url);
    void Dtor_480600_vm(void* self);
    void Dtor_4812b0_vm(void* self);
    void KV_Dtor_vm(void* kv);

    void* g_pMatSurface_vm;
    ISurface_vm* g_pVGuiSurface_vm;
    ILocalize_vm* g_pVGuiLocalize_vm;
    void* g_pKVSystem_vm;

    u8 g_vtbl_FontRegen_vm;
    u8 g_vtbl_FontRegenBase_vm;
    u8 g_vtbl_Bitmap_vm;
    u8 g_vtbl_BitmapBase_vm;
    u8 g_vtbl_ScalableBorder_vm;
    u8 g_vtbl_ImageBorder_vm;
    u8 g_vtbl_Border_vm;
    u8 g_vtbl_BorderBase_vm;
    u8 g_vtbl_ScalablePanel_vm;
    u8 g_vtbl_RotatingBar_vm;
    u8 g_vtbl_ProgressBar_vm;
    u8 g_vtbl_4a9310_vm;
    u8 g_vtbl_49e930_vm;
    u8 g_vtbl_49e930_sub_vm;
    u8 g_vtbl_ItemButton_vm;
}

static __forceinline IMemAlloc_vm* EnsureMemAlloc_vm() {
    IMemAlloc_vm* p = g_pMemAlloc_vm;
    if (!p) {
        p = CreateGlobalMemAlloc_vm();
        g_pMemAlloc_vm = p;
    }
    return p;
}

static __forceinline void MemFree_Pre_vm(void* ptr) {
    EnsureMemAlloc_vm()->Free(ptr);
}

struct UtlMem_vm {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    void Purge() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
                void* pMem = m_pMemory;
                if (!pAlloc) {
                    pAlloc = CreateGlobalMemAlloc_vm();
                    g_pMemAlloc_vm = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    ~UtlMem_vm() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
                void* pMem = m_pMemory;
                if (!pAlloc) {
                    pAlloc = CreateGlobalMemAlloc_vm();
                    g_pMemAlloc_vm = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->Free(pMem);
            }
        }
    }
};

static __forceinline void DeleteKV_vm(void* kv) {
    if (kv) {
        KV_Dtor_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
    }
}

struct Holder_cdf60_vm {
    u8 pad00[0x40];
    u8* m_pObj;
    u8 m_bFlag48;
    u8 pad49[0xBF];
    u8 m_flags108;
};

// @decomp va=0x1404cdf60 size=103 status=cleaned symbol=Holder_EnsureObj40
extern "C" DECOMP_NOINLINE u8* Holder_EnsureObj40(Holder_cdf60_vm* self) {
    u8* obj = self->m_pObj;
    if (!obj) {
        void* mem = EnsureMemAlloc_vm()->Alloc(0x40);
        obj = mem ? static_cast<u8*>(Ctor_502070_vm(mem, self)) : nullptr;
        self->m_pObj = obj;
        self->m_bFlag48 = 0;
        if (self->m_flags108 & 8) {
            obj[0x38] &= ~8u;
            obj = self->m_pObj;
        }
    }
    return obj;
}

struct ExtBuf_vm {
    void* m_pMem;
    s64 m_nCap;
    s64 m_nFlags;
};

// @decomp va=0x140480c50 size=122 status=cleaned symbol=ExtBuf_SetExternal
extern "C" DECOMP_NOINLINE void ExtBuf_SetExternal(ExtBuf_vm* self, void* ptr, s64 cap) {
    if (self->m_nFlags >= 0) {
        if (self->m_pMem) {
            IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
            void* pMem = self->m_pMem;
            if (!pAlloc) {
                pAlloc = CreateGlobalMemAlloc_vm();
                g_pMemAlloc_vm = pAlloc;
                pMem = self->m_pMem;
            }
            pAlloc->Free(pMem);
            self->m_pMem = nullptr;
        }
        self->m_nCap = 0;
    }
    self->m_pMem = ptr;
    self->m_nCap = cap;
    self->m_nFlags = -1;
}

struct Owner_49e8b0_vm {
    u8 pad00[0x280];
    void* m_pChild;
    u8 pad288[0x30];
    void* m_pKV;        // +0x2B8
    u64 m_pad2C0;       // +0x2C0
    s32 m_nVal2C8;      // +0x2C8
};

// @decomp va=0x14049e8b0 size=122 status=cleaned symbol=Owner_InitChild49e8b0
extern "C" DECOMP_NOINLINE void Owner_InitChild49e8b0(Owner_49e8b0_vm* self) {
    void* mem = EnsureMemAlloc_vm()->Alloc(0x148);
    void* child = mem ? Ctor_48b690_vm(mem, self, self) : nullptr;
    self->m_pChild = child;
    self->m_pad2C0 = 0;
    self->m_nVal2C8 = 0;
    self->m_pKV = nullptr;
    Call_48e710_vm(child, self);
}

struct FontRegen_vm {
    void* vtbl;
    void* m_pBuf;
    u64 pad10;
}; // size 0x18

// @decomp va=0x1405395a0 size=132 status=cleaned symbol=CFontTextureRegen__DeletingDtor
extern "C" DECOMP_NOINLINE FontRegen_vm* CFontTextureRegen__DeletingDtor(FontRegen_vm* self, u32 flags) {
    void* pMem = self->m_pBuf;
    self->vtbl = &g_vtbl_FontRegen_vm;
    if (pMem) {
        IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
        if (!pAlloc) {
            pAlloc = CreateGlobalMemAlloc_vm();
            g_pMemAlloc_vm = pAlloc;
        }
        pAlloc->Free(pMem);
        self->m_pBuf = nullptr;
    }
    self->vtbl = &g_vtbl_FontRegenBase_vm;
    if (flags & 1) {
        CRT_free_vm(self, 0x18);
    }
    return self;
}

struct Bitmap_vm {
    void* vtbl;
    s32 m_nTexID;
    u32 pad0C;
    void* m_pBuf;
};

// @decomp va=0x140529cf0 size=139 status=cleaned symbol=Bitmap__DeletingDtor
extern "C" DECOMP_NOINLINE Bitmap_vm* Bitmap__DeletingDtor(Bitmap_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_Bitmap_vm;
    if (self->m_nTexID != -1) {
        static_cast<ISurface_vm*>(g_pMatSurface_vm)->DeleteTextureByID(self->m_nTexID);
    }
    if (self->m_pBuf) {
        IMemAlloc_vm* pAlloc = g_pMemAlloc_vm;
        void* pMem = self->m_pBuf;
        if (!pAlloc) {
            pAlloc = CreateGlobalMemAlloc_vm();
            g_pMemAlloc_vm = pAlloc;
            pMem = self->m_pBuf;
        }
        pAlloc->Free(pMem);
    }
    self->vtbl = &g_vtbl_BitmapBase_vm;
    if (flags & 1) {
        CRT_free_vm(self, 0x40);
    }
    return self;
}

struct ScalableBorder_vm {
    void* vtbl;
    u8 pad08[0x10];
    void* m_pBuf18;
    u8 pad20[0x20];
    void* m_pBuf40;
};

// @decomp va=0x140522410 size=165 status=cleaned symbol=ScalableImageBorder__DeletingDtor
extern "C" DECOMP_NOINLINE ScalableBorder_vm* ScalableImageBorder__DeletingDtor(ScalableBorder_vm* self, u32 flags) {
    void* p18 = self->m_pBuf18;
    self->vtbl = &g_vtbl_ScalableBorder_vm;
    MemFree_Pre_vm(p18);
    void* p40 = self->m_pBuf40;
    if (p40) {
        MemFree_Pre_vm(p40);
    }
    self->vtbl = &g_vtbl_BorderBase_vm;
    if (flags & 1) {
        CRT_free_vm(self, 0x50);
    }
    return self;
}

struct Obj_4a9310_vm {
    void* vtbl;
    u8 pad08[0x280];
    void* m_pBuf288;
    void* m_pBuf290;
    void* m_pBuf298;
};

// @decomp va=0x1404a9310 size=173 status=cleaned symbol=Obj_4a9310_Dtor
extern "C" DECOMP_NOINLINE void Obj_4a9310_Dtor(Obj_4a9310_vm* self) {
    self->vtbl = &g_vtbl_4a9310_vm;
    void* p288 = self->m_pBuf288;
    MemFree_Pre_vm(p288);
    void* p290 = self->m_pBuf290;
    MemFree_Pre_vm(p290);
    void* p298 = self->m_pBuf298;
    MemFree_Pre_vm(p298);
    BaseDtor_4c3050_vm(self);
}

struct ImageBorder_vm {
    void* vtbl;
    u8 pad08[0x10];
    char* m_pszName;    // +0x18
    u32 pad20;
    s32 m_nTexID;       // +0x24
    u64 pad28;
    void* m_pBuf30;     // +0x30
}; // size 0x40

// @decomp va=0x14051abb0 size=189 status=cleaned symbol=ImageBorder__DeletingDtor
extern "C" DECOMP_NOINLINE ImageBorder_vm* ImageBorder__DeletingDtor(ImageBorder_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_ImageBorder_vm;
    if (self->m_nTexID != -1) {
        static_cast<ISurface_vm*>(g_pMatSurface_vm)->DeleteTextureByID(self->m_nTexID);
    }
    MemFree_Pre_vm(self->m_pszName);
    if (self->m_pBuf30) {
        MemFree_Pre_vm(self->m_pBuf30);
    }
    self->vtbl = &g_vtbl_BorderBase_vm;
    if (flags & 1) {
        CRT_free_vm(self, 0x40);
    }
    return self;
}

struct ScalablePanel_vm {
    void* vtbl;
    u8 pad08[0x284];
    s32 m_nTexID;       // +0x28C
    u8 pad290[8];
    void* m_pBuf298;    // +0x298
    void* m_pBuf2A0;    // +0x2A0
}; // size 0x2B0

// @decomp va=0x1404e2a40 size=191 status=cleaned symbol=ScalableImagePanel__vfunc_37
extern "C" DECOMP_NOINLINE ScalablePanel_vm* ScalableImagePanel__vfunc_37(ScalablePanel_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_ScalablePanel_vm;
    if (self->m_nTexID != -1) {
        g_pVGuiSurface_vm->DeleteTextureByID(self->m_nTexID);
    }
    MemFree_Pre_vm(self->m_pBuf298);
    MemFree_Pre_vm(self->m_pBuf2A0);
    BaseDtor_4c3050_vm(self);
    if (flags & 1) {
        CRT_free_vm(self, 0x2B0);
    }
    return self;
}

struct RotatingBar_vm {
    void* vtbl;
    u8 pad08[0x290];
    void* m_pBuf298;    // +0x298
    u32 pad2A0;
    s32 m_nTexID;       // +0x2A4
    void* m_pBuf2A8;    // +0x2A8
}; // size 0x2E0

// @decomp va=0x1404e1fa0 size=201 status=cleaned symbol=RotatingProgressBar__vfunc_37
extern "C" DECOMP_NOINLINE RotatingBar_vm* RotatingProgressBar__vfunc_37(RotatingBar_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_RotatingBar_vm;
    if (self->m_nTexID != -1) {
        g_pVGuiSurface_vm->DeleteTextureByID(self->m_nTexID);
    }
    MemFree_Pre_vm(self->m_pBuf2A8);
    self->vtbl = &g_vtbl_ProgressBar_vm;
    MemFree_Pre_vm(self->m_pBuf298);
    BaseDtor_4c3050_vm(self);
    if (flags & 1) {
        CRT_free_vm(self, 0x2E0);
    }
    return self;
}

struct BorderSide_vm {
    void* m_pName;
    u64 pad08;
};

struct Border_vm {
    void* vtbl;
    u8 pad08[0x10];
    void* m_pName;              // +0x18
    u64 pad20;
    BorderSide_vm m_sides[4];   // +0x28
}; // size 0x68

// @decomp va=0x14051a290 size=203 status=cleaned symbol=Border__DeletingDtor
extern "C" DECOMP_NOINLINE Border_vm* Border__DeletingDtor(Border_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_Border_vm;
    MemFree_Pre_vm(self->m_pName);
    for (s32 i = 0; i < 4; ++i) {
        MemFree_Pre_vm(self->m_sides[i].m_pName);
    }
    self->vtbl = &g_vtbl_BorderBase_vm;
    if (flags & 1) {
        CRT_free_vm(self, 0x68);
    }
    return self;
}

struct Obj_50b980_vm {
    u8 pad00[0x320];
    char* m_pszText;    // +0x320
    s32 m_nLen;         // +0x328
};

// @decomp va=0x14050b980 size=215 status=cleaned symbol=Obj_50b980_SetText
extern "C" DECOMP_NOINLINE void Obj_50b980_SetText(Obj_50b980_vm* self, const char* text) {
    s64 len = static_cast<s64>(strlen(text));
    if (len > static_cast<s64>(self->m_nLen) || !self->m_pszText) {
        MemFree_Pre_vm(self->m_pszText);
        self->m_pszText = static_cast<char*>(EnsureMemAlloc_vm()->Alloc(len + 1));
    }
    char* dst = self->m_pszText;
    const char* src = text;
    char ch;
    do {
        ch = *src++;
        *dst++ = ch;
    } while (ch != '\0');
    self->m_nLen = static_cast<s32>(len);
}

struct Obj_4800a0_vm {
    u64 pad00;
    UtlMem_vm m_mem08;  // +0x08
    u8 pad20[0x20];
    UtlMem_vm m_mem40;  // +0x40
    s32 m_nCount58;     // +0x58
};

// @decomp va=0x1404800a0 size=225 status=cleaned symbol=Obj_4800a0_Dtor
extern "C" DECOMP_NOINLINE void Obj_4800a0_Dtor(Obj_4800a0_vm* self) {
    Dtor_480600_vm(self);
    self->m_nCount58 = 0;
    self->m_mem40.Purge();
    self->m_mem40.Purge();
    Dtor_4812b0_vm(self);
    self->m_mem08.Purge();
}

struct ScalablePanel239_vm {
    void** vtbl;
    u8 pad08[0x290];
    char* m_pszImage; // +0x298
};

// @decomp va=0x1404e2b00 size=244 status=cleaned symbol=ScalableImagePanel__vfunc_239
extern "C" DECOMP_NOINLINE void ScalableImagePanel__vfunc_239(ScalablePanel239_vm* self, const char* name) {
    MemFree_Pre_vm(self->m_pszImage);
    self->m_pszImage = nullptr;
    if (*name != '\0') {
        s32 len = static_cast<s32>(strlen(name)) + 1;
        MemFree_Pre_vm(nullptr);
        char* buf = static_cast<char*>(EnsureMemAlloc_vm()->Alloc(static_cast<s64>(len)));
        self->m_pszImage = buf;
        V_snprintf_vm(buf, static_cast<s64>(len), "%s", name);
        using LoadFn = void (__fastcall*)(void*, s32, s32);
        reinterpret_cast<LoadFn>(self->vtbl[0x240 / 8])(self, 0, 0);
    }
}

struct Obj_4b1430_vm {
    void* m_pKV00;
    u64 pad08;
    void* m_pKV10;
    u8 pad18[0x18];
    UtlMem_vm m_mem30;  // +0x30
    s32 m_nCount48;     // +0x48
}; // size 0x60

// @decomp va=0x1404b1430 size=246 status=cleaned symbol=Obj_4b1430_Delete
extern "C" DECOMP_NOINLINE void Obj_4b1430_Delete(void* unused, Obj_4b1430_vm* obj) {
    if (!obj) {
        return;
    }
    DeleteKV_vm(obj->m_pKV00);
    DeleteKV_vm(obj->m_pKV10);
    obj->m_nCount48 = 0;
    obj->m_mem30.Purge();
    obj->m_mem30.Purge();
    CRT_free_vm(obj, 0x60);
}

struct Obj_49e930_vm {
    void* vtbl;
    u8 pad08[0x278];
    void* m_pChild280;
    void* m_vtbl288;
    u8 pad290[0x28];
    void* m_pKV2B8;
    void* m_pBuf2C0;
};

// @decomp va=0x14049e930 size=168 status=cleaned symbol=Obj_49e930_Dtor
extern "C" DECOMP_NOINLINE void Obj_49e930_Dtor(Obj_49e930_vm* self) {
    self->vtbl = &g_vtbl_49e930_vm;
    BaseDtor_4c8f60_vm(self, 0);
    MemFree_Pre_vm(self->m_pBuf2C0);
    void* child = self->m_pChild280;
    if (child) {
        using DtorFn = void (__fastcall*)(void*, s32);
        reinterpret_cast<DtorFn>((*reinterpret_cast<void***>(child))[0])(child, 1);
    }
    void* kv = self->m_pKV2B8;
    if (kv) {
        KV_Dtor_vm(kv);
        reinterpret_cast<IKVSys_vm*>(&g_pKVSystem_vm)->Free(kv);
    }
    self->m_vtbl288 = &g_vtbl_49e930_sub_vm;
    BaseDtor_4c3050_vm(self);
}

struct ItemButton_vm {
    void* vtbl;
    u8 pad08[0x330];
    void* m_pKV;        // +0x338
    u8 pad340[0x28];
    UtlMem_vm m_mem;    // +0x368
    s32 m_nCount;       // +0x380
}; // size 0x398

// @decomp va=0x1404e7fd0 size=293 status=cleaned symbol=CItemButton__vfunc_37
extern "C" DECOMP_NOINLINE ItemButton_vm* CItemButton__vfunc_37(ItemButton_vm* self, u32 flags) {
    self->vtbl = &g_vtbl_ItemButton_vm;
    DeleteKV_vm(self->m_pKV);
    Call_4e6a50_vm(self, -1);
    self->m_nCount = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
    BaseDtor_4ab150_vm(self);
    if (flags & 1) {
        CRT_free_vm(self, 0x398);
    }
    return self;
}

struct URLLabel_vm {
    u8 pad00[0x320];
    char* m_pszURL; // +0x320
    s32 m_nURLLen;  // +0x328

    void SetURL(const char* url) {
        s64 len = static_cast<s64>(strlen(url));
        if (len > static_cast<s64>(m_nURLLen) || !m_pszURL) {
            MemFree_Pre_vm(m_pszURL);
            m_pszURL = static_cast<char*>(EnsureMemAlloc_vm()->Alloc(len + 1));
        }
        const char* src = url;
        char* dst = m_pszURL;
        char ch;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != '\0');
        m_nURLLen = static_cast<s32>(len);
    }
};

// @decomp va=0x14050ba90 size=340 status=cleaned symbol=URLLabel__vfunc_95
extern "C" DECOMP_NOINLINE void URLLabel__vfunc_95(URLLabel_vm* self, void* kv) {
    BaseApplySettings_4ad440_vm(self, kv);
    const char* url = KV_GetString_vm(kv, "URLText", nullptr);
    if (!url) {
        return;
    }
    if (*url == '#') {
        void* uni = g_pVGuiLocalize_vm->Find(url + 1);
        if (!uni) {
            return;
        }
        char buf[0x200];
        g_pVGuiLocalize_vm->ConvertUnicodeToANSI(uni, buf, sizeof(buf));
        self->SetURL(buf);
    } else {
        URLLabel_SetURL_vm(self, url);
    }
}
