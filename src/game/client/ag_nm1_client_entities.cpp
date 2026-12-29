// Client entity helpers (table element lookup and pending mask flush).
#include "tier0/platform.h"
#include <intrin.h>

namespace AgNm1Client
{
struct Sub80Vtbl
{
    void* m_pad00[0x58 / 8];
    void* (*GetData)(void* self);
};

struct Sub80
{
    Sub80Vtbl* vtbl;
};

struct CacheHeader
{
    u8 m_pad00[0xB4];
    s32 m_nTableOffA; // +0xB4
};

struct CacheObj
{
    u8 m_pad00[0x08];
    CacheHeader* m_pHdr; // +0x08
};

struct LazyEnt
{
    u8 m_pad00[0x10];
    Sub80 m_sub;        // +0x10
    u8 m_pad18[0x10C8];
    CacheObj* m_pCache; // +0x10E0
};

struct TableElem2C
{
    s32 m_nKey;
    s32 m_nVal;
    u8 m_pad[0x24];
};
} // namespace AgNm1Client

extern "C" void LazyEnt_InitCache_1407CA870(AgNm1Client::LazyEnt* self);

extern "C" u64 g_u71C_164713298;
extern "C" u8 g_b71C_164714892;
extern "C" u32 g_n71CMaskA_164713270;
extern "C" u32 g_n71CMaskB_164713274;
extern "C" u32 g_n71CSize_164714898;
extern "C" u8 g_Buf71C_164713340[];
extern "C" void (*g_p71CFlush_14D410A60)();
extern "C" void Func71C_Pre_14071CBA0();
extern "C" void Func71C_Bit_14071E460(u8 bit);
extern "C" void Func71C_Zero_14045BF20(u32 size, s32 val, u64 off);
extern "C" void Func71C_Flush_1407A1E20(void* buf);

// @decomp va=0x1405fa1c0 symbol=LazyEnt_GetTableVal_1405FA1C0 status=cleaned name=sub_1405fa1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 LazyEnt_GetTableVal_1405FA1C0(AgNm1Client::LazyEnt* self, s32 idx)
{
    if (idx != -1)
    {
        if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
            LazyEnt_InitCache_1407CA870(self);
        if (idx >= 0)
        {
            u8* hdr = reinterpret_cast<u8*>(self->m_pCache->m_pHdr);
            u8* tbl = hdr + self->m_pCache->m_pHdr->m_nTableOffA;
            if (idx < *reinterpret_cast<s32*>(tbl + 4))
            {
                s64 elemOff = static_cast<s64>(idx) * sizeof(AgNm1Client::TableElem2C);
                return *reinterpret_cast<s32*>(
                    reinterpret_cast<u8*>(elemOff + *reinterpret_cast<s32*>(tbl + 8)) +
                    reinterpret_cast<uintptr_t>(tbl) + 4);
            }
        }
    }
    return 0;
}

// @decomp va=0x14071cc60 symbol=Sys71C_Flush_14071CC60 status=cleaned name=sub_14071cc60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Sys71C_Flush_14071CC60()
{
    g_u71C_164713298 = 0;
    Func71C_Pre_14071CBA0();
    if (g_b71C_164714892)
    {
        u32 mask = g_n71CMaskB_164713274 & ~g_n71CMaskA_164713270;
        unsigned long lo, hi;
        _BitScanForward(&lo, mask);
        _BitScanReverse(&hi, mask);
        for (u32 i = lo; i != hi + 1; ++i)
            Func71C_Bit_14071E460(static_cast<u8>(i));
    }
    Func71C_Zero_14045BF20(g_n71CSize_164714898, 0, g_u71C_164713298);
    g_n71CSize_164714898 = 0x3000;
    Func71C_Flush_1407A1E20(g_Buf71C_164713340);
    g_p71CFlush_14D410A60();
    g_u71C_164713298 = 0xFFFFFFFFFFFFFFFFull;
}
