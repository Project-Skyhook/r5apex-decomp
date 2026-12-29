// Small CInputWin32, Bitmap, CMatSystemSurface, and CWin32Surface helpers.

#include <stdint.h>

struct InputCtxTM
{
    uint8_t pad000[0x559];
    uint8_t m_b559; // +0x559
    uint8_t pad55a[0x86];
};

struct CInputWin32TM
{
    uint8_t pad000[0x368];
    uint8_t m_DefaultCtx[0x559]; // +0x368
    uint8_t m_bDefault559;       // +0x8c1
    uint8_t pad8c2[0x7e];
    int32_t m_hContext;          // +0x940
    uint32_t pad944;
    InputCtxTM* m_pContexts;     // +0x948
};

// @decomp va=0x140521de0 symbol=CInputWin32_GetContextFlag559 status=cleaned name=CInputWin32::vfunc_72 subsys=vgui_and_input
extern "C" uint8_t CInputWin32_GetContextFlag559(CInputWin32TM* self)
{
    int idx = self->m_hContext;
    InputCtxTM* ctx = (idx == -1) ? (InputCtxTM*)&self->m_DefaultCtx : &self->m_pContexts[idx];
    return ctx->m_b559;
}

struct ISurfaceBmpTM
{
    void** vtable;
    void GetTextureSize(int id)
    {
        typedef void (*Fn)(ISurfaceBmpTM*, int);
        (*(Fn*)((uint8_t*)vtable + 0x580))(this, id);
    }
};

extern "C" ISurfaceBmpTM* g_pSurfaceBmpTM;

struct BitmapTM
{
    uint8_t pad00[0x08];
    int32_t m_iTexId; // +0x08
};

struct IMatRenderCtxTM
{
    void** vtable;
    void Release()
    {
        typedef void (*Fn)(IMatRenderCtxTM*);
        (*(Fn*)((uint8_t*)vtable + 0x08))(this);
    }
    void Bind(void* mat, void* proxy)
    {
        typedef void (*Fn)(IMatRenderCtxTM*, void*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x98))(this, mat, proxy);
    }
};

struct IMaterialSystemTM
{
    void** vtable;
    IMatRenderCtxTM* GetRenderContext()
    {
        typedef IMatRenderCtxTM* (*Fn)(IMaterialSystemTM*);
        return (*(Fn*)((uint8_t*)vtable + 0x3f0))(this);
    }
};

extern "C" IMaterialSystemTM* g_pMatSysTM;

struct MatSurfBindTM
{
    uint8_t pad00[0x50];
    void* m_pWhiteMat; // +0x50
};

struct CWin32SurfStrTM
{
    void** vtable;
    void DrawUnicodeString(const wchar_t* text, size_t len)
    {
        typedef void (*Fn)(CWin32SurfStrTM*, const wchar_t*, size_t);
        (*(Fn*)((uint8_t*)vtable + 0xf0))(this, text, len);
    }
};

struct FontMgrTM
{
    uint8_t pad[8];
};

extern "C" FontMgrTM g_FontMgrTM;
extern "C" void FontMgr_GetCharABCwide(FontMgrTM* mgr, int font, uint16_t ch, int* a, int* b);

struct IMemAllocTM
{
    void** vtable;
    void* Realloc(void* p, size_t sz)
    {
        typedef void* (*Fn)(IMemAllocTM*, void*, size_t);
        return (*(Fn*)((uint8_t*)vtable + 0x18))(this, p, sz);
    }
};

extern "C" IMemAllocTM* g_pMemAllocTM;
extern "C" IMemAllocTM* CreateGlobalMemAllocTM();

