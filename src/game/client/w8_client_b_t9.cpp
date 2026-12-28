// Client entity turbo batch 9 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T9_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T9_EntInfo) == 0x20, "T9_EntInfo");

struct T9_Vec3 { float x, y, z; };
struct T9_Item860
{
    T9_Vec3 a;
    u32 h1;
    T9_Vec3 b;
    s32 flags;
    u32 h2;
};
static_assert(sizeof(T9_Item860) == 0x24, "T9_Item860");

struct T9_NetVarEntry
{
    u64 hash;
    s32 type;
    u8 pad[0x2c];
};
static_assert(sizeof(T9_NetVarEntry) == 0x38, "T9_NetVarEntry");

struct T9_Globals
{
    u8 pad[8];
    s32 framecount;
};

struct T9_LinkNode
{
    u32 handle;
    u32 pad;
    T9_LinkNode* next;
    T9_LinkNode* prev;
};
static_assert(sizeof(T9_LinkNode) == 0x18, "T9_LinkNode");

struct T9_Pool24
{
    s32 blockSize;
    s32 blocksPerBlob;
    s32 growMode;
    s32 numAllocated;
    s32 peakAllocated;
    u16 numChunks;
    u8 pad[0x0e];
    void* freeHead;
};

struct T9_EventDesc
{
    u8 pad0[0x04];
    s16 eventId;
    s16 pad06;
    u32 flags;
    u8 pad1[0x100];
    s32 nameOff;
};
static_assert(sizeof(T9_EventDesc) == 0x110, "T9_EventDesc");

struct T9_EventRec
{
    s32 id;
    s32 flags;
    s16 sym;
    s16 ref;
};
static_assert(sizeof(T9_EventRec) == 0x0c, "T9_EventRec");

struct T9_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T9_MemAlloc;
struct T9_UtlNode24 { u16 prev; u16 next; u8 pad[0x14]; };
static_assert(sizeof(T9_UtlNode24) == 0x18, "T9_UtlNode24");

struct T9_UtlNode32 { s32 prev; s32 next; u8 pad[0x18]; };
static_assert(sizeof(T9_UtlNode32) == 0x20, "T9_UtlNode32");

struct T9_UtlNode64
{
    u16 prev;
    u16 next;
    u8 pad0[0x0c];
    u64 f10;
    void* vtbl;
    u64 f20;
    u64 f28;
    u64 f30;
    s32 f38;
    s32 pad3c;
};
static_assert(sizeof(T9_UtlNode64) == 0x40, "T9_UtlNode64");

struct T9_UtlList64
{
    void* cmpFn;
    T9_UtlNode64* memory;
    s64 capacity;
    s64 growSize;
    u16 root;
    u16 pad22;
    u16 firstFree;
    u16 numElements;
    T9_UtlNode64* base;
};

struct T9_SettingSlot
{
    u64 key;
    u64 pad08;
    u8** table;
    u64 pad18;
};
static_assert(sizeof(T9_SettingSlot) == 0x20, "T9_SettingSlot");

struct T9_ListNode28 { u8 pad[0x20]; u8* pItem; };
static_assert(sizeof(T9_ListNode28) == 0x28, "T9_ListNode28");

struct T9_UtlVec28
{
    T9_ListNode28* data;
    u8 pad[0x10];
    s32 count;
    s32 pad1c;
    s32 ownerFrame;
};

struct T9_BufStr
{
    char* buf;
    s64 capacity;
    s64 pad10;
    s64 length;
};

struct T9_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T9_VM { u8 pad[0x58]; T9_SQObj* m_pArgs; };

struct T9_PoolSlot
{
    u8 pad[0x10044];
    s32 waiting;
    volatile long refCount;
    u8 pad2[0x34];
    u8 cs[0x1c2];
    u8 flag;
};

// Globals
extern T9_EntInfo g_T9_EntList[];
extern u8 g_bT9_FlagA;
extern u8 g_bT9_FlagB;
extern T9_ConVar* g_pT9_914_Cvar;
extern u32 g_nT9_914_A;
extern u32 g_nT9_914_B;
extern u32 g_nT9_914_C;
extern u32 g_nT9_914_D;
extern u32 g_nT9_914_E;
extern void* (__fastcall* g_pfnT9_Alloc)(u32 size, u8 tag);
extern T9_NetVarEntry g_T9_NetVarTbl[];
extern const char* g_T9_TypeNames[];
extern u8* g_pT9_List1Head;
extern u8* g_pT9_List2Head;
extern void* g_pT9_EdgeMap;
extern T9_Pool24 g_T9_EdgePool;
extern void* g_T9_EventSymTbl;
extern T9_EventRec* g_pT9_EventData;
extern s32 g_nT9_EventCount;
extern s32 g_nT9_MaxEventId;
extern u8 g_T9_PoolBase[];
extern u32 g_nT9_PoolBump;
extern void* g_pT9_PoolCS;
extern T9_UtlNode24* g_pT9_G24Mem;
extern s64 g_nT9_G24Cap;
extern s64 g_nT9_G24Grow;
extern u16 g_nT9_G24Free;
extern u16 g_nT9_G24Num;
extern T9_UtlNode24* g_pT9_G24Base;
extern T9_MemAlloc* g_pT9_MemAlloc;
extern void* g_pT9_NodeVtbl;
extern T9_UtlNode32* g_pT9_G32Mem;
extern s64 g_nT9_G32Cap;
extern s64 g_nT9_G32Grow;
extern s32 g_nT9_G32Free;
extern s32 g_nT9_G32Num;
extern T9_UtlNode32* g_pT9_G32Base;
extern T9_SettingSlot g_T9_SettingSlots[];
extern const char* g_pszT9_Type67;
extern const char* g_pszT9_Type5;
extern const char* g_pszT9_Empty;
extern void* g_pT9_904_CS;
extern T9_Globals* g_pT9_Globals;
extern u8 g_T9_8AD_Base[];
extern void* g_pT9_8AD_Pool;
extern void* g_pT9_8AD_CS;

// Extern functions
extern "C" void T9_A359D0(void* phys, T9_Vec3* a, T9_Vec3* b, u8* other, s32 flags);
extern "C" void T9_SQErr(const char* fmt, ...);
extern "C" void T9_909850(u8* self, u8* ctx, s32 i);
extern "C" void T9_909240(u8* self, u8* ctx, s32 i);
extern "C" void T9_88E950(u8* self);
extern "C" void T9_88E8E0(u8* self);
extern "C" u32 T9_46CC50(const char* s);
extern "C" u32 T9_46CB70(const char* s);
extern "C" void T9_4795B0(T9_Pool24* pool);
extern "C" s32 T9_C95E10(void* tbl, const char* name);
extern "C" s32 T9_842EA0(T9_EventRec** arr);
extern "C" s16 T9_1B4CB0(void* tbl, const char* name, s32* val);
extern "C" __declspec(dllimport) void T9_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T9_LeaveCS(void* cs);
extern "C" T9_MemAlloc* T9_462930();
extern "C" bool T9_A386C0(u8* ent);
extern "C" void T9_61C930(u8* ent, const char* reason);
extern "C" void T9_85A660(u8* self, s32 slot, u8 a, u8 b);
extern "C" bool T9_86E850(u8* self, s32 slot);
extern "C" bool T9_7CF5E0(u8* self, s32 slot);
extern "C" u64 T9_FB3590(const char* name);
extern "C" u8* T9_FB3E00(void* tbl, const char* key);
extern "C" const char* T9_8FEF80(void* obj, u64 id);
extern "C" s32 T9_466D30(const char* a, const char* b);
extern "C" void T9_90D200(T9_UtlVec28* v, s32 idx);
extern "C" void T9_B18DF0(u8* item, s32 a, bool b, bool c, bool d);
extern "C" void T9_1C8320(T9_BufStr* s, s64 delta);
extern "C" void T9_9A7700(u8* self);
extern "C" void T9_47FA30(T9_BufStr* s, s32 a, s32 b);
extern "C" void T9_436450(void* pool, s32 idx);
extern "C" bool T9_8E71A0(T9_VM* v, s32 idx, void* tbl, s32* out);
extern "C" const char* T9_8839F0(u8* self);
extern "C" bool T9_33D9C0(u8* hdr);
extern "C" s32 T9_33DBC0(u8* hdr, const char* name);
extern "C" s32 T9_7BF4F0(u8* hdr, const char* name);
extern "C" s32 T9_B405D0(u8* a, void* cb, u8* hdr, s32 idx, bool b, void* p, s32 c, s32 d);
extern "C" s32 T9_33DD20(u8* hdr, const char* name);
extern "C" void T9_5A9A30(void);

static inline u8* T9_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T9_EntInfo* e = &g_T9_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}




















// @decomp va=0x1407bf6f0 symbol=T9_7BF6F0 status=cleaned name=sub_1407bf6f0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T9_7BF6F0(u8* hdr, const char* name)
{
    if (!hdr)
        return -1;
    if (!T9_33D9C0(hdr))
        return -1;
    s32 idx = T9_33DBC0(hdr, name);
    if (idx >= 0)
        return idx;
    s32 seq = T9_7BF4F0(hdr, name);
    if (seq != -1)
        return T9_B405D0(nullptr, (void*)&T9_5A9A30, hdr, seq, false, nullptr, 0, -1);
    s32 alt = T9_33DD20(hdr, name);
    return (alt >= 0) ? alt : -1;
}
