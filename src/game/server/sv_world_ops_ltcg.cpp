// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from sv_world_ops_ltcg.cpp ---
namespace ag_u0 {
// Server LTCG IPRA helper functions (table cleanup and score comparison).


namespace AgW2CLtcgHelpers
{

extern "C"
{
    extern u8 g_TableA_141725BC0;
    extern u8 g_TableB_141729030;
    extern void* g_pScriptVM_14D4EA680;
    void __ext_TableOp1_140C6FE00(void* a, void* b, s32 c);
    void __ext_TableOp2_140C6FC90(void* a, void* b, s32 c);
    float __ext_CalcScore_140CB1730(void* a, void* b, void* c, bool d);
}

static DECOMP_NOINLINE void TableOp1_140C6FE00(void*, void* tbl, s32 count)
{
    if (g_pScriptVM_14D4EA680)
        __ext_TableOp1_140C6FE00(tbl, g_pScriptVM_14D4EA680, count);
}

static DECOMP_NOINLINE void TableOp2_140C6FC90(void*, void* tbl, s32 count)
{
    if (g_pScriptVM_14D4EA680)
        __ext_TableOp2_140C6FC90(tbl, g_pScriptVM_14D4EA680, count);
}

static DECOMP_NOINLINE float CalcScore_140CB1730(void*, void* a, void* b, bool flag)
{
    return __ext_CalcScore_140CB1730(a, b, nullptr, flag);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_TableOp1_140C6FE00(void* ctx, void* tbl, s32 c)
{
    TableOp1_140C6FE00(ctx, tbl, c);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_TableOp2_140C6FC90(void* ctx, void* tbl, s32 c)
{
    TableOp2_140C6FC90(ctx, tbl, c);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE float __keep_CalcScore_140CB1730(void* s, void* a, void* b, bool f)
{
    return CalcScore_140CB1730(s, a, b, f);
}

// @decomp va=0x140e40050 symbol=ProcessTwoTables_140E40050 status=cleaned name=sub_140e40050 subsys=server_and_world
// Runs both script table cleanup passes over the two static tables.
extern "C" DECOMP_NOINLINE void ProcessTwoTables_140E40050(void* ctx)
{
    TableOp1_140C6FE00(ctx, &g_TableA_141725BC0, 0x36);
    TableOp2_140C6FC90(ctx, &g_TableA_141725BC0, 0x36);
    TableOp1_140C6FE00(ctx, &g_TableB_141729030, 0x52);
    TableOp2_140C6FC90(ctx, &g_TableB_141729030, 0x52);
}

// @decomp va=0x140cb18b0 symbol=CompareScores_140CB18B0 status=cleaned name=sub_140cb18b0 subsys=server_and_world
// Returns true when the alternate score meets or exceeds the primary score.
extern "C" DECOMP_NOINLINE bool CompareScores_140CB18B0(void* self, void* a, void* b)
{
    float s1 = CalcScore_140CB1730(self, a, b, true);
    float s0 = CalcScore_140CB1730(self, a, b, false);
    return s0 >= s1;
}

} // namespace AgW2CLtcgHelpers
} // namespace ag_u0

// --- Merged from sv_world_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Server and world LTCG linked-list unlink and script object call twins.

namespace AgW2iSrvTwinsLtcg
{

struct RendRec64
{
    u8 data[64];
};

struct RendBlk64
{
    RendBlk64* next;
    ptrdiff_t count;
    RendRec64 recs[1];
};

struct RendIter64
{
    RendBlk64* block;
    ptrdiff_t index;
};

struct RendNode
{
    u8 pad00[0x08];
    RendNode* next; // +0x08
    RendNode* prev; // +0x10
};

struct RendList
{
    u8 pad00[0x18];
    RendNode* head; // +0x18
    RendNode* tail; // +0x20
    u8 pad28[0x08];
    s64 count;      // +0x30
    u8 pad38[0x08];
    RendIter64 it;  // +0x40
};

struct CSQObject
{
    u32 m_nType;
    s32 m_nPad04;
    union
    {
        s64 m_nRaw64;
        s32 m_nInt;
        float m_flFloat;
        u64 m_uRaw;
    };
};
static_assert(sizeof(CSQObject) == 0x10, "CSQObject size");

struct CSQSharedState
{
    u8 pad0[0x4428];
    void* m_pErrorHandler;
    u8 pad4430[0x08];
    s32 m_nErrorFlag;
};

struct CSQVM
{
    u8 pad0[0x58];
    CSQObject* m_pArgs;
    CSQSharedState* m_pState;
};

static volatile u64 g_ltcgSink;

extern "C" {
    extern RendList g_RendList_165c559c0; // head at +0x18 (0x165c559d8), it at +0x40 (0x165c55a00)
    extern u8 g_SQType_1423a29d0;         // 0x1423a29d0
    void __fastcall sub_140d0b950(void* obj, s32 idx);
    void __fastcall sq_error_cb_141055b50(void* handler, CSQVM* vm);
}

static DECOMP_NOINLINE bool IsAfter64_1402a0980(void*, const RendRec64* r, const RendIter64& it)
{
    RendBlk64* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count)
        return false;
    const RendRec64* first = b->recs;
    if (r >= first && r < first + b->count)
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    for (b = b->next; b; b = b->next)
    {
        const RendRec64* bf = b->recs;
        if (r >= bf && r < bf + b->count)
            return true;
    }
    return false;
}

static DECOMP_NOINLINE void* sub_141056980(CSQVM* /*vm*/, CSQObject* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_ltcgSink) < 1)
            g_ltcgSink = g_ltcgSink + 1;
        return nullptr;
    }
    if ((val->m_nType & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->m_uRaw);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

extern "C" __declspec(dllexport) void* __keep_ag_w2i_sq(CSQVM* vm, CSQObject* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQ_GetInt(const CSQObject* arg)
{
    return (arg->m_nType == 0x05000002u) ? arg->m_nInt : static_cast<s32>(arg->m_flFloat);
}

static FORCEINLINE s32 SQ_Finish0(CSQVM* vm)
{
    CSQSharedState* st = vm->m_pState;
    if (st->m_nErrorFlag == 0)
        return 0;
    sq_error_cb_141055b50(st->m_pErrorHandler, vm);
    return -1;
}

} // namespace AgW2iSrvTwinsLtcg

using namespace AgW2iSrvTwinsLtcg;

extern "C" {

// @decomp va=0x140d87d00 size=123 status=cleaned symbol=RendList_Unlink_140D87D00
DECOMP_NOINLINE void RendList_Unlink_140D87D00(void*, RendNode* node)
{
    if (!node || IsAfter64_1402a0980(&g_RendList_165c559c0, reinterpret_cast<RendRec64*>(node), g_RendList_165c559c0.it))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        g_RendList_165c559c0.head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        g_RendList_165c559c0.tail = node->next;
    node->prev = node;
    node->next = node;
    --g_RendList_165c559c0.count;
}

// @decomp va=0x140d125f0 size=118 status=cleaned symbol=SQ_CallObjInt_140D125F0
DECOMP_NOINLINE s32 SQ_CallObjInt_140D125F0(CSQVM* vm)
{
    CSQObject* base = vm->m_pArgs;
    s32 idx = SQ_GetInt(&base[2]);
    CSQObject arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_1423a29d0);
    sub_140d0b950(obj, idx);
    return SQ_Finish0(vm);
}

} // extern "C"
} // namespace ag_u1
