// Source Engine: ClientClassInit<DT_Beam> networked receive table definition.
// @decomp-flags /GA
#include <cstring>
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" char* CopyStr_1411BD6D0(char*, const char*, size_t);

#include <new>

namespace BeamDT
{

struct RecvTable { u8 pad[0x4bc]; int classSize; u8 tail[0x20]; };
using RecvVarProxyFn = void (*)();

struct MemAllocVTable
{
    void* pad0;
    void* (*Alloc)(void*, size_t);
};

struct IMemAlloc
{
    MemAllocVTable* vtable;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* GetMemAlloc_140462930();

static FORCEINLINE void* AllocMem(size_t size)
{
    IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
    if (!pAlloc)
    {
        pAlloc = GetMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = pAlloc;
    }
    return pAlloc->vtable->Alloc(pAlloc, size);
}

extern "C" void InitRecvTable_1405A7AA0(RecvTable*, void*, s32, const char*);
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" void Proxy_1407E8DE0();
extern "C" RecvTable g_RecvTable_142316230;
extern "C" RecvTable g_RecvTable_14231BF30;
extern "C" const char* g_ArrayElementNames_141315840[];

struct RecvProp
{
    s32            m_RecvType;         // +0x00
    s32            m_Offset;           // +0x04
    s32            m_nFlags;           // +0x08
    s32            m_nSize;            // +0x0c
    s32            m_nExtra10;         // +0x10
    s32            m_nBits;            // +0x14
    s32            m_nStringBufSize;   // +0x18
    s32            m_pad1c;            // +0x1c
    RecvTable*     m_pDataTable;       // +0x20
    const char*    m_pVarName;         // +0x28
    u8             m_pad30[0x10];      // +0x30
    RecvProp*      m_pArrayProp;       // +0x40
    RecvVarProxyFn m_ProxyFn;          // +0x48
    RecvVarProxyFn m_DataTableProxyFn; // +0x50
    s32            m_ElementStride;    // +0x58
    s32            m_nElements;        // +0x5c
    const char*    m_pParentArrayName; // +0x60

    FORCEINLINE void InitZero()
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    struct TRaw {};
    FORCEINLINE RecvProp(TRaw) {}

    FORCEINLINE RecvProp()
    {
        InitZero();
    }

    FORCEINLINE RecvProp(const char* name)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    struct TInt {};
    FORCEINLINE RecvProp(TInt, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TInt2 {};
    FORCEINLINE RecvProp(TInt2, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TInt3 {};
    FORCEINLINE RecvProp(TInt3, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TVecFlt {};
    FORCEINLINE RecvProp(TVecFlt, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TVecFlt2 {};
    FORCEINLINE RecvProp(TVecFlt2, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TVecFlt3 {};
    FORCEINLINE RecvProp(TVecFlt3, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TDataTable {};
    FORCEINLINE RecvProp(TDataTable, const char* name, s32 type, s32 offset, s32 flags, s32 bits, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        memset(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = table;
    }
};

static FORCEINLINE RecvProp MakeRecvPropInt(const char* name, s32 offset, s32 size, s32 flags, RecvVarProxyFn proxy)
{
    RecvProp ret(RecvProp::TRaw{});
    Clear_14119FFD0(&ret, 0, 0x68);
    ret.m_nElements = 1;
    ret.m_ElementStride = -1;
    ret.m_nSize = size;
    ret.m_nExtra10 = 0;
    ret.m_pVarName = name;
    ret.m_Offset = offset;
    ret.m_nFlags = flags;
    ret.m_RecvType = 0;
    ret.m_nBits = 0;
    ret.m_ProxyFn = proxy;
    return ret;
}

static FORCEINLINE RecvProp MakeRecvPropArray3(const char* arrayName, size_t nameBufLen, s32 arrayOffset, s32 count, RecvProp elemProp)
{
    RecvProp ret;
    ret.m_pVarName = arrayName;
    ret.m_Offset = arrayOffset;
    ret.m_RecvType = 0xa;
    ret.m_DataTableProxyFn = Proxy_1405A8010;
    ret.m_nFlags = 0;

    struct RecvPropArr10 { RecvProp a[10]; };
    RecvProp* pProps = static_cast<RecvProp*>(AllocMem(sizeof(RecvProp) * 10));
    if (pProps)
    {
        new (pProps) RecvPropArr10;
    }
    else
    {
        pProps = nullptr;
    }

    char* pNameBuf = static_cast<char*>(AllocMem(nameBufLen));
    CopyStr_1411BD6D0(pNameBuf, arrayName, nameBufLen);
    pNameBuf[nameBufLen - 1] = 0;

    for (s64 i = 0; i < count; ++i)
    {
        pProps[i] = elemProp;
        s32 off = static_cast<s32>(i * 4);
        if (pProps[i].m_nBits & 0x10)
        {
            off += arrayOffset;
        }
        pProps[i].m_Offset = off;
        pProps[i].m_pVarName = g_ArrayElementNames_141315840[i];
        pProps[i].m_pParentArrayName = pNameBuf;
    }

    RecvTable* pTable = static_cast<RecvTable*>(AllocMem(0x4e0));
    if (pTable)
    {
        InitRecvTable_1405A7AA0(pTable, pProps, count, arrayName);
    }
    else
    {
        pTable = nullptr;
    }
    ret.m_pDataTable = pTable;
    return ret;
}

} // namespace BeamDT
using namespace BeamDT;

// Initializes the DT_Beam RecvTable (class size 0xac0, 33 networked props including two 10-element arrays).
// @decomp va=0x1407e8f10 symbol=ClientClassInit_DT_Beam status=cleaned name=ClientClassInit<DT_Beam> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_Beam(void* p)
{
    volatile void* vp = p;
    (void)vp;
    g_RecvTable_14231BF30.classSize = 0xac0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TInt(), "m_nBeamType", 0, 0xa20, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt(), "m_nBeamFlags", 0, 0xa24, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt(), "m_nNumBeamEnts", 0, 0xa14, 0, 4, 0, 0, nullptr),
        MakeRecvPropArray3("m_hAttachEntity", 0x10, 0xa28, 10,
            MakeRecvPropInt("m_hAttachEntity[0]", 0xa28, 4, 0, Proxy_140744890)),
        MakeRecvPropArray3("m_nAttachIndex", 0xf, 0xa50, 10,
            MakeRecvPropInt("m_nAttachIndex[0]", 0xa50, 4, 0, nullptr)),
        RecvProp(RecvProp::TInt2(), "m_nHaloIndex", 0, 0xa1c, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_fHaloScale", 1, 0xa84, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_fWidth", 1, 0xa78, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_fEndWidth", 1, 0xa7c, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_fFadeLength", 1, 0xa80, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_fAmplitude", 1, 0xa88, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_fStartFrame", 1, 0xa8c, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_fSpeed", 1, 0xa90, 0, 4, 0, 0, Proxy_1407E8DE0),
        RecvProp(RecvProp::TVecFlt2(), "m_flFrameRate", 1, 0xa00, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt2(), "m_flHDRColorScale", 1, 0xa04, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_clrRender", 0, 0x50, 0, 4, 0, 0, Proxy_1405A7E20),
        RecvProp(RecvProp::TInt3(), "m_clrRenderFriendly", 0, 0xa08, 0, 4, 0, 0, Proxy_1405A7E20),
        RecvProp(RecvProp::TInt2(), "m_nRenderFX", 0, 0x441, 0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt2(), "m_nRenderMode", 0, 0x451, 0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::TVecFlt2(), "m_flFrame", 1, 0xa94, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_nClipStyle", 0, 0xa98, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt3(), "m_vecEndPos", 2, 0xa9c, 0, 0xc, 0, 0, nullptr),
        RecvProp(RecvProp::TInt3(), "m_iTeamNum", 0, 0x3f0, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_nModelIndex", 0, 0x60, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt2(), "m_visibilityFlags", 0, 0x3e8, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_hOwnerEntity", 0, 0x43c, 0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::TVecFlt3(), "m_localOrigin", 2, 0x4, 0, 0xc, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt2(), "moveparent", 0, 0x1c, 0, 4, 0, 0x10, Proxy_140744890),
        RecvProp(RecvProp::TInt2(), "m_parentAttachmentType", 0, 0x20, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt2(), "m_parentAttachmentIndex", 0, 0x7f0, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_parentAttachmentHitbox", 0, 0x7f4, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt2(), "m_parentAttachmentModel", 0, 0x7f8, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TDataTable(), "beampredictable_id", 0xa, 0, 0, 0, &g_RecvTable_142316230, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14231BF30, &props[1], 0x21, "DT_Beam");
    return 1;
}
