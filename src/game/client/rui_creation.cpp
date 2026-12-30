#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RuiArgDesc {
    u8 type;      // 0x00
    u8 pad_01;
    u16 offset;   // 0x02
    u32 pad_04;
};

struct RuiArgTable {
    u16 first;    // 0x00
    u16 count;    // 0x02
};

struct RuiAsset {
    u8 pad_00[0x30];
    RuiArgTable* pArgTable; // 0x30
    RuiArgDesc* pArgs;      // 0x38
    u8 pad_40[0x04];
    u16 nInstanceSize;      // 0x44
};

struct RuiInstanceHeader {
    RuiAsset* pAsset;       // 0x00
    u8 pad_08[0x50];
    void* pOwner;           // 0x58
};

struct RuiSlot {
    u32 handle;             // 0x00
    u16 sortKey;             // 0x04
    u8 type;                // 0x06
    u8 pad_07;
    RuiInstanceHeader* pInst; // 0x08
    u64 unk_10;             // 0x10
    u8 unk_18;              // 0x18
    u8 active;              // 0x19
    u8 type2;               // 0x1A
    u8 pad_1B;
    u32 unk_1C;             // 0x1C
    u32 ownerIndex;             // 0x20
    u32 flags;             // 0x24
};

struct RuiCmdBuf {
    u8 pad_00[0x18];
    u8* pChunk;             // 0x18
};

struct RuiIterCtx {
    RuiInstanceHeader* pInst;
    u32 offset;
    u16 field_c;
    u16 field_e;
};

struct MemAllocObj {
    void* (*Alloc)(void* self, u64 size, u32 align);
};

struct RuiOwnerEntry {
    u8 pad_00[0x04];
    u16 nCount;
    u8 pad_06[0x2A];
    u8 data[0x70];
};

struct RuiGlobals {
    RuiSlot slots[0x1A680 / sizeof(RuiSlot)];
    RuiOwnerEntry owners[256];
};

}

extern "C"
{
    void* Arena_Alloc_140437FB0(RuiCmdBuf* pBuf, u32 size);
    void Rui_RegisterSlot_14071C470(u32 idx);
    void Rui_VisitStringArray_14071C6D0(RuiIterCtx* ctx, u16 count, void (*cb)(const char**));
    void StringPool_InternInPlace_140720E50(const char**);
    const char* InternRuiString_1407A1BF0(void* pTable, const char* pszStr);
    u8* Rui_MarkDirty(u8*);
    void DevWarning_8ddb70(const char* pszFmt, ...);

    extern MemAllocObj g_Pool_14171C180;
    extern RuiInstanceHeader* (*g_InitRuiInstance_14D410A00)(RuiAsset* pAsset, void* pMem);
    extern RuiGlobals g_Panels_1646E4680;
    extern u32 g_RuiFreeHead_1647132E0;
    extern u32 g_RuiFreeTail_1647132E4;
    extern u32 g_RuiStride_1647132E8;
    extern u32 g_RuiCapacity_1647132EC;
    extern u8* g_RuiHandles_1647132F0;
    extern u32 g_RuiAllocated_1647132F8;
    extern RuiCmdBuf g_RuiCommands_164713320;
    extern RuiCmdBuf g_RuiPanelCommands_164713340;
    extern u8 g_RuiStringPool_1647148A8[];
}

// @decomp va=0x140720fc0 symbol=CreateRui_140720FC0 status=cleaned name=Rui_CreateClientScriptInstance subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 CreateRui_140720FC0(
    RuiAsset* pAsset,
    u8 type,
    u16 sortKey,
    u32 ownerIdx,
    u32 flags)
{
    u32 maxCount = g_RuiCapacity_1647132EC;
    unsigned long bitIdx;
    u32 bits = _BitScanReverse(&bitIdx, maxCount - 1) ? (bitIdx + 1) : 0;
    u32 mask = (1u << (bits + 1)) - 1u;
    u32 head = g_RuiFreeHead_1647132E0;
    u32 handle;
    if (head == maxCount) {
    alloc_failed:
        DevWarning_8ddb70("Couldn't allocate a client RUI instance; %u already exist.", 0xA90);
        return 0xFFFFFFFFu;
    }

    u32 raw = *reinterpret_cast<u32*>(g_RuiHandles_1647132F0 + g_RuiStride_1647132E8 * head);
    handle = ((~mask) & raw) | head;
    u32 nextHead = raw & mask;
    g_RuiFreeHead_1647132E0 = nextHead;
    if (nextHead == maxCount) {
        g_RuiFreeTail_1647132E4 = maxCount;
    }
    ++g_RuiAllocated_1647132F8;
    if (handle == 0xFFFFFFFFu) {
        goto alloc_failed;
    }

    // Initialize the slot and intern strings from the default arguments.
    u32 idx = handle & 0xFFFu;
    RuiSlot* pSlot = &g_Panels_1646E4680.slots[idx];
    pSlot->handle = handle;
    pSlot->type = type;
    pSlot->sortKey = sortKey - 0x8000;
    pSlot->pad_07 = 0;

    void* pMem = g_Pool_14171C180.Alloc(&g_Pool_14171C180, static_cast<u64>(pAsset->nInstanceSize) + 0x60, 0x10);
    RuiInstanceHeader* pInst = g_InitRuiInstance_14D410A00(pAsset, pMem);
    RuiAsset* pLoadedAsset = pInst->pAsset;
    RuiArgTable* pTable = pLoadedAsset->pArgTable;

    for (u32 i = 0; i < pTable->count; ++i) {
        RuiArgDesc* pArg = &pLoadedAsset->pArgs[pTable->first + i];
        u8 argType = pArg->type;
        if (static_cast<u8>(argType - 1) <= 1 || static_cast<u8>(argType - 0xC) <= 1) {
            const char** pStr = reinterpret_cast<const char**>(reinterpret_cast<u8*>(pInst) + pArg->offset + 0x60);
            const char* s = *pStr;
            const char* res;
            if (*s == '\0') {
                res = "";
            } else {
                const char* found = InternRuiString_1407A1BF0(g_RuiStringPool_1647148A8, s);
                res = found ? found : "!!! OUT OF STRING MEM !!!";
            }
            *pStr = res;
        } else if (argType == 0xF) {
            const u32 offset = pArg->offset;
            u16* pPair = reinterpret_cast<u16*>(reinterpret_cast<u8*>(pInst) + 0x60 + offset);
            RuiIterCtx ctx;
            ctx.pInst = pInst;
            ctx.field_e = 0;
            const u16 count = pPair[1];
            ctx.offset = offset + 4u;
            ctx.field_c = pPair[0];
            Rui_VisitStringArray_14071C6D0(&ctx, count, StringPool_InternInPlace_140720E50);
        }
    }

    pSlot->unk_10 = 0;
    pSlot->flags = flags;
    pSlot->pInst = pInst;
    pSlot->unk_18 = 0;
    pSlot->active = 1;
    pSlot->type2 = type;
    pSlot->pad_1B = 0;
    pSlot->ownerIndex = ownerIdx;
    pSlot->unk_1C = 0xFFFFFFFFu;

    Rui_RegisterSlot_14071C470(idx);

    if (((1u << type) & 0x13u) != 0) {
        pInst->pOwner = nullptr;
    } else {
        u32 oi = ownerIdx & 0xffu;
        pInst->pOwner = g_Panels_1646E4680.owners[oi].data;
        ++g_Panels_1646E4680.owners[oi].nCount;
    }

    // Queue the new slot for its first update.
    RuiCmdBuf* pCmdBuf = (type < 2) ? &g_RuiPanelCommands_164713340 : &g_RuiCommands_164713320;
    u8* pCmd = static_cast<u8*>(Arena_Alloc_140437FB0(pCmdBuf, 0x10));
    *reinterpret_cast<u8* (**)(u8*)>(pCmd) = Rui_MarkDirty;
    u64 p = reinterpret_cast<u64>(pCmd) + 8;
    u32 pad = (0u - static_cast<u32>(p)) & 7u;
    *reinterpret_cast<RuiSlot**>(p + pad + 8) = pSlot;
    *reinterpret_cast<u32*>(pCmdBuf->pChunk + 0xC) += pad + 0x18;
    return handle;
}
