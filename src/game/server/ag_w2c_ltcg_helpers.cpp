// @decomp-ltcg
// Server LTCG IPRA helper functions (table cleanup and score comparison).

#include "tier0/platform.h"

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
