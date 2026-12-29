// Source Engine: Core string comparators, command handlers, vector append, stream output, and socket cleanup.
#include "tier0/platform.h"
#include <stdlib.h>
#include <string.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

struct IMemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t n); // +0x08
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* p);   // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct StrObjVtbl
{
    void* pad00[6];
    const char* (__fastcall* GetString)(void* self); // +0x30
};

struct StrObj
{
    StrObjVtbl* vtbl;
};

struct CmdArgs
{
    u8 pad00[0x04];
    s32 argc;            // +0x04
    u8 pad08[0x408];
    const char* argv[1]; // +0x410
};

struct EngineVtbl
{
    void* pad00[0x58 / 8];
    void (__fastcall* Fn58)(void* self, s32 a, s32 b); // +0x58
    void* pad60[(0x150 - 0x60) / 8];
    void (__fastcall* Fn150)(void* self, s32 val);     // +0x150
};

struct EngineObj
{
    EngineVtbl* vtbl;
};

struct SquareBuf
{
    void* data; // +0x00
    s32 dim;    // +0x08
};

struct CallbackObj
{
    u8 pad00[0x20];
    s32 field20;    // +0x20
    s32 field24;    // +0x24
    u8 pad28[0x10];
    void (__fastcall* cb)(void* ctx, void* self, s32 idx, void* p, void* val); // +0x38
    void* ctx;      // +0x40
};

struct NetConsoleClient
{
    void* sock;        // +0x00
    s32 state;         // +0x08
    u8 pad0c[0x800];
    u8 flag80c;        // +0x80c
    u8 flag80d;        // +0x80d
};

struct NetConsoleMgr
{
    u8 pad00[0x169];
    u8 flag169;        // +0x169
};

struct TextStream
{
    u8* base;          // +0x00
    u8 pad08[0x18];
    u64 pos;           // +0x20
    u8 pad28;
    u8 flags;          // +0x29
    u8 pad2a[0x0e];
    u64 startPos;      // +0x38
};

struct SmallStrEntry
{
    u64 q[4];
};

struct SmallStrVec
{
    SmallStrEntry* base; // +0x00
    u8 pad08[0x10];
    s32 count;           // +0x18
};

struct StrRef
{
    const char* ptr; // +0x00
    u64 pad08[2];
    u64 cap;         // +0x18
};

struct SockSlot14
{
    s32 active;  // +0x00
    u8 flag04;   // +0x04
    u8 pad05[3];
    s32 sockA;   // +0x08
    s32 sockB;   // +0x0c
    u32 pad10;
};

struct SockSlot24
{
    s32 sock;    // +0x00
    u8 pad04[0x20];
};

extern IMemAlloc* g_pMemAlloc;                  // 0x14d40b538
extern EngineObj g_Engine;                      // 0x141741310
extern s32 g_CmdParam_22f930;                   // 0x14171c178
extern void* g_pCmdObj_22f930;                  // 0x14d40bb00
extern u8 g_CmdObjData_22f930[];                // 0x1417371a8
extern s32 g_SockCount_2672a0;                  // 0x160695920
extern SockSlot14* g_pSocks_2672a0;             // 0x160695908
extern s32 g_LastSockErr_2672a0;                // 0x14b37c6f4
extern CRITICAL_SECTION g_SockLock_2672a0;      // 0x1606868a0
extern s32 g_ExtraSockCount_2672a0;             // 0x160686898
extern SockSlot24* g_pExtraSocks_2672a0;        // 0x160686880

extern "C" {
    s32 Q_stricmp(const char* a, const char* b);                         // 0x140466d30
    IMemAlloc* MemAlloc_Init();                                          // 0x140462930
    void sub_140467e60(s32 b);                                           // 0x140467e60
    void sub_140469280();                                                // 0x140469280
    void* sub_14025d0f0(CallbackObj* self, s32 idx);                     // 0x14025d0f0
    void sub_1401c7e70(TextStream* s);                                   // 0x1401c7e70
    void sub_1401c8240(TextStream* s, u8 ch);                            // 0x1401c8240
    void SmallStrVec_GrowOne(SmallStrVec* v);                            // 0x1401e2c00
    void sub_14047fa30(SmallStrEntry* slot, const char* s, size_t len);  // 0x14047fa30
    __declspec(dllimport) s32 __stdcall closesocket(UINT_PTR s);         // __imp_closesocket
    __declspec(dllimport) s32 __stdcall WSAGetLastError();               // __imp_WSAGetLastError
}

static DECOMP_FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* m = g_pMemAlloc;
    if (!m)
    {
        m = MemAlloc_Init();
        g_pMemAlloc = m;
    }
    return m;
}

// @decomp va=0x140212e70 symbol=StrObj_LessSkipSign status=cleaned name=sub_140212e70 subsys=engine_core
extern "C" DECOMP_NOINLINE bool StrObj_LessSkipSign(StrObj** a, StrObj** b)
{
    const char* sa = (*a)->vtbl->GetString(*a);
    const char* sb = (*b)->vtbl->GetString(*b);
    if (*sa == '+' || *sa == '-')
        ++sa;
    if (*sb == '+' || *sb == '-')
        ++sb;
    return ((u32)Q_stricmp(sa, sb) >> 31) != 0;
}

// @decomp va=0x140212200 symbol=StrObj_LessNullSafe status=cleaned name=sub_140212200 subsys=engine_core
extern "C" DECOMP_NOINLINE bool StrObj_LessNullSafe(StrObj** a, StrObj** b)
{
    const char* sb = (*b)->vtbl->GetString(*b);
    const char* sa = (*a)->vtbl->GetString(*a);
    if (!sa)
        return false;
    if (!sb)
        return true;
    return ((u32)Q_stricmp(sa, sb) >> 31) != 0;
}

// @decomp va=0x14023c980 symbol=Engine_CmdSetIndex99 status=cleaned name=sub_14023c980 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdSetIndex99(const CmdArgs* args)
{
    if (args->argc < 2)
        return;
    char* end = 0;
    const char* arg = args->argv[1];
    s64 val = strtol(arg, &end, 10);
    if (arg != end && (u64)val <= 99)
        g_Engine.vtbl->Fn150(&g_Engine, (s32)val);
}

struct Item16
{
    u8 b[16];
    static DECOMP_FORCEINLINE void* operator new[](size_t n)
    {
        IMemAlloc* m = GetMemAlloc();
        return m->vtbl->Alloc(m, n);
    }
};

// @decomp va=0x1401fb660 symbol=SquareBuf_Alloc status=cleaned name=sub_1401fb660 subsys=engine_core
extern "C" DECOMP_NOINLINE void SquareBuf_Alloc(SquareBuf* self, s32 dim)
{
    self->dim = dim;
    s32 count = dim * dim * 6;
    self->data = new Item16[count];
}

// @decomp va=0x14022f930 symbol=Engine_CmdSetLimits status=cleaned name=sub_14022f930 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdSetLimits(const CmdArgs* args)
{
    s32 a = (args->argc < 2) ? 10000 : atoi(args->argv[1]);
    s32 b = (args->argc < 3) ? 1 : atoi(args->argv[2]);
    g_CmdParam_22f930 = a;
    g_pCmdObj_22f930 = g_CmdObjData_22f930;
    sub_140467e60(b);
    sub_140469280();
}

// @decomp va=0x14025d1e0 symbol=CallbackObj_Notify status=cleaned name=sub_14025d1e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CallbackObj_Notify(CallbackObj* self, s32 idx, void** outVal)
{
    if (!outVal)
        return;
    g_Engine.vtbl->Fn58(&g_Engine, -1, 0);
    self->field24 = self->field20;
    if (self->cb)
    {
        void* val = *outVal;
        void* p = sub_14025d0f0(self, idx);
        self->cb(self->ctx, self, idx, p, val);
    }
}

// @decomp va=0x14022f030 symbol=CNetConsoleMgr_OnSocketAccepted status=cleaned name=CNetConsoleMgr__OnSocketAccepted subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetConsoleMgr_OnSocketAccepted(NetConsoleMgr* self, void* sock, void* unused, NetConsoleClient** outClient)
{
    (void)unused;
    IMemAlloc* m = GetMemAlloc();
    NetConsoleClient* client = (NetConsoleClient*)m->vtbl->Alloc(m, 0x810);
    if (client)
    {
        client->state = 0;
        client->flag80c = 0;
        client->flag80d = 0;
        client->sock = sock;
    }
    if (!self->flag169)
        client->flag80c = 1;
    *outClient = client;
}

// @decomp va=0x1401c7f70 symbol=TextStream_WriteU16 status=cleaned name=sub_1401c7f70 subsys=engine_core
extern "C" DECOMP_NOINLINE void TextStream_WriteU16(u16 val, TextStream* s)
{
    if ((s->flags & 1) != 0 && s->pos != 0 && s->base[s->pos - s->startPos - 1] == '\n')
        sub_1401c7e70(s);
    sub_1401c8240(s, (u8)(val & 0xff));
    if ((s->flags & 1) != 0 && s->pos != 0 && s->base[s->pos - s->startPos - 1] == '\n')
        sub_1401c7e70(s);
    sub_1401c8240(s, (u8)(val >> 8));
}

// @decomp va=0x1402695e0 symbol=SmallStrVec_Append status=cleaned name=sub_1402695e0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 SmallStrVec_Append(SmallStrVec* self, const StrRef* src)
{
    s32 idx = self->count;
    SmallStrVec_GrowOne(self);
    SmallStrEntry* slot = self->base + idx;
    slot->q[0] = 0;
    slot->q[1] = 0;
    slot->q[2] = 0;
    slot->q[3] = 0;
    const char* s = (src->cap == 0) ? "" : src->ptr;
    size_t len = s ? (strlen(s) + 1) : 0;
    sub_14047fa30(slot, s, len);
    return idx;
}

// @decomp va=0x1402672a0 symbol=Net_CloseAllSockets status=cleaned name=sub_1402672a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Net_CloseAllSockets()
{
    for (s32 i = 0; i < g_SockCount_2672a0; ++i)
    {
        if (g_pSocks_2672a0[i].active)
        {
            if (g_pSocks_2672a0[i].sockA)
            {
                if (closesocket((UINT_PTR)(s64)g_pSocks_2672a0[i].sockA) == -1)
                    g_LastSockErr_2672a0 = WSAGetLastError();
            }
            if (g_pSocks_2672a0[i].sockB)
            {
                if (closesocket((UINT_PTR)(s64)g_pSocks_2672a0[i].sockB) == -1)
                    g_LastSockErr_2672a0 = WSAGetLastError();
            }
            g_pSocks_2672a0[i].active = 0;
            g_pSocks_2672a0[i].flag04 = 0;
            g_pSocks_2672a0[i].sockA = 0;
            g_pSocks_2672a0[i].sockB = 0;
        }
    }
    EnterCriticalSection(&g_SockLock_2672a0);
    for (s32 i = 0; i < g_ExtraSockCount_2672a0; ++i)
    {
        if (g_pExtraSocks_2672a0[i].sock)
        {
            if (closesocket((UINT_PTR)(s64)g_pExtraSocks_2672a0[i].sock) == -1)
                g_LastSockErr_2672a0 = WSAGetLastError();
        }
    }
    g_ExtraSockCount_2672a0 = 0;
    LeaveCriticalSection(&g_SockLock_2672a0);
}
