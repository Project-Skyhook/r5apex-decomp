// @decomp-flags /GA
#include "tier0/platform.h"

namespace W8FreshU
{
struct BuddyPool
{
    u8 pad00[0x14];
    u32 bitmapOff14;
    u32 maxLevelShift18;
    u32 freeHeads1c[1];
};

struct StreamCopyState
{
    u8 pad00[0x2a0];
    u64 written2a0;
    u64 pad2a8;
    u8* src2b0;
    u8 pad2b8[0x298];
    u64 avail550;
    u8* dst558;
    u64 pad560;
    void* nextFn568;
};

struct HandleSlot
{
    void* obj;
    u32 serial;
    u8 pad0c[0x14];
};

struct HandleOwner
{
    u8 pad00[0x734];
    u32 handle734;
};

struct ModelHdr
{
    u8 pad00[0xec];
    s32 countEc;
};

struct StudioHdr
{
    u8 pad00[0x08];
    ModelHdr* hdr08;
};

struct InnerVtbl
{
    void* pad00[11];
    void* (__fastcall* Get58)(void* self);
};

struct InnerObj
{
    InnerVtbl* vtbl;
};

struct ModelEnt
{
    u8 pad00[0x10];
    InnerObj inner10;
    u8 pad18[0x10c8];
    StudioHdr* hdr10e0;
};

struct EntSub98
{
    u8 pad00[0x1a6];
    u8 flag1a6;
};

struct EntSubVtbl
{
    void* pad00[9];
    u16* (__fastcall* Get48)(void* self);
};

struct EntSubObj
{
    EntSubVtbl* vtbl;
};

struct EntFa
{
    u8 pad00[0x98];
    EntSub98* sub98;
    u8 padA0[0x6c0];
    EntSubObj sub760;
};

struct EntSlot28
{
    u32 handle;
    u8 pad04[0x1c];
    EntFa* ent;
    u8 pad28;
};

struct EntSlot28Fixed
{
    u32 handle;
    u8 pad04[0x1c];
    EntFa* ent;
};

struct TableEnt10
{
    u32 flags;
    u32 pad04[3];
};

// 0x140442630 globals
extern "C" void* MemCpy_14119E100(void* dst, const void* src, size_t n);
extern "C" bool NextStage_14043E2A0(StreamCopyState* s, u64* rem);

// 0x1407dcd50 globals
extern "C" s32 GetIdx_1407DCAA0(HandleOwner* self, void* arg);
extern "C" HandleSlot g_HandleTable_141F33F58[];
extern "C" void QueryWithObj_140889920(void* obj, void* arg, s32 idx, s32* out);
extern "C" void QueryNoObj_140889AF0(void* arg, s32 idx, s32* out);

// 0x1407caf10 globals
extern "C" void InitHdr_1407CA870(ModelEnt* self);
extern "C" s32 LookupSeq_140B41B90(StudioHdr* hdr, s32 idx, void* out);
extern "C" void Warn_1408DDB70(const char* fmt, s32 maxVal);

// 0x1407fa4b0 globals
extern "C" EntSlot28Fixed g_EntSlots_1647CCFD0[0x4b0];
extern "C" TableEnt10 g_FlagsTable_164352B64[];
extern "C" u8 g_Lock_164323518[];
extern "C" void (__fastcall* g_AcquireLock_1412969C0)(void* lock);
extern "C" void (__fastcall* g_ReleaseLock_1412969B0)(void* lock);
extern "C" void NotifyFlag_1405C8440(EntSubObj* sub, u16 idx, u8 flag);
}
using namespace W8FreshU;

// Lazily initializes studio header, validates sequence index bounds, and forwards to LookupSeq.
// @decomp va=0x1407caf10 symbol=LookupSeqChecked_1407CAF10 status=cleaned name=LookupSequenceChecked subsys=animation
extern "C" DECOMP_NOINLINE s32 LookupSeqChecked_1407CAF10(ModelEnt* self, s32 idx, void* out)
{
    if (!self->hdr10e0 && self->inner10.vtbl->Get58(&self->inner10))
        InitHdr_1407CA870(self);
    StudioHdr* hdr = self->hdr10e0;
    if (idx < 0 || idx >= hdr->hdr08->countEc)
    {
        Warn_1408DDB70("Body group index must be in [0, %i)", hdr->hdr08->countEc);
        return -1;
    }
    return LookupSeq_140B41B90(hdr, idx, out);
}

