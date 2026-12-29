// Entity collision transform and checked studio sequence lookup helpers.
// @decomp-flags /GA

#include "tier0/platform.h"

extern "C" void Warn_1408DDB70(const char* fmt, ...);

// --- fresh_t ---
namespace detail_fresh_t
{
namespace W8FreshT
{
struct MemAllocVtbl
{
    void* pad00[5];
    void (__fastcall* Free)(void* self, void* ptr);
};

struct MemAllocObj
{
    MemAllocVtbl* vtbl;
};

struct CmdBuf
{
    void* pad00;
    u8* base;
    u32 offset;
};

struct CtxVtbl
{
    void* pad00[14];
    s32  (__fastcall* Map)(void* self, void* res, u32 subres, u32 mapType, u32 flags, void* outMapped);
    void (__fastcall* Unmap)(void* self, void* res, u32 subres);
};

struct CtxObj
{
    CtxVtbl* vtbl;
};

struct MappedSubres
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct JobEntry
{
    u64 arg0;
    void* fn;
    u8 b10;
    u8 b11;
    u16 w12;
    u32 n14;
    u32 n18;
    u32 n1c;
    u64 gen;
    u64 n28;
    u8 pad30[0x10];
};

struct ModeHolder
{
    u8 pad00[0x6c];
    s32 mode;
};

struct UtlVecDtor
{
    void* vtbl;
    u8 pad08[0x10];
    void* data18;
    u64 pad20;
    s64 grow28;
};

struct Mat3x4
{
    float m[3][4];
};

struct Vec3
{
    float x, y, z;
};

struct EntVtbl
{
    void* pad00[8];
    const Vec3* (__fastcall* GetOrigin)(void* self);
};

struct EntObj
{
    EntVtbl* vtbl;
};

struct CollProp
{
    void* pad00;
    EntObj* ent;
    u8 pad10[0x18];
    u32 flags28;
    u8 kind2c;
};

struct StateObj
{
    u8 pad00[0x2d0];
    u64 q2d0;
    u64 q2d8;
    u64 q2e0;
    u32 pad2e8;
    u32 frame2ec;
    u8 pad2f0[0x20];
    s32 state310;
    u8 pad314[8];
    u32 val31c;
    u32 pad320;
    u8 obj324[0x1c];
    u8 cs340[0x40];
    u8 flag380;
};

struct FrameHolder
{
    u8 pad00[0x10];
    u32 frame;
};

struct BufOwner
{
    u8 pad00[0x1a8];
    u32 a1a8;
    u32 a1ac;
};

struct FlagObjVtbl
{
    void* pad00[11];
    s32 (__fastcall* Check58)(void* self, const char* name);
};

struct FlagObj
{
    FlagObjVtbl* vtbl;
};

#pragma pack(push, 4)
struct ZeroInit7cb
{
    u32 f00;
    u8 b04;
    u8 arr05[0x108];
    u8 b10d;
    u8 arr10e[0xff];
    u8 pad20d[3];
    u32 f210;
    u8 b214;
    u8 arr215[0xff];
    u64 q314;
};
#pragma pack(pop)

// Shared helpers
extern "C" void* Clear_14119FFD0(void* dst, int val, size_t n);
extern "C" MemAllocObj* g_pMemAlloc_14D40B538;
extern "C" MemAllocObj* GetMemAlloc_140462930();

// 0x1403f4d10 globals
extern "C" void* g_TlsIdx_1403F4D10_pad;
extern "C" void* g_Target_1403F58C0();
extern "C" CmdBuf* CmdAlloc_1403DE660(void* fn, u32 sz, u32 align);
extern "C" void CmdSubmit_1403DF1B0(u32 sz);
extern "C" CtxObj* g_Ctx_14D3F7EA0;
extern "C" void* g_Buf_1671CAA00;
extern "C" void TailFn_14043ED42();

// 0x1407ee1a0 globals
extern "C" ModeHolder* g_Mode_142303780;
extern "C" u8 g_QueueIdx_14D40B460;
extern "C" u32 AllocJob_14045CDF0();
extern "C" JobEntry g_Jobs_167EE3E00[];
extern "C" void EnqueueJob_14045A9D0(u8 q, u32 idx);
extern "C" void WakeJob_14045A700(u8 q, u32 n);
extern "C" void Fallback_1407EE4E0(u32 a, u32 b);
extern "C" u8 g_TlsCntBase_142302A80[];
extern "C" void (__fastcall* g_WakeEvt_1412968A0)(void* ptr);

// 0x1407d5150 globals
extern "C" void (__fastcall* g_EnterCS_141296920)(void* cs);
extern "C" void (__fastcall* g_LeaveCS_141296928)(void* cs);
extern "C" void ResetSub_1408AD630(void* obj);
extern "C" FrameHolder* g_Globals_14171F4F8;


// 0x1403fb040 globals
extern "C" u8 g_OneShot_14D3F7D80;
extern "C" void InitOnce_1403FA780();
extern "C" void CmdCb_1403FAA70();
extern "C" void CmdTarget_1403F58B0();

// 0x1403df870 globals
extern "C" FlagObj g_FlagObj_141F07590;
extern "C" u8 g_FlagObjOn_167208B00;
extern "C" CmdBuf* (__fastcall* g_CmdAlloc_1411DF288)(void* fn, u32 sz, u32 align);
extern "C" void (__fastcall* g_CmdSubmit_1411DF290)(u32 sz);
extern "C" void CmdCb_140406670();
extern "C" void CmdTarget_14026AA30();
extern "C" void PostSubmit_1403DF090();

// 0x1407eccd0 globals
extern "C" void DestroyInner_1406B3190(void* obj);
extern "C" void* g_Vtbl_1413EA058;
extern "C" void BaseDtor_14083B410(void* self);

// 0x1407ef950 globals
extern "C" bool IsAttached_1407F16F0(const CollProp* p);
extern "C" void UpdateEnt_14061F810(EntObj* ent);
}
using namespace W8FreshT;

extern "C" __declspec(thread) u8 g_TlsPad_0[0x10] = { 1 };
extern "C" __declspec(thread) s32 g_TlsQueueMode_10 = 0;

// Returns the entity-to-world 3x4 transform, updating cached entity matrix or building a translation-only matrix.
// @decomp va=0x1407ef950 symbol=GetEntityXform_1407EF950 status=cleaned name=CCollisionProperty::GetEntityTransform subsys=animation
extern "C" DECOMP_NOINLINE const Mat3x4* GetEntityXform_1407EF950(const CollProp* self, Mat3x4* out)
{
    if (IsAttached_1407F16F0(self))
    {
        EntObj* ent = self->ent;
        UpdateEnt_14061F810(ent);
        return (const Mat3x4*)((u8*)ent + 0x870);
    }
    if (self->kind2c == 10 && (self->flags28 & 0xc) == 0xc)
    {
        EntObj* ent = self->ent;
        UpdateEnt_14061F810(ent);
        return (const Mat3x4*)((u8*)ent + 0x870);
    }
    u64* q = (u64*)out;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    out->m[0][0] = 1.0f;
    out->m[1][1] = 1.0f;
    out->m[2][2] = 1.0f;
    const Vec3* org = self->ent->vtbl->GetOrigin(self->ent);
    out->m[0][3] = org->x;
    out->m[1][3] = org->y;
    out->m[2][3] = org->z;
    return out;
}
} // namespace detail_fresh_t

// --- fresh_u ---
namespace detail_fresh_u
{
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
} // namespace detail_fresh_u

