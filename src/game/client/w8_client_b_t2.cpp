// Client entity turbo batch 2 (Wave 8)
#include "tier0/platform.h"
#include <string.h>
#pragma float_control(precise, on)
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client queue, sync, settings, sort, Squirrel & overlay helpers
// ---------------------------------------------------------------------------

struct T2_ConVar { u8 pad[0x6c]; s32 m_nValue; };
struct T2_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T2_SQObj { u32 type; u32 pad; union { u64 u; void* p; }; };
struct T2_VM { u8 pad[0x58]; T2_SQObj* m_pArgs; T2_Shared* m_pShared; u8 pad2[0x10]; s32 m_nStackBase; u8 pad3[0xc]; T2_SQObj* m_pStack; };
struct T2_AllocVtbl { u8 pad[8]; void* (*Alloc)(void*, s64); };
struct T2_Alloc { T2_AllocVtbl* vtbl; };
struct T2_Item { u32 id; u32 seq; };
struct T2_Slot { s32 id; s32 state; u8 pad[0x38]; u8 cs[0x28]; u8 tail[0x1d8]; };
static_assert(sizeof(T2_Slot) == 0x240, "T2_Slot");

extern u32       g_nT2QueueCount;
extern T2_Item   g_T2Queue[];
extern T2_ConVar* g_pT2QueueMax;
extern u32       g_T2Handles[];
extern T2_Slot   g_T2Slots[];
extern const char* g_pT2BoolTypeName;
extern void*     g_pT2SettingCtx;
extern void*     g_pT2PanelMgr;
extern T2_Alloc* g_pT2Alloc;
extern const __m128 g_T2One;
extern u32       g_nT2Off_85A;
extern u32       g_nT2Off_85B;
extern u32       g_nT2Off_85C;
extern void*     g_pT2Overlay;

extern "C" void T2_9125F0(u8* p);
extern "C" void T2_912780(void);
extern "C" void __declspec(dllimport) T2_EnterCS(void* cs);
extern "C" void __declspec(dllimport) T2_LeaveCS(void* cs);
extern "C" void T2_8ACD80(T2_Slot* slot);
extern "C" void* T2_7861B0(void* obj);
extern "C" void T2_47FA30(u8* dst, const char* src, s64 len);
extern "C" u8*  T2_FB3E00(void* tbl, const char* name);
extern "C" void T2_Warning(const char* fmt, ...);
extern "C" s32  T2_466D30(const void* a, const void* b);
extern "C" void* T2_4847A0(void);
extern "C" void T2_487680(void* a, void* b, const char* c);
extern "C" void T2_SQPushStr(T2_VM* v, const char* s, s32 len);
extern "C" void T2_SQThrow(void* err, T2_VM* v);
extern "C" void* T2_98E380(void* mgr, void* key);
extern "C" void* T2_72C760(void);
extern "C" void T2_72F880(void* p);
extern "C" T2_Alloc* T2_CreateAlloc(void);
extern "C" void T2_925400(void* obj);
extern "C" void T2_722880(void* a, void* b, void* c, s32 d, s32 e, void* f, s32 g, s32 h);
extern "C" void T2_7221C0(void* a, void* b, void* c, s32 d, float e);
extern "C" bool T2_88B250(void* a, void* b, float* out);


// @decomp va=0x1408ad4b0 symbol=T2_8AD4B0 status=cleaned name=sub_1408ad4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T2_8AD4B0(u64 base, u64 start, u64 count)
{
    for (u64 i = 0; i != count; ++i)
    {
        s32 h = (s32)g_T2Handles[(base + start + i) & 0x3fffu];
        T2_Slot* s = &g_T2Slots[h & 0x1fff];
        if (s->id == h && s->state == 1)
        {
            T2_EnterCS(s->cs);
            if (s->id == h && s->state == 1)
            {
                T2_8ACD80(s);
                s->state = 2;
            }
            T2_LeaveCS(s->cs);
        }
    }
}






// @decomp va=0x140787260 symbol=T2_787260 status=cleaned name=sub_140787260 subsys=client_entities
extern "C" DECOMP_NOINLINE void* T2_787260(void* obj)
{
    u8* p = (u8*)T2_7861B0(obj);
    if (!p)
    {
        T2_Warning("Argument is not a panel");
        return nullptr;
    }
    void* key = *(void**)(p + 0x238);
    if (!key)
        return nullptr;
    u8* r = (u8*)T2_98E380(g_pT2PanelMgr, key);
    if (!r)
        return nullptr;
    return *(void**)(r + 0x30);
}

// @decomp va=0x140849100 symbol=T2_849100 status=cleaned name=sub_140849100 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T2_849100(T2_VM* v)
{
    T2_72F880(T2_72C760());
    T2_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    T2_SQThrow(sh->m_pErr, v);
    return -1;
}






// @decomp va=0x140905a40 symbol=T2_905A40 status=cleaned name=sub_140905a40 subsys=client_entities
extern "C" DECOMP_NOINLINE float T2_905A40(void* a, void* b)
{
    float out;
    if (T2_88B250(a, b, &out))
        return out;
    return 0.0f;
}


// @decomp va=0x1408cebd0 symbol=T2_8CEBD0 status=cleaned name=sub_1408cebd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T2_8CEBD0(float a, float b, const char* text)
{
    if (!g_pT2Overlay)
        return;
    typedef void (__fastcall* Fn)(void*, float, float, float, s32, s32, s32, s32, const char*, s32);
    (*(Fn*)(*(u8**)g_pT2Overlay + 0x58))(g_pT2Overlay, a, b, 0.02046f, 0xff, 0xff, 0xff, 0xff, text, 0);
}

