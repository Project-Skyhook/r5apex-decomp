#include "tier0/platform.h"
#include <intrin.h>

namespace W8MatSysSmallB
{

struct CmdBuf
{
    u64 reserved;
    u8* data;           // +0x08
    u32 writeOff;       // +0x10
    u32 readOff;        // +0x14
};

struct IVtblObj
{
    void** vtbl;
};

using PlayFn = void (*)(CmdBuf*);
extern "C" CmdBuf* Reserve_1403DE660(PlayFn fn, u32 bytes, u32 alignMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Flush_1403DF090();
extern "C" CmdBuf* (*g_pReserve_14c1df318)(PlayFn, u32, u32);
extern "C" void (*g_pCommit_14c1df328)(u32);

extern "C" void Play_1402a0370(CmdBuf*);
extern "C" void Play_14026aa50(CmdBuf*);
extern "C" void Exec_1403cc350();
extern "C" void Exec_1404081f0();
extern "C" void Exec_140408430();
extern "C" void Exec_1403d0634();
extern "C" void Exec_1403d05d4();
extern "C" void Exec_140405690();

extern "C" IVtblObj g_Mgr_14187aa40;
extern "C" void Call40ff90_14040ff90(void*, u32, void*, u32, u32, void*);
extern "C" void Call409a10_140409a10(void*, void*, u32);
extern "C" u8 g_Buf_141ab6b80[];
extern "C" u32 g_MaxSlot_141cfab80;
extern "C" u8 g_SlotArr_141ab6bdc[];
extern "C" u32 g_LastSlot_141ab6b78;
extern "C" u32 g_FmtMap_14130adc0[];
extern "C" void HwCfgInit_140416980(void*);
extern "C" IVtblObj* g_Slots_163fea100[0x20];
extern "C" IVtblObj* AllocSlot_14041a870(u64 idx);
extern "C" void LoadTex_14041d120(void*, int, u32, bool);
extern "C" void* g_Vtbl_141367230;
extern "C" void OpDelete_14117fcf0(void*, size_t);
extern "C" void ReadAsync_140439490(u64, u64, u64, u64, u64, u64, u32);
extern "C" void Call439680_140439680(u32, void*, void*);
extern "C" void CheckAsync_1404396f0(void*, void*, void*);
extern "C" u8 g_AsyncArr_167219200[];
extern "C" u8 g_AsyncState_16721923f[];
extern "C" u8 g_AsyncCS_16721d280[];
extern "C" void (*g_pEnterCS_141296960)(void*);
extern "C" void (*g_pLeaveCS_141296968)(void*);
extern "C" void* BuddyAlloc_14043c290(void*, u32);
extern "C" void* GetListHead_14043cf10(void*);
extern "C" u8 g_ListCS_167ed8508[];
extern "C" int PakStart_140441c60(u64, u64, u64, u64);
extern "C" bool PakWait_140441520(int, void*);
extern "C" void Call441ed0_140441ed0(u32);
extern "C" void Call4418a0_1404418a0(u32);
extern "C" void* AllocFnA_14046cd60();
extern "C" void* AllocFnB_14046cd70();
extern "C" void Free442170_140442170(void*);

struct QueuedCtx
{
    u8 pad00[0x100];
    void* inner100;     // +0x100
};

struct HwCfg
{
    u8 pad00[0x08];
    u32 flags08;        // +0x08
};

struct ListHdr
{
    u8 pad00[0x18];
    void* head18;       // +0x18
};

struct ListNode
{
    u8 pad00[0x10];
    void* next10;       // +0x10
};

struct BuddyHdr
{
    u8 pad00[0x14];
    u32 maxOrder14;     // +0x14
    u32 topBit18;       // +0x18
};

} // namespace W8MatSysSmallB
using namespace W8MatSysSmallB;

// --- Queued vfuncs & playbacks ---

// --- HardwareConfigDX11 & misc ---

// Computes the buddy-allocator order from size - 1 via BSR64, clamped to maxOrder14, and delegates to BuddyAlloc.
// @decomp va=0x14043c3a0 symbol=BuddyAllocWrap_14043c3a0 status=cleaned name=BuddyAllocator_AllocBySize subsys=rendering
extern "C" DECOMP_NOINLINE void* BuddyAllocWrap_14043c3a0(BuddyHdr* self, u64 size)
{
    unsigned long idx;
    u32 bits = _BitScanReverse64(&idx, size - 1) ? static_cast<u32>((idx + 1) & 0x3F) : 0u;
    int order = static_cast<int>(self->topBit18 - bits);
    if (order <= 0)
        return nullptr;
    u32 maxO = self->maxOrder14;
    return BuddyAlloc_14043c290(self, static_cast<u32>(order) <= maxO ? static_cast<u32>(order) : maxO);
}

