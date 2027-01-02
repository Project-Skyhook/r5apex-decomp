#include "tier0/platform.h"
#include <string.h>

namespace
{
struct NodeA
{
    u8 pad00[0x20];
    void* ptr;
    u32 val;
};

struct NodeB
{
    u8 pad00[0x38];
    void* ptr;
    u32 val;
};

struct BatchEntry
{
    u8 pad00[2];
    s8 idxA;
    s8 idxB;
    u32 endOffset;
    NodeA* a;
    NodeB* b0;
    NodeB* b1;
};
static_assert(sizeof(BatchEntry) == 32, "BatchEntry size");

struct PaletteMgr;
struct PaletteMgrVtbl
{
    void* pad[32];
    void (*GetPtrs)(PaletteMgr*, u8, void**, void**, void**, void**);
    u32 (*GetId)(PaletteMgr*, u8);
};
struct PaletteMgr { PaletteMgrVtbl* vtbl; };

extern "C"
{
    extern void* g_Slots_14C03F160[];
    extern void (*g_FnInit_14C119B50)(void*, u64);
    extern void (*g_FnBindSpecial_14C119B48)(void*, void*);
    extern void (*g_FnBindPalette_14C119B28)(void*, u32);
    extern void (*g_FnSetPtr_14C119B08)(void*, u32, void*);
    extern void (*g_FnSetVal_14C119B00)(void*, u32, u32);
    extern void (*g_FnFlush_14C119B78)(u16, u32, u32);

    extern u8 g_DefaultObj_1670F4EE0;
    extern u8 g_SpecialDst_1670F4D30;
    extern NodeB g_SpecialSrc_1670F58E0;
    extern u32 g_SpecialVal_14171A4B4;
    extern PaletteMgr* g_PaletteMgr_14D40B2F0;
    extern u8 g_PaletteTable_1670F3D80[];
    extern u32 g_PaletteVal_14171A4E0;
}
}

// @decomp va=0x1402fdb60 symbol=DispatchRenderBatches_1402FDB60 status=cleaned name=DispatchRenderBatches subsys=network
extern "C" DECOMP_NOINLINE void DispatchRenderBatches_1402FDB60(u16 slotIdx, const BatchEntry* entries, u32 start, u32 end)
{
    void** slotPtr = &g_Slots_14C03F160[slotIdx];
    g_FnInit_14C119B50(*slotPtr, 0x6243000001ull);

    u32 prevEnd;
    if (!start)
        prevEnd = 0;
    else
        prevEnd = entries[start - 1].endOffset;

    while (start != end)
    {
        void* ptr1 = &g_DefaultObj_1670F4EE0;
        const BatchEntry* first = &entries[start];
        void* ptr0 = &g_DefaultObj_1670F4EE0;
        void* ptr2 = &g_DefaultObj_1670F4EE0;
        void* p[4];
        memset(p, 0, sizeof(p));

        NodeA* curA = first->a;
        NodeB* curB0 = first->b0;
        NodeB* curB1 = first->b1;
        u32 curIdxA = static_cast<u32>(static_cast<s32>(first->idxA));
        u32 curIdxB = static_cast<u32>(static_cast<s32>(first->idxB));

        u32 val7 = 0xffffffffu;
        u32 val8 = 0xffffffffu;
        u32 val9 = 0xffffffffu;
        u32 val10 = 0xffffffffu;

        u32 i = start + 1;
        for (; i != end; ++i)
        {
            const BatchEntry* e = &entries[i];
            NodeA* ea = e->a;
            NodeB* eb0 = e->b0;
            NodeB* eb1 = e->b1;
            u32 eIdxA = static_cast<u32>(static_cast<s32>(e->idxA));
            u32 eIdxB = static_cast<u32>(static_cast<s32>(e->idxB));

            if (ea != curA && ea)
            {
                start = i;
        if (curA)
                    break;
                curA = ea;
            }
            if (eb0 != curB0 && eb0)
            {
                if (curB0 || curIdxB != 0xffffffffu)
                    break;
                curB0 = eb0;
            }
            if (eb1 != curB1 && eb1)
            {
                if (curB1 || curIdxB != 0xffffffffu)
                    break;
                curB1 = eb1;
            }
            if (eIdxA != curIdxA && eIdxA != 0xffffffffu)
            {
                if (curIdxA != 0xffffffffu)
                    break;
                curIdxA = eIdxA;
            }
            if (eIdxB != curIdxB && eIdxB != 0xffffffffu)
            {
                if (curIdxB != 0xffffffffu || curB0)
                    break;
                curIdxB = eIdxB;
            }
        }

        start = i;
        if (curA)
        {
            ptr0 = curA->ptr;
            val7 = curA->val;
        }

        if (curB0)
        {
            if (curB0 == &g_SpecialSrc_1670F58E0)
            {
                ptr1 = &g_SpecialDst_1670F4D30;
                g_FnBindSpecial_14C119B48(&g_SpecialDst_1670F4D30, &g_SpecialSrc_1670F58E0);
                val8 = g_SpecialVal_14171A4B4;
            }
            else
            {
                ptr1 = curB0->ptr;
                val8 = curB0->val;
                ptr2 = ptr1;
            }
        }

        if (curB1)
        {
            if (curB1 == &g_SpecialSrc_1670F58E0)
            {
                ptr2 = &g_SpecialDst_1670F4D30;
                g_FnBindSpecial_14C119B48(&g_SpecialDst_1670F4D30, &g_SpecialSrc_1670F58E0);
                val9 = g_SpecialVal_14171A4B4;
            }
            else
            {
                ptr2 = curB1->ptr;
                val9 = curB1->val;
            }
        }

        if (curIdxA <= 9)
        {
            g_PaletteMgr_14D40B2F0->vtbl->GetPtrs(g_PaletteMgr_14D40B2F0, static_cast<u8>(curIdxA), &p[0], &p[1], &p[2], &p[3]);
            val10 = g_PaletteMgr_14D40B2F0->vtbl->GetId(g_PaletteMgr_14D40B2F0, static_cast<u8>(curIdxA));
        }
        else
        {
            p[0] = &g_DefaultObj_1670F4EE0;
            p[1] = &g_DefaultObj_1670F4EE0;
            p[2] = &g_DefaultObj_1670F4EE0;
            p[3] = &g_DefaultObj_1670F4EE0;
        }

        if (curIdxB <= 9)
        {
            ptr1 = &g_PaletteTable_1670F3D80[376ll * static_cast<s32>(curIdxB)];
            g_FnBindPalette_14C119B28(ptr1, curIdxB);
            val8 = g_PaletteVal_14171A4E0;
        }

        g_FnSetPtr_14C119B08(*slotPtr, 0, ptr0);
        g_FnSetPtr_14C119B08(*slotPtr, 1, ptr1);
        g_FnSetPtr_14C119B08(*slotPtr, 2, ptr2);
        g_FnSetPtr_14C119B08(*slotPtr, 3, p[0]);
        g_FnSetPtr_14C119B08(*slotPtr, 4, p[1]);
        g_FnSetPtr_14C119B08(*slotPtr, 5, p[2]);
        g_FnSetPtr_14C119B08(*slotPtr, 6, p[3]);
        g_FnSetVal_14C119B00(*slotPtr, 7, val7);
        g_FnSetVal_14C119B00(*slotPtr, 8, val8);
        g_FnSetVal_14C119B00(*slotPtr, 9, val9);
        g_FnSetVal_14C119B00(*slotPtr, 10, val10);

        u32 nextEnd = entries[start - 1].endOffset;
        g_FnFlush_14C119B78(slotIdx, prevEnd, nextEnd);
        prevEnd = nextEnd;
    }
}
