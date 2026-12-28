// Client entity turbo batch 1 (Wave 8)
#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity, Squirrel, mod, and weapon helpers
// ---------------------------------------------------------------------------

struct T1_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T1_SQObj { u32 type; u32 pad; u64 u; };
struct T1_VM { u8 pad[0x58]; T1_SQObj* m_pArgs; T1_Shared* m_pShared; u8 pad2[0x10]; s32 m_nStackBase; u8 pad3[0xc]; T1_SQObj* m_pStack; };
struct T1_EntInfo { u8* m_pEntity; s32 m_SerialNumber; s32 m_pad0c; u8 pad[0x10]; };
struct T1_VecNode { u8 pad[0x28]; u8* m_pData; u8 pad2[0x98]; s64 m_nCount; };
struct T1_Elem12 { s32 a; s32 b; u16 c; u16 d; };
struct T1_Tbl { T1_Elem12* m_pData; u8 pad[0x10]; s32 m_nCount; };

extern u32   g_nT1Mode_912;
extern u8*   g_pT1_8CEC;
extern void* g_pT1_781A;
extern u8    g_bT1_781B;
extern void* g_pT1_791;
extern u8    g_bT1_8D4;
extern u8    g_T1_8D4Obj[];
extern T1_EntInfo g_T1_EntList[];
extern u8    g_T1_8AE_End[];
extern u8    g_T1_8EA_Tbl[];
extern u32   g_nT1_782_Count;
extern u8    g_T1_782_Arr[];
extern void* g_pT1_782_VM;
extern T1_Tbl g_T1_803_Tbl;
extern u8    g_T1_803_Map[];
extern s32   g_nT1_803_Max;
extern void* g_pT1_8EB_Type;
extern void* g_pT1_7AC_Obj;
extern u8    g_T1_78D_Key[];
extern u8    g_T1_78D_Arr[];
extern void* g_pT1_787_Mgr;

extern "C" void T1_91A770(void* a, void* b);
extern "C" void T1_91B1D0(void* a, void* b);
extern "C" void T1_222240(void* a, const char* fmt, va_list ap);
extern "C" void T1_88A9C0(void* p);
extern "C" void T1_61E720(void* p);
extern "C" u8   T1_8B1740(void* p);
extern "C" void T1_Warning(const char* fmt, ...);
extern "C" void T1_78E990(u8 a, u8 b);
extern "C" void T1_8AE380(u8* self);
extern "C" void T1_8FE730(u8* vec);
extern "C" void T1_A4DE10(u8* self, const char* s);
extern "C" void T1_8B7B30(T1_VM* v, s32 a, s32 b);
extern "C" void T1_SQThrow(void* err, T1_VM* v);
extern "C" void* T1_86BC40(u8* self);
extern "C" void* T1_86BCA0(u8* self);
extern "C" void T1_7EFEA0(u8* col, void* a, void* b);
extern "C" void T1_B34440(u8* sh, u8* slot);
extern "C" void T1_117FCF0(void* ptr, s32 mode);
extern "C" void T1_84C870(u8* self);
extern "C" void T1_84C6E0(u8* parent, u8* child);
extern "C" s32  T1_C95E10(void* map, const char* key);
extern "C" s32  T1_842EA0(T1_Tbl* tbl);
extern "C" u16  T1_1B4CB0(void* map, const char* key, s32* pIdx);
extern "C" void T1_7D7E40(u8* p, s32 flag);
extern "C" void T1_7C0BE0(u8* p, s32 idx);
extern "C" void T1_ConMsg(const char* fmt, ...);

// @decomp va=0x140912a20 symbol=T1_912A20 status=cleaned name=sub_140912a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_912A20(void* unused, void* a, void* b)
{
    (void)unused;
    if (g_nT1Mode_912)
        T1_91A770(a, b);
    else
        T1_91B1D0(a, b);
}


// @decomp va=0x1407b4fa0 symbol=T1_7B4FA0 status=cleaned name=sub_1407b4fa0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_7B4FA0(u8* p)
{
    p += (-(s32)(size_t)p) & 7;
    **(u32**)(p + 8) = *(u32*)(p + 0x10);
    return p + 0x18;
}

// @decomp va=0x1408cecf0 symbol=T1_8CECF0 status=cleaned name=sub_1408cecf0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T1_8CECF0(u32 bit)
{
    return (*(u32*)(g_pT1_8CEC + 0xa3c) & (1u << bit)) != 0;
}

// @decomp va=0x1408eb320 symbol=T1_8EB320 status=cleaned name=sub_1408eb320 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_8EB320(u8* p, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    T1_222240(p, fmt, ap);
    va_end(ap);
    return p + 9;
}

// @decomp va=0x14088abd0 symbol=T1_88ABD0 status=cleaned name=shared_vfunc_88abd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_88ABD0(u8* self)
{
    T1_88A9C0(self - 0x18);
    T1_61E720(self);
}

// @decomp va=0x140781a30 symbol=T1_781A30 status=cleaned name=sub_140781a30 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_781A30(void)
{
    g_bT1_781B = T1_8B1740(g_pT1_781A);
}

// @decomp va=0x1407915d0 symbol=T1_7915D0 status=cleaned name=sub_1407915d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_7915D0(s32 id)
{
    typedef bool (__fastcall* Fn)(void*, s32);
    if (!(*(Fn*)(*(u8**)g_pT1_791 + 0xdd8))(g_pT1_791, id))
        T1_Warning("Unable to execute this message");
}

// @decomp va=0x140936580 symbol=T1_936580 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_104 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_936580(u8* self)
{
    typedef void (__fastcall* Fn)(u8*);
    (*(Fn*)(*(u8**)self + 0x28))(self);
    self[0x35d] = 0;
    *(u64*)(self + 0x350) = 0xffffffffffffffffull;
    T1_78E990(8, 0);
}

// @decomp va=0x1408d4fc0 symbol=T1_8D4FC0 status=cleaned name=sub_1408d4fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T1_8D4FC0(const void* key)
{
    u8* p = g_bT1_8D4 == 0 ? nullptr : g_T1_8D4Obj;
    typedef void* (__fastcall* Fn)(void*, const void*, s32);
    return (*(Fn*)(*(u8**)p + 0x20))(p, key, 0) != nullptr;
}

// @decomp va=0x1407b4f70 symbol=T1_7B4F70 status=cleaned name=sub_1407b4f70 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_7B4F70(u8* p)
{
    p += (-(s32)(size_t)p) & 7;
    typedef void (__fastcall* Fn)(void*, void*);
    (*(Fn*)p)(*(void**)(p + 8), *(void**)(p + 0x10));
    return p + 0x18;
}




// @decomp va=0x140858e30 symbol=T1_858E30 status=cleaned name=sub_140858e30 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_858E30(u8* self)
{
    void* mn = T1_86BC40(self);
    void* mx = T1_86BCA0(self);
    T1_7EFEA0(self + 0x458, mn, mx);
}


