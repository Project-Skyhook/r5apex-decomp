// @decomp-flags /GA
// Client RecvTable initialization for DT_ParticleSystem.
#include "tier0/memalloc.h"
#include <string.h>
#include <new>
#include <assert.h>

namespace Recv_DT_ParticleSystem {

extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}

struct RecvTable {
    u8 reserved[0x4bc];
    s32 classSize;
    u8 reserved4c0[0x20];
};
static_assert(sizeof(RecvTable) == 0x4e0, "Receive table size");

struct RecvProp;
using RecvVarProxyFn = void (*)();

extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();

extern "C" RecvTable g_RecvTable_141F1E5D0;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero() {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp() { InitZero(); }

    // prop[0]: +5c, +58, +08, +0c(Q), +28, +00(Q), +14, +48
    struct TableSentinel {};
    FORCEINLINE RecvProp(TableSentinel, const char* name) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    // prop[1,9]: +5c, +28, +58, +08, +0c, +04, +00, +14, +48
    struct PlainFloat {};
    FORCEINLINE RecvProp(PlainFloat, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[2..8,10,12,13,15,16,26]: +5c, +28, +58, +04(Q), +0c(Q), +00, +14, +48
    struct PlainInt {};
    FORCEINLINE RecvProp(PlainInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[11]: +5c, +58, +04(Q), +28, +48, +0c(Q), +00, +14
    struct ActiveBool {};
    FORCEINLINE RecvProp(ActiveBool, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
    }

    // prop[14]: +5c, +28, +58, +48, +08, +0c, +04, +00, +14
    struct TimeFloat {};
    FORCEINLINE RecvProp(TimeFloat, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
    }

    // prop[17]: +5c, +58, +04(Q), +28, +0c(Q), +00, +14, +48
    struct LateNameBool {};
    FORCEINLINE RecvProp(LateNameBool, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[22..25]: +5c, +58, +04(Q), +0c(Q), +28, +00, +14, +48
    struct LatePlainInt {};
    FORCEINLINE RecvProp(LatePlainInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct IntegerElement {};
    FORCEINLINE RecvProp(IntegerElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    template<s32 count>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 flags, s32 nameLen, s32 stride, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp copy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        struct ArrayStorage { RecvProp props[count]; static void* operator new(size_t bytes) { return MemAlloc(bytes); } };
        static_assert(count == 5, "Control point count");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp() }};
        RecvProp* arr = allocation.storage->props;
        char* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i) {
            arr[i] = copy;
            if (stride == 12) {
                if (arr[i].m_nBits & 0x10) arr[i].m_Offset = offset + static_cast<s32>(i) * 12;
                else arr[i].m_Offset = static_cast<s32>(i) * 12;
            } else {
                arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + (s32)i * stride) : (s32)i * stride;
            }
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        RecvTable* tbl = static_cast<RecvTable*>(MemAlloc(sizeof(RecvTable)));
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, count, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Receive array parent field");

} // namespace Recv_DT_ParticleSystem
using namespace Recv_DT_ParticleSystem;

static FORCEINLINE void SetClassSize(void**) { g_RecvTable_141F1E5D0.classSize = 0xac0; }

// @decomp va=0x140640d70 symbol=ClientClassInit_DT_ParticleSystem status=cleaned
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_ParticleSystem(void* instance) {
    auto entry = instance;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel(), "should_never_see_this"),
        RecvProp(RecvProp::PlainFloat(), 2, 0x4, 0, 12, 0x10, "m_localOrigin", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0x40, 0, 4, 0x10, "m_fEffects", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0x43c, 0, 4, 0, "m_hOwnerEntity", Proxy_140744890),
        RecvProp(RecvProp::PlainInt(), 0, 0x1c, 0, 4, 0x10, "moveparent", Proxy_140744890),
        RecvProp(RecvProp::PlainInt(), 0, 0x20, 0, 4, 0x10, "m_parentAttachmentType", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0x7f0, 0, 4, 0, "m_parentAttachmentIndex", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0x7f4, 0, 4, 0, "m_parentAttachmentHitbox", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0x7f8, 0, 4, 0, "m_parentAttachmentModel", nullptr),
        RecvProp(RecvProp::PlainFloat(), 2, 0x428, 0, 12, 2, "m_localAngles", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0xa00, 0, 4, 0, "m_iEffectIndex", nullptr),
        RecvProp(RecvProp::ActiveBool(), 0, 0xa09, 0, 1, 0, "m_bActive", Proxy_1405A7E00),
        RecvProp(RecvProp::PlainInt(), 0, 0xa0b, 0, 1, 0, "m_bForceRenderAlways", Proxy_1405A7E00),
        RecvProp(RecvProp::PlainInt(), 0, 0xa04, 0, 4, 0, "m_nStopType", nullptr),
        RecvProp(RecvProp::TimeFloat(), 9, 0xa0c, 0, 4, 8, "m_flStartTime", Proxy_1405A7B90),
        RecvProp(RecvProp::PlainInt(), 0, 0xa15, 0, 1, 0, "m_bInSkybox", Proxy_1405A7E00),
        RecvProp(RecvProp::PlainInt(), 0, 0xa16, 0, 1, 0, "m_killForReplay", Proxy_1405A7E00),
        RecvProp(RecvProp::LateNameBool(), 0, 0xa17, 0, 1, 0, "m_killIfOverLimit", Proxy_1405A7E00),
        RecvProp::MakeArr<5>("m_vServerControlPoints", 0xa1c, 0, sizeof("m_vServerControlPoints"), 12, RecvProp(RecvProp::NumericElement(), 2, 0xa1c, 0, 12, 0, "m_vServerControlPoints[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<5>("m_hControlPointEnts", 0xa58, 0, sizeof("m_hControlPointEnts"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0xa58, 0, 4, 0, 0, "m_hControlPointEnts[0]", Proxy_140744890, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<5>("m_controlPointAttachTypes", 0xa6c, 0, sizeof("m_controlPointAttachTypes"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0xa6c, 0, 4, 0, 0, "m_controlPointAttachTypes[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<5>("m_vServerControlPointColorIds", 0xa94, 0, sizeof("m_vServerControlPointColorIds"), 1, RecvProp(RecvProp::IntegerElement(), 0, 0xa94, 0, 1, 0, 0, "m_vServerControlPointColorIds[0]", Proxy_1405A7E00, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa9c, 0, 4, 0, "m_parentAttachType", nullptr),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa84, 0, 4, 0, "m_controlPoint1AttachmentIndex", nullptr),
        RecvProp(RecvProp::LatePlainInt(), 0, 0x3f0, 0, 4, 0, "m_iTeamNum", nullptr),
        RecvProp(RecvProp::LatePlainInt(), 0, 0x3e8, 0, 4, 0, "m_visibilityFlags", nullptr),
        RecvProp(RecvProp::PlainInt(), 7, 0x9e8, 0, 8, 0, "m_realmsBitMask", nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1E5D0, props + 1, 26, "DT_ParticleSystem");
    return 1;
}
