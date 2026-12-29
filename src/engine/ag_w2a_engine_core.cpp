// Source Engine: Engine core job context, client queries, bik playback control, string table updates, and interface registry.
#include "tier0/platform.h"
#include <string.h>

// =============================================================================
// 0x14045d320 Job_GetOptionalCtx
// =============================================================================
extern u8 g_bJobCtxEnabled;
extern u8 g_JobCtxObj[];

// @decomp va=0x14045d320 symbol=Job_GetOptionalCtx status=cleaned name=sub_14045d320 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Job_GetOptionalCtx(void)
{
    if (g_bJobCtxEnabled)
        return g_JobCtxObj;
    return nullptr;
}

// =============================================================================
// 0x1402043a0 CEngineClient::vfunc_194
// =============================================================================
extern u8 g_bPendingBlocked;
extern u8 g_bHasPendingValue;
extern s32 g_PendingValue;

// @decomp va=0x1402043a0 symbol=CEngineClient_vfunc_194 status=cleaned name=CEngineClient::vfunc_194 subsys=engine_core
extern "C" DECOMP_NOINLINE bool __fastcall CEngineClient_vfunc_194(void* self, s32* outVal)
{
    (void)self;
    if (g_bPendingBlocked)
        return false;
    if (!g_bHasPendingValue)
        return false;
    *outVal = g_PendingValue;
    g_PendingValue = -1;
    g_bHasPendingValue = 0;
    return true;
}

// =============================================================================
// 0x1402b29b0 / 0x1402b2a30 CBik::vfunc_71 / vfunc_72
// =============================================================================
struct BikStreamState2
{
    u8 pad00[0x154];
    s32 active; // +0x154
};

struct BikItem2
{
    u8 pad00[0x30];
    BikStreamState2* state; // +0x30
};

struct BikSlotHdr
{
    u8 pad00[0x0a];
    u16 next; // +0x0a
};

struct BikMgr2
{
    u8 pad00[0x08];
    BikItem2** items; // +0x08 (stride 0x10)
    u8 pad10[0x10];
    u16 head;         // +0x20
};

extern "C" __declspec(dllimport) void __stdcall Bik_SetPaused(BikStreamState2* state, s32 paused);

// @decomp va=0x1402b29b0 symbol=CBik_vfunc_71 status=cleaned name=CBik::vfunc_71 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CBik_vfunc_71(BikMgr2* self)
{
    for (u16 idx = self->head; idx != 0xffff; idx = reinterpret_cast<BikSlotHdr*>(reinterpret_cast<u8*>(self->items) + (size_t)idx * 16)->next)
    {
        BikItem2* item = self->items[(size_t)idx * 2];
        if (item && item->state)
            Bik_SetPaused(item->state, 1);
    }
}

// @decomp va=0x1402b2a30 symbol=CBik_vfunc_72 status=cleaned name=CBik::vfunc_72 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CBik_vfunc_72(BikMgr2* self)
{
    for (u16 idx = self->head; idx != 0xffff; idx = reinterpret_cast<BikSlotHdr*>(reinterpret_cast<u8*>(self->items) + (size_t)idx * 16)->next)
    {
        BikItem2* item = self->items[(size_t)idx * 2];
        if (item && item->state)
            Bik_SetPaused(item->state, 0);
    }
}

// =============================================================================
// 0x14025d150 CNetworkStringTable::vfunc_14
// =============================================================================
struct StringTableInnerVtbl25d
{
    u8 pad00[0x48];
    void* (__fastcall* FindEntry)(void* self, s32 idx); // +0x48
};

struct StringTableInner25d
{
    StringTableInnerVtbl25d* vtbl;
};

struct NetworkStringTable25d
{
    u8 pad00[0x20];
    s32 entryBits;             // +0x20
    u8 pad24[0x24];
    StringTableInner25d* itemsA; // +0x48
    StringTableInner25d* itemsB; // +0x50
};

extern "C" bool __fastcall StringEntry_SetUserData25d(void* entry, s32 bits, s32 len, const void* data); // 0x14025ee70
extern "C" void __fastcall NetworkStringTable_OnChanged25d(NetworkStringTable25d* self, s32 idx, void* entry); // 0x14025d1e0

// @decomp va=0x14025d150 symbol=CNetworkStringTable_vfunc_14 status=cleaned name=CNetworkStringTable::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CNetworkStringTable_vfunc_14(
    NetworkStringTable25d* self, s32 idx, s32 len, const void* data)
{
    StringTableInner25d* items = self->itemsA;
    s32 origIdx = idx;
    if (self->itemsB && idx < -1)
    {
        items = self->itemsB;
        idx = -idx;
    }
    void* entry = items->vtbl->FindEntry(items, idx);
    if (StringEntry_SetUserData25d(entry, self->entryBits, len, data))
        NetworkStringTable_OnChanged25d(self, origIdx, entry);
}

// =============================================================================
// 0x140472710 CreateInterfaceInternal
// =============================================================================
struct InterfaceReg472
{
    void* (__fastcall* createFn)(void);
    const char* name;
    InterfaceReg472* next;
};

extern InterfaceReg472* g_pInterfaceRegs472;

// @decomp va=0x140472710 symbol=CreateInterfaceInternal status=cleaned name=CreateInterfaceInternal subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CreateInterfaceInternal(const char* name, s32* pReturnCode)
{
    for (InterfaceReg472* p = g_pInterfaceRegs472; p; p = p->next)
    {
        if (strcmp(p->name, name) == 0)
        {
            if (pReturnCode)
                *pReturnCode = 0;
            void* iface = p->createFn();
            if (iface)
                return iface;
        }
    }
    if (pReturnCode)
        *pReturnCode = 1;
    return nullptr;
}
