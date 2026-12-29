// Source Engine filesystem, material, and input system helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" long _InterlockedCompareExchange(long volatile* Destination, long Exchange, long Comparand);
#pragma intrinsic(_InterlockedCompareExchange)

namespace
{
struct IMemStream
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual s64 Tell() = 0;                                                       // +0x20
    virtual void Slot5() = 0;
    virtual s64 Write(const void* buf, void* a3, s64 size) = 0;                   // +0x30
};

struct Sub38Obj
{
    void* p38; // +0x38
    void* p40; // +0x40
    ~Sub38Obj();
};

struct MaterialObj
{
    u8       pad_00[0x10];
    void*    p10;      // +0x10
    u8       pad_18[0x0e];
    u16      flags26;  // +0x26
    u8       pad_28[0x10];
    Sub38Obj sub38;    // +0x38
    u8       pad_48[0x08];
    u16      varCount; // +0x50
    u8       pad_52[0x0e];
    u8       slot60[0xc4]; // +0x60
    s32      reloadCount;  // +0x124
};
static_assert(offsetof(MaterialObj, flags26) == 0x26, "flags26");
static_assert(offsetof(MaterialObj, sub38) == 0x38, "sub38");
static_assert(offsetof(MaterialObj, varCount) == 0x50, "varCount");
static_assert(offsetof(MaterialObj, slot60) == 0x60, "slot60");
static_assert(offsetof(MaterialObj, reloadCount) == 0x124, "reloadCount");

struct VarSlot
{
    u16 nameId;
    u16 pad_02;
    u16 pad_04;
};
static_assert(sizeof(VarSlot) == 6, "VarSlot size");

struct InputSys
{
    u8    pad_00[0x10];
    void* hwnd;     // +0x10
    u8    pad_18[2];
    u8    curIdx;   // +0x1a
    u8    pad_1b[0x2d];
    u8    states[0x100]; // +0x48 (stride 0x90)
    u8    cs[0x28];      // +0x140 (note check below)
};

struct InputSysReal
{
    u8    pad_00[0x10];
    void* hwnd;     // +0x10
    u8    pad_18[2];
    u8    curIdx;   // +0x1a
    u8    pad_1b[0x2d];
    u8    states[0xf8]; // +0x48
    u8    cs[0x28];     // +0x140
    u8    pad_168[0xb74];
    s32   tick;     // +0xcdc
};
static_assert(offsetof(InputSysReal, cs) == 0x140, "cs");
static_assert(offsetof(InputSysReal, tick) == 0xcdc, "tick");

struct SpinLock
{
    volatile long state;
    u32           threadId;
};

struct SearchPathSym
{
    u16 pad_00;
    u16 id;
};

struct SearchPath
{
    u8             pad_00[0x08];
    SearchPathSym* sym;  // +0x08
    u8             pad_10[0x10];
    void*          pack; // +0x20
    u8             pad_28[0x08];
};
static_assert(sizeof(SearchPath) == 0x30, "SearchPath size");

struct BaseFS
{
    u8          pad_00[0x50];
    u8          cs[0x28];     // +0x50
    u8          pad_78[0x08];
    SearchPath* paths;        // +0x80
    u8          pad_88[0x10];
    s32         pathCount;    // +0x98
};

struct WinPoint
{
    s32 x, y;
};
} // namespace

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
__declspec(dllimport) u32  __stdcall GetCurrentThreadId(void);
__declspec(dllimport) s32  __stdcall ClientToScreen(void* hwnd, WinPoint* pt);
__declspec(dllimport) s32  __stdcall SetCursorPos(s32 x, s32 y);

extern void*    g_matCtx;        // 0x141985e20
extern SpinLock g_pathSymLock;   // 0x1635a3c70
extern u8       g_pathSymTbl[];  // 0x1635a3c10

void __fastcall sub_14037f7e0(void* self, void* a2, s64 pos, IMemStream* s, bool after); // 0x14037f7e0
void __cdecl    sub_1403df090(void);                                                      // 0x1403df090
void __fastcall sub_1403dcf80(void* p, bool flag);                                        // 0x1403dcf80
void __fastcall sub_1403abd20(MaterialObj* mat);                                          // 0x1403abd20
void __fastcall sub_1403abee0(MaterialObj* mat);                                          // 0x1403abee0
void __fastcall sub_1403ad7e0(MaterialObj* mat, void* a2, void* a3, void* a4);            // 0x1403ad7e0
u16  __cdecl    sub_1403db220(const char* name);                                          // 0x1403db220
const char* __fastcall CMaterial_vfunc_113(MaterialObj* mat, s32 idx);                    // 0x1403b0910
s32  __cdecl    sub_140466d30(const char* a, const char* b);                              // 0x140466d30
void __fastcall sub_14039f520(InputSysReal* self, s32 a2, s32 a3, s32 tick, s32 a5, s32 x, s32 y); // 0x14039f520
void __fastcall sub_1404630a0(SpinLock* lock);                                            // 0x1404630a0
void __fastcall sub_140480280(void* tbl, u16* outId, const char* name);                   // 0x140480280
}


inline Sub38Obj::~Sub38Obj()
{
    if (p40)
        sub_1403dcf80(this, true);
}

// @decomp va=0x1403add50 symbol=CMaterial_vfunc_135 status=cleaned name=CMaterial::vfunc_135 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_135(MaterialObj* self)
{
    sub_1403df090();
    if (static_cast<u8>(self->flags26 >> 2) & 1)
    {
        if (static_cast<u8>(self->flags26 >> 5) & 1)
        {
            typedef void (__fastcall* Fn)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(&g_matCtx))[0x58 / 8])(&g_matCtx, self->slot60);
            self->flags26 &= ~0x20u;
        }
        self->flags26 &= ~0x04u;
        ++self->reloadCount;
    }

    if (static_cast<u8>(self->flags26 >> 4) & 1)
    {
        self->sub38.~Sub38Obj();
        sub_1403abd20(self);
        self->p10 = nullptr;
        sub_1403abee0(self);
        self->flags26 &= ~0x10u;
    }
}




