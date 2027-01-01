// @decomp-flags /GA
#include "tier0/memalloc.h"
#include <assert.h>
#include <stddef.h>
#include <new>
#include <string.h>
#include <intrin.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
namespace Recv_DT_BaseEntity
{
extern "C" const char* g_ElemNames_141315840[];

static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    // Normal startup excludes recursive or concurrent fatal allocation handling.
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}

struct RecvTable { u8 pad[0x4bc]; s32 m_nClassSize; u8 pad2[0x20]; };
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, struct RecvProp*, s32, const char*);

extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A150();
extern "C" void Proxy_14060A170();
extern "C" void Proxy_14060A180();
extern "C" void Proxy_14060A2A0();
extern "C" void Proxy_14060A300();
extern "C" void Proxy_14060A350();
extern "C" void Proxy_140744890();
extern "C" RecvTable Recv_141F22920;
extern "C" RecvTable Recv_1422C0010;
extern "C" RecvTable Recv_14231EE70;
extern "C" RecvTable Recv_141F303B0;
static_assert(offsetof(RecvTable, m_nClassSize) == 0x4bc, "Receive table class size");

struct RecvProp
{
    s32 m_RecvType;
    s32 m_Offset;
    s32 m_nFlags;
    s32 m_nSize;
    s32 m_nExtra10;
    s32 m_nBits;
    s32 m_nStringBufSize;
    s32 m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvProp* m_pArrayProp;
    RecvVarProxyFn m_ProxyFn;
    RecvVarProxyFn m_DataTableProxyFn;
    s32 m_ElementStride;
    s32 m_nElements;
    const char* m_pParentArrayName;

    FORCEINLINE RecvProp() {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    struct Sentinel {};
    FORCEINLINE RecvProp(Sentinel, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct Integer {};
    FORCEINLINE RecvProp(Integer, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct Scalar {};
    FORCEINLINE RecvProp(Scalar, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct MotionValue {};
    FORCEINLINE RecvProp(MotionValue, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct PackedInteger {};
    FORCEINLINE RecvProp(PackedInteger, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
    }
    struct IndexField {};
    FORCEINLINE RecvProp(IndexField, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_Offset = offset;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct EntityName {};
    FORCEINLINE RecvProp(EntityName, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = strbuf;
    }
    struct PromptText {};
    FORCEINLINE RecvProp(PromptText, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = strbuf;
        m_ProxyFn = proxy;
    }
    struct MoveType {};
    FORCEINLINE RecvProp(MoveType, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
    }
    struct CollisionData {};
    FORCEINLINE RecvProp(CollisionData, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_pVarName = name;
        m_nBits = bits;
        m_pDataTable = table;
        m_DataTableProxyFn = dtProxy;
    }
    struct PredictionData {};
    FORCEINLINE RecvProp(PredictionData, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_pVarName = name;
        m_pDataTable = table;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }
    struct Priority {};
    FORCEINLINE RecvProp(Priority, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct FlagField {};
    FORCEINLINE RecvProp(FlagField, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct HighlightData {};
    FORCEINLINE RecvProp(HighlightData, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, RecvVarProxyFn proxy, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct SpottingElement {};
    FORCEINLINE RecvProp(SpottingElement, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 /*arrStride*/, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { memset(this, 0, sizeof(*this)); m_nSize = size; m_nExtra10 = extra10; m_pVarName = name; m_Offset = offset; m_nFlags = flags; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; m_nElements = nelem; m_ElementStride = stride; }
    template <int N, int Stride>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 nameLen, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp tmp = elemProp;
        RecvProp p;
        p.m_nElements = 1; p.m_ElementStride = -1;
        p.m_pVarName = name; p.m_Offset = offset; p.m_RecvType = 10; p.m_DataTableProxyFn = dtProxy; p.m_nFlags = 0;
        struct ArrayStorage { RecvProp props[N]; static void* operator new(size_t bytes) { return MemAlloc(bytes); } };
        static_assert(N == 4, "Spotting array size");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp(), RecvProp(), RecvProp() }};
        RecvProp* arr = allocation.storage->props;
        char* nameCopy = (char*)MemAlloc(nameLen);
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < N; ++i) {
            arr[i] = tmp;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = offset + static_cast<s32>(i) * Stride;
            else
                arr[i].m_Offset = static_cast<s32>(i) * Stride;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayName = nameCopy;
        }
        RecvTable* tbl = static_cast<RecvTable*>(MemAlloc(sizeof(RecvTable)));
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, N, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
} // namespace Recv_DT_BaseEntity
using namespace Recv_DT_BaseEntity;

static_assert(sizeof(RecvProp) == 0x68, "Receive property layout");
static FORCEINLINE void SetClassSize(void**)
{
    Recv_141F303B0.m_nClassSize = 0xa00;
}

// @decomp va=0x140612f30 symbol=ClientClassInit_DT_BaseEntity_140612F30 status=cleaned name=ClientClassInit<DT_BaseEntity> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_BaseEntity_140612F30(void* self)
{
    auto entry = self;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp(RecvProp::Sentinel(), "should_never_see_this", 0, 0, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_cellX", 0, 0x48, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_cellY", 0, 0x4c, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_cellZ", 0, 0x50, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_localOrigin", 2, 0x54, 0, 0xc, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::MotionValue(), "m_localAngles", 2, 0x428, 0, 0xc, 0, 1, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_nModelIndex", 0, 0x60, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_fEffects", 0, 0x40, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::PackedInteger(), "m_nRenderMode", 0, 0x451, 0, 1, 0, 0, 0, Proxy_14060A350, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_nRenderFX", 0, 0x441, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::PackedInteger(), "m_clrRender", 0, 0x50, 0, 4, 0, 0, 0, Proxy_14060A300, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_clIntensity", 0, 0x54, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_bRenderWithViewModels", 0, 0x440, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_iTeamNum", 0, 0x3f0, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_teamMemberIndex", 0, 0x3f4, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_squadID", 0, 0x3f8, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_grade", 0, 0x3fc, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::IndexField(), "m_ignorePredictedTriggerFlags", 0, 0x400, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_passThroughFlags", 0, 0x404, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_passThroughThickness", 0, 0x408, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_passThroughDirection", 1, 0x40c, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_CollisionGroup", 0, 0x4d8, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_contents", 0, 0x4dc, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_collideWithOwner", 0, 0x4e0, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_hOwnerEntity", 0, 0x43c, 0, 4, 0, 0, 0, Proxy_140744890, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_dissolveEffectEntityHandle", 0, 0x8b8, 0, 4, 0, 0, 0, Proxy_140744890, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "moveparent", 0, 0x1c, 0, 4, 0, 0x10, 0, Proxy_140744890, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_parentAttachmentIndex", 0, 0x7f0, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_parentAttachmentModel", 0, 0x7f8, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_attachmentLerpStartTime", 9, 0x7cc, 0, 4, 0, 8, 0, Proxy_1405A7B90, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_attachmentLerpEndTime", 9, 0x7d0, 0, 4, 0, 8, 0, Proxy_1405A7B90, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_attachmentLerpStartOrigin", 2, 0x7d4, 0, 0xc, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_attachmentLerpStartAngles", 2, 0x7e0, 0, 0xc, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::EntityName(), "m_iName", 4, 0x521, 0, 0, 0, 0, 0x104, Proxy_1405A7E30, nullptr, nullptr),
        RecvProp(RecvProp::PackedInteger(), "m_scriptNameIndex", 0, 0x628, 0, 4, 0, 0, 0, Proxy_14060A180, nullptr, nullptr),
        RecvProp(RecvProp::IndexField(), "m_instanceNameIndex", 0, 0x62c, 0, 4, 0, 0, 0, Proxy_14060A2A0, nullptr, nullptr),
        RecvProp(RecvProp::PromptText(), "m_holdUsePrompt", 4, 0x6b0, 0, 0, 0, 0, 8, Proxy_1405A7E90, nullptr, nullptr),
        RecvProp(RecvProp::PromptText(), "m_pressUsePrompt", 4, 0x6b8, 0, 0, 0, 0, 8, Proxy_1405A7E90, nullptr, nullptr),
        RecvProp(RecvProp::PromptText(), "m_iSignifierName", 4, 0x518, 0, 0, 0, 0, 8, Proxy_1405A7E90, nullptr, nullptr),
        RecvProp(RecvProp::MoveType(), "movetype", 0, 0, 0, 0xffffffff, 0, 0, 0, Proxy_14060A150, nullptr, nullptr),
        RecvProp(RecvProp::MoveType(), "movecollide", 0, 0, 0, 0xffffffff, 0, 0, 0, Proxy_14060A170, nullptr, nullptr),
        RecvProp(RecvProp::CollisionData(), "m_Collision", 0xa, 0x458, 0, 0, 0, 0, 0, nullptr, &Recv_14231EE70, Proxy_1405A8010),
        RecvProp(RecvProp::PredictionData(), "predictable_id", 0xa, 0, 0, 0, 0, 0, 0, nullptr, &Recv_1422C0010, Proxy_1405A8010),
        RecvProp(RecvProp::Scalar(), "m_fadeDist", 1, 0x804, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_visibilityFlags", 0, 0x3e8, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_bossPlayer", 0, 0x124, 0, 4, 0, 0, 0, Proxy_140744890, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_usableType", 0, 0x44, 0, 4, 0, 0x10, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Priority(), "m_usablePriority", 0, 0x8c8, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_usableDistanceOverride", 1, 0x8cc, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_usableFOV", 1, 0x8d0, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Scalar(), "m_usePromptSize", 1, 0x8d4, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp::MakeArr<4, 8>("m_spottedByTeams",0x8e8, sizeof("m_spottedByTeams"), RecvProp(RecvProp::SpottingElement(), "m_spottedByTeams[0]", 7, 0x8e8, 0, 8, 0, 0, 0, 1, -1, 0, nullptr, nullptr, nullptr, nullptr), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::FlagField(), "m_phaseShiftFlags", 0, 0x750, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_baseTakeDamage", 0, 0x754, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_invulnerableToDamageCount", 0, 0x758, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_shieldHealth", 0, 0x170, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_shieldHealthMax", 0, 0x174, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_firstChildEntityLink", 0, 0x9e0, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_firstParentEntityLink", 0, 0x9e4, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::HighlightData(), "HighlightSettings", 0xa, 0, 0, 0, 0, 0, 0, nullptr, &Recv_141F22920, Proxy_1405A8010),
        RecvProp(RecvProp::FlagField(), "m_bIsSoundCodeControllerValueSet", 0, 0x38c, 0, 1, 0, 0, 0, Proxy_1405A7E00, nullptr, nullptr),
        RecvProp(RecvProp::MotionValue(), "m_flSoundCodeControllerValue", 1, 0x390, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::FlagField(), "m_networkedFlags", 0, 0x394, 0, 4, 0, 0, 0, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::Integer(), "m_realmsBitMask", 7, 0x9e8, 0, 8, 0, 0, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&Recv_141F303B0, &props[1], 63, "DT_BaseEntity");
    return 1;
}
