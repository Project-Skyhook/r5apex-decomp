// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier0/print_stream.h"

// --- Merged from vphysics_ops_5.cpp ---
namespace ag_u0 {
// Source Engine: QHull error exit, UTF-8/wide conversion, VTF buffer binding,
// process execution helper, surface cursor update, and render target sizing.

extern "C" {
    void QHull_PrintFunc(const char* msg);                                         // 0x14058a1c0
    __declspec(noreturn) void QHull_ErrorExit(s32 code, void* ctx, void* arg);     // 0x140588280
    __declspec(dllimport) s32 WideCharToMultiByte(
        u32 cp, u32 flags, const u16* src, s32 srcLen, char* dst, s32 dstLen,
        const char* defChar, s32* usedDef);                                        // 0x141296718
    __declspec(dllimport) s32 MultiByteToWideChar(
        u32 cp, u32 flags, const char* src, s32 srcLen, u16* dst, s32 dstLen);     // 0x141296900
}

// @decomp va=0x140581430 symbol=QHull_InfiniteLoop status=cleaned name=sub_140581430 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_InfiniteLoop(void* ctx)
{
    QHull_PrintFunc("qhull internal error (qh_infiniteloop): potential infinite loop detected\n");
    QHull_ErrorExit(5, ctx, nullptr);
}

// @decomp va=0x1405a05c0 symbol=WideToUtf8 status=cleaned name=sub_1405a05c0 subsys=physics
extern "C" DECOMP_NOINLINE s64 WideToUtf8(const u16* src, char* dst, s64 dstSize)
{
    if (dstSize > 0)
        dst[0] = 0;
    s32 ret = WideCharToMultiByte(65001, 0, src, -1, dst, (s32)dstSize, nullptr, nullptr);
    if (dstSize > 0)
        dst[dstSize - 1] = 0;
    return (s64)ret;
}

// @decomp va=0x1405a0560 symbol=Utf8ToWide status=cleaned name=sub_1405a0560 subsys=physics
extern "C" DECOMP_NOINLINE s64 Utf8ToWide(const char* src, u16* dst, u64 dstBytes)
{
    u64 chars = dstBytes >> 1;
    dst[0] = 0;
    s32 res = MultiByteToWideChar(65001, 0, src, -1, dst, (s32)chars);
    dst[chars - 1] = 0;
    return (s64)res;
}

struct VTFTexture5a16f0
{
    void** vtbl;
    u8 pad08[0x24];
    s32 bufSize; // +0x2c
    u8 pad30[0x08];
    void* buf;   // +0x38
};

// @decomp va=0x1405a16f0 symbol=CVTFTexture_vfunc59 status=cleaned name=CVTFTexture::vfunc_59 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_vfunc59(VTFTexture5a16f0* self, void* buf, u64 size)
{
    ((void (*)(VTFTexture5a16f0*, s32))(*(void***)self)[0x1d0 / 8])(self, 0);
    self->bufSize = (s32)size;
    self->buf = buf;
}

// @decomp va=0x14059faa0 symbol=CProcessUtils_SimpleRunProcess status=cleaned name=CProcessUtils::SimpleRunProcess subsys=physics
extern "C" DECOMP_NOINLINE s32 CProcessUtils_SimpleRunProcess(void* self, const char* cmd, const char* args, void* outBuf)
{
    void* proc = ((void* (*)(void*, const char*, u32, const char*))(*(void***)self)[0x48 / 8])(
        self, cmd, outBuf ? 1u : 0u, args);
    if (!proc)
        return -1;
    s32 exitCode = ((s32 (*)(void*))(*(void***)proc)[0x18 / 8])(proc);
    if (outBuf)
    {
        void* stream = ((void* (*)(void*))(*(void***)proc)[0x28 / 8])(proc);
        ((void (*)(void*, void*, u64))(*(void***)stream)[0x20 / 8])(stream, outBuf, 0x7fffffffffffffffull);
    }
    ((void (*)(void*))(*(void***)proc)[0x00 / 8])(proc);
    return exitCode;
}

struct SurfaceSlot
{
    void* obj;  // +0x00
    u8 pad08[0x10];
    s32 active; // +0x18
    u8 pad1c[0x14];
};
static_assert(sizeof(SurfaceSlot) == 0x30, "SurfaceSlot");

struct SurfaceObj
{
    u8 pad00[0x110];
    s32 slotIdx; // +0x110
};

extern SurfaceSlot* g_SurfaceSlots; // 0x1641e62c0

// @decomp va=0x140544b60 symbol=CMatSystemSurface_vfunc148 status=cleaned name=CMatSystemSurface::vfunc_148 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc148(SurfaceObj* self, float x, float y)
{
    SurfaceSlot* slot = &g_SurfaceSlots[self->slotIdx];
    if (!slot->active)
        return;
    u8* obj = *(u8**)((u8*)slot->obj + 8);
    u32 flags = obj ? ((u32 (*)(u8*))(*(void***)obj)[0x58 / 8])(obj) : 0;
    if (!(flags & (1u << 11)))
        return;
    u8* dst = *(u8**)((u8*)slot->obj + 8);
    *(float*)(dst + 0xc54) = x;
    *(float*)(dst + 0xc58) = y;
}

extern void* g_RTDevice_54cea0[]; // 0x141f0b080

struct RTObj_54cea0
{
    u64 pad00;
    u8 flag08;      // +0x08
    u8 initialized; // +0x09
    u8 pad0a[0x06];
    void* resource; // +0x10
    u8 pad18[0x0c];
    s32 width;      // +0x24
    s32 height;     // +0x28
    u32 handle;     // +0x2c
};

// @decomp va=0x14054cea0 symbol=RenderTarget_UpdateSize status=cleaned name=sub_14054cea0 subsys=physics
extern "C" DECOMP_NOINLINE void RenderTarget_UpdateSize(RTObj_54cea0* self, void* res, s32 w, s32 h)
{
    self->resource = res;
    bool changed = (self->width != w || self->height != h);
    self->width = w;
    self->height = h;
    if (!self->initialized || !w || !h)
        return;
    if (changed && self->handle != 0)
    {
        void** vtbl = *(void***)g_RTDevice_54cea0;
        ((void (*)(void*, u32))vtbl[0x08 / 8])(g_RTDevice_54cea0, self->handle);
        self->handle = 0;
    }
    if (self->handle == 0)
    {
        void** vtbl = *(void***)g_RTDevice_54cea0;
        self->handle = ((u32 (*)(void*, bool))vtbl[0x00 / 8])(g_RTDevice_54cea0, true);
    }
    void** vtbl = *(void***)g_RTDevice_54cea0;
    ((void (*)(void*, u32, void*, s32, s32, s32, s32))vtbl[0x58 / 8])(
        g_RTDevice_54cea0, self->handle, res, w, h, 0, 2);
    self->flag08 = 1;
    vtbl = *(void***)g_RTDevice_54cea0;
    self->initialized = ((u8 (*)(void*, u32))vtbl[0x18 / 8])(g_RTDevice_54cea0, self->handle);
}
} // namespace ag_u0

// --- Merged from vphysics_ops_6.cpp ---
namespace ag_u1 {
// Source Engine: Physics dispatch helpers, ID registration, sort comparator,
// async color correction polling, and system object binding.

extern "C" {
    void* Phys_Dispatch3(void* a, void* b, void* c);     // 0x140556a10
    void* Phys_DispatchOther(void* obj);                 // 0x140555970
    s32 ColorCorr_PollHandle(void* mgr, void* handle);   // 0x1405aae20
    void ColorCorr_LogWarn(const char* msg);             // 0x1408ddb70
    void* Phys_GetSystem_72b670();                       // 0x14072b670
}

extern s32 g_PhysIdTable[28];   // 0x14d410bf0
extern u8 g_ColorCorrMgr[];     // 0x141f11fd0
extern u8 g_ColorCorrSlots[];   // 0x141f11fd8

struct PhysVariantObj
{
    u16 pad00;
    u16 kind;    // +0x02
    u32 pad04;
    void** args; // +0x08
};

struct PhysSortKey
{
    u32 pad00;
    u8 valid;   // +0x04
    u8 pad05[3];
    float dist; // +0x08
};

struct ColorCorrSlot
{
    void* handle; // +0x00
    u8 pad08[6];
    u8 ready;     // +0x0e
    u8 pad0f;
};

// @decomp va=0x140556c40 symbol=Phys_DispatchVariant status=cleaned name=sub_140556c40 subsys=physics
extern "C" DECOMP_NOINLINE void* Phys_DispatchVariant(PhysVariantObj* self)
{
    if (self->kind < 3)
        return nullptr;
    if (self->kind == 3)
    {
        void** args = self->args;
        void* c = args[2];
        void* b = args[1];
        void* a = args[0];
        return Phys_Dispatch3(a, b, c);
    }
    return Phys_DispatchOther(self);
}

// @decomp va=0x140561a70 symbol=Phys_RegisterId status=cleaned name=sub_140561a70 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_RegisterId(s32 id)
{
    for (s32 i = 0; i < 28; ++i)
    {
        if (g_PhysIdTable[i] == id)
            return;
        if (g_PhysIdTable[i] == 0)
        {
            g_PhysIdTable[i] = id;
            return;
        }
    }
}

// @decomp va=0x1405be4c0 symbol=Phys_CompareSortKey status=cleaned name=sub_1405be4c0 subsys=physics
extern "C" DECOMP_NOINLINE s32 Phys_CompareSortKey(const PhysSortKey* a, const PhysSortKey* b)
{
    if (a->valid && !b->valid)
        return -1;
    if (!a->valid && b->valid)
        return 1;
    if (a->dist > b->dist)
        return -1;
    if (b->dist > a->dist)
        return 1;
    return 0;
}

// @decomp va=0x1405abfb0 symbol=ColorCorr_PollAsync status=cleaned name=sub_1405abfb0 subsys=physics
extern "C" DECOMP_NOINLINE bool ColorCorr_PollAsync(void* self, s32 idx)
{
    (void)self;
    ColorCorrSlot* slot = &((ColorCorrSlot*)g_ColorCorrSlots)[idx];
    switch (ColorCorr_PollHandle(g_ColorCorrMgr, slot->handle))
    {
    case 0:
        return false;
    case 1:
        slot->ready = 1;
        return true;
    case 2:
        ColorCorr_LogWarn("CColorCorrectionMgr::ScriptColorCorrection_PollAsync: Got AsyncResult_Error.");
        break;
    }
    return true;
}

// @decomp va=0x1405bd7e0 symbol=Phys_CreateAndBind status=cleaned name=sub_1405bd7e0 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_CreateAndBind(void* a1, void* a2, void* a3, void* name)
{
    (void)a1; (void)a2; (void)a3;
    void* sys = Phys_GetSystem_72b670();
    void* obj = ((void* (*)(void*, void*, s32, s32, void*, void*))(*(void***)sys)[0x10 / 8])(
        sys, name, 0x64, 0, nullptr, nullptr);
    if (obj)
    {
        void* sys2 = Phys_GetSystem_72b670();
        ((void (*)(void*, void*))(*(void***)sys2)[0x18 / 8])(sys2, obj);
    }
}
} // namespace ag_u1

// --- Merged from vphysics_ops_7.cpp ---
namespace ag_u2 {
// Source Engine: Physics qhull diagnostics, memory size registration, facet selection, and unique vector scaling.

// =============================================================================
// 0x140570cb0 qh_printridge / 0x140581390 qh_furthestnext
// =============================================================================
struct QhullFacet
{
    f64 furthestdist;   // +0x00
    u8 pad08[0x30];
    QhullFacet* next;   // +0x38
    u8 pad40[0x18];
    void* outsideset;   // +0x58
    u8 pad60[0x0c];
    s32 id;             // +0x6c
};

struct QhullRidge
{
    void* vertices;     // +0x00
    QhullFacet* top;    // +0x08
    QhullFacet* bottom; // +0x10
    u32 flags;          // +0x18
};

extern QhullFacet* g_QhullFacetList; // 0x14d4114c8
extern QhullFacet* g_QhullFacetTail; // 0x14d4114d8
extern s32 g_QhullTrace;             // 0x14d410b54
extern void* g_QhullErrFile;         // 0x14d4114a8
extern "C" void __fastcall qh_removefacet(QhullFacet* f); // 0x14057da10
extern "C" void __fastcall qh_prependfacet(QhullFacet* f, QhullFacet** list); // 0x1405833f0
extern "C" void __fastcall qh_printvertexlist(void* fp, const char* msg, void* verts); // 0x1405713a0

// @decomp va=0x140570cb0 symbol=qh_printridge status=cleaned name=qh_printridge subsys=physics
extern "C" DECOMP_NOINLINE void qh_printridge(void* fp, const QhullRidge* ridge)
{
    if (!fp)
        return;

    PrintStream_1401DBCB0(fp, "     - r%d", ridge->flags & 0xffffff);
    if (ridge->flags & 0x2000000)
        PrintStream_1401DBCB0(fp, " tested");
    if (ridge->flags & 0x4000000)
        PrintStream_1401DBCB0(fp, " nonconvex");
    PrintStream_1401DBCB0(fp, "\n");
    qh_printvertexlist(fp, "           vertices:", ridge->vertices);
    if (ridge->top && ridge->bottom)
        PrintStream_1401DBCB0(fp, "           between f%d and f%d\n", ridge->top->id, ridge->bottom->id);
}

// @decomp va=0x140581390 symbol=qh_furthestnext status=cleaned name=qh_furthestnext subsys=physics
extern "C" DECOMP_NOINLINE void qh_furthestnext(void)
{
    QhullFacet* maxfacet = nullptr;
    f64 maxdist = -1.7976931348623157e+308;
    for (QhullFacet* facet = g_QhullFacetList; facet && facet->next; facet = facet->next)
    {
        if (facet->outsideset && facet->furthestdist > maxdist)
        {
            maxfacet = facet;
            maxdist = facet->furthestdist;
        }
    }
    if (maxfacet)
    {
        qh_removefacet(maxfacet);
        qh_prependfacet(maxfacet, &g_QhullFacetTail);
        if (g_QhullTrace >= 1)
            PrintStream_1401DBCB0(g_QhullErrFile, "qh_furthestnext: made f%d next facet (dist %.2g)\n", maxfacet->id, maxdist);
    }
}

// =============================================================================
// 0x140572bf0 QHull_MemSize
// =============================================================================
extern s32 g_qh_mem_setup;       // 0x14d411690
extern s32 g_qh_mem_align;       // 0x14d411694
extern s32 g_qh_mem_num_sizes;   // 0x14d411688
extern s32 g_qh_mem_max_sizes;   // 0x14d41168c
extern s32* g_qh_mem_size_table; // 0x14d4116a0
extern "C" void __cdecl QHull_PrintError(const char* fmt, ...); // 0x14058a1c0
extern "C" __declspec(noreturn) void __cdecl QHull_ErrExit(s32 code, void* a, void* b); // 0x140588280

// @decomp va=0x140572bf0 symbol=QHull_MemSize status=cleaned name=QHull_MemSize subsys=physics
extern "C" DECOMP_NOINLINE void QHull_MemSize(s32 size)
{
    if (g_qh_mem_setup)
    {
        QHull_PrintError("qhull error (qh_memsize): called after qhmem_setup\n");
        QHull_ErrExit(5, nullptr, nullptr);
    }
    size = (size + g_qh_mem_align) & ~g_qh_mem_align;
    s32 i = g_qh_mem_num_sizes;
    while (i)
    {
        --i;
        if (g_qh_mem_size_table[i] == size)
            return;
    }
    if (g_qh_mem_num_sizes < g_qh_mem_max_sizes)
    {
        g_qh_mem_size_table[g_qh_mem_num_sizes++] = size;
        return;
    }
    QHull_PrintError("qhull warning (memsize): free list table has room for only %d sizes\n", g_qh_mem_max_sizes);
}

// =============================================================================
// 0x140588c50 Phys_ScaleUniqueVec3
// =============================================================================
struct Vec3Array
{
    s32 alloc;   // +0x00
    s32 count;   // +0x04
    f32** items; // +0x08
};

extern "C" void __fastcall Vec3Array_Grow(Vec3Array* arr); // 0x1405897a0

// @decomp va=0x140588c50 symbol=Phys_ScaleUniqueVec3 status=cleaned name=Phys_ScaleUniqueVec3 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_ScaleUniqueVec3(f32* v, f32 scale, Vec3Array* seen)
{
    s32 i = 0;
    for (; i < seen->count; ++i)
    {
        if (seen->items[i] == v)
            break;
    }
    if (i == seen->count)
    {
        if (seen->count >= seen->alloc)
            Vec3Array_Grow(seen);
        seen->items[seen->count++] = v;
        v[0] = scale * v[0];
        v[1] = scale * v[1];
        v[2] = scale * v[2];
    }
}
} // namespace ag_u2

// --- Merged from vphysics_ops_8.cpp ---
namespace ag_u3 {
// Source Engine vphysics / qhull: set size query utility.

namespace
{
struct setelem_t
{
    union
    {
        void* p;
        s32 i;
    };
};

struct setT
{
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

extern "C" void QHull_PrintFunc_14058a1c0(const char* fmt, ...);
extern "C" void qh_setprint_140584480(void* fp, const char* string, setT* set);
extern "C" void qh_errexit_140588280(s32 exitcode, void* facet, void* ridge);
extern "C" void* g_qh_ferr_14d4116d0;
} // namespace

// @decomp va=0x1405845c0 symbol=qh_setsize status=cleaned name=sub_1405845c0 subsys=physics
extern "C" DECOMP_NOINLINE s32 qh_setsize(setT* set)
{
    if (!set)
        return 0;
    s32 maxsize = set->maxsize;
    s32 siz = set->e[maxsize].i;
    if (siz)
    {
        --siz;
        if (siz > maxsize)
        {
            QHull_PrintFunc_14058a1c0("qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n", siz, maxsize);
            qh_setprint_140584480(g_qh_ferr_14d4116d0, "set: ", set);
            qh_errexit_140588280(5, nullptr, nullptr);
        }
    }
    else
    {
        siz = maxsize;
    }
    return siz;
}
} // namespace ag_u3

// --- Merged from vphysics_ops_9.cpp ---
namespace ag_u4 {
// Physics ID classification switch matched cleanly under default MSVC 14.13 flags.

// @decomp va=0x1405a9f60 size=79 status=cleaned symbol=Phys_IsValidId_w3d
extern "C" __declspec(noinline) bool Phys_IsValidId_w3d(int id) {
    switch (id) {
    case 0x8d: case 0x8e: case 0xf1: case 0x11a: case 0x11b:
    case 0x1f3: case 0x1f4: case 0x1f5: case 0x1f6: case 0x1f7:
    case 0x1f8: case 0x1f9: case 0x1fa: case 0x1fb: case 0x1fc:
    case 0x1fd: case 0x1fe: case 0x1ff: case 0x200: case 0x201:
    case 0x202: case 0x203: case 0x204: case 0x205: case 0x206:
    case 0x207: case 0x208: case 0x209: case 0x20a: case 0x20b:
    case 0x20c: case 0x20d:
    case 0x259: case 0x25a: case 0x25b: case 0x25c: case 0x25d:
    case 0x25e: case 0x25f: case 0x260: case 0x261: case 0x262:
    case 0x263: case 0x264: case 0x265: case 0x266: case 0x267:
    case 0x268: case 0x269: case 0x26a: case 0x26b: case 0x26c:
    case 0x26d: case 0x26e: case 0x26f: case 0x270: case 0x271:
    case 0x272: case 0x273:
    case 0x315: case 0x316:
        return true;
    default:
        return false;
    }
}
} // namespace ag_u4
