// Source Engine: CClient::ConnectionStart registers client-side net message handlers on a netchan.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

struct IMemAlloc
{
    void* vtable;
};

struct NetMessageBase
{
    void* vtable;       // 0x00
    u32 m_nGroup;       // 0x08
    bool m_bReliable;   // 0x0c
    u8 pad0d[3];        // 0x0d
    void* m_pNetChan;   // 0x10
    void* m_pHandler;   // 0x18
};

struct EmbeddedMsgBuffer
{
    u64 m_pData;        // 0x00
    u8 m_bFlag;         // 0x08
    u8 pad09[7];        // 0x09
    u64 m_nCapacity;    // 0x10 (-1)
    u64 m_nUnknown;     // 0x18
    u8 pad20[0x20];     // 0x20
    u64 m_pSubData;     // 0x40
    u32 m_nCount;       // 0x48
    u32 m_nAlloc;       // 0x4c (-1)
    u32 m_nFlags;       // 0x50
    u8 m_bMode0;        // 0x54
    u8 m_bMode1;        // 0x55
    u8 pad56[2];        // 0x56
    u64 m_pExtra;       // 0x58

    void Init()
    {
        m_bFlag = 0;
        m_pData = 0;
        m_nCapacity = ~0ull;
        m_nUnknown = 0;
        m_pSubData = 0;
        m_nCount = 0;
        m_nAlloc = ~0u;
        m_nFlags = 0;
        m_bMode0 = 0;
        m_bMode1 = 1;
        m_pExtra = 0;
    }
};

struct Msg428 : NetMessageBase { u64 m_pField20; u8 pad28[0x400]; };
struct Msg40 : NetMessageBase { u64 m_p20; u64 m_p28; u64 m_p30; u32 m_n38; u32 pad3c; };
struct MsgB0 : NetMessageBase { u8 pad20[8]; u8 m_b28; u8 pad29[0x3f]; u8 m_b68; u8 pad69[0x1f]; u64 m_p88; u8 m_b90; u8 m_b91; u8 pad92[0x1e]; };
struct Msg88 : NetMessageBase { u8 pad20[8]; EmbeddedMsgBuffer m_buf; };
struct Msg28 : NetMessageBase { u64 m_p20; };
struct Msg130 : NetMessageBase { u8 pad20[0x110]; };
struct Msg90A : NetMessageBase { u8 pad20[0x10]; EmbeddedMsgBuffer m_buf; };
struct Msg90B : NetMessageBase { u8 pad20[8]; EmbeddedMsgBuffer m_buf; u64 m_p88; };
struct Msg98 : NetMessageBase { u8 pad20[8]; EmbeddedMsgBuffer m_buf; u8 pad88[0x10]; };
struct Msg230 : NetMessageBase { u8 pad20[0x210]; };
struct Msg20 : NetMessageBase {};
struct Msg430 : NetMessageBase { u8 pad20[0x410]; };
struct Msg48 : NetMessageBase { u64 m_p20; u64 m_p28; u64 m_p30; u64 m_p38; u32 m_n40; u32 pad44; };
struct Msg120 : NetMessageBase { u8 pad20[0x100]; };
struct Msg30 : NetMessageBase { u8 pad20[0x10]; };
struct Msg128 : NetMessageBase { u8 pad20[0x108]; };
struct Msg28Alt { void* vtable; u32 m_nGroup; bool m_bReliable; u8 pad0d[3]; void* m_pNetChan; void* m_p18; void* m_pHandler; };
struct Msg130B : NetMessageBase { u64 m_p20; u8 pad28[0x108]; };
struct MsgA0 : NetMessageBase { u8 pad20[0x80]; };

extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void RegisterNetMsg_140263430(void* netchan, void* msg);
extern "C" void* memset_14119FFD0(void* dst, int val, size_t size);

extern "C" u8 g_Vtbl_141344810;
extern "C" u8 g_Vtbl_141329B60;
extern "C" u8 g_Vtbl_141344CE0;
extern "C" u8 g_Vtbl_14133C5A0;
extern "C" u8 g_Vtbl_14133E220;
extern "C" u8 g_Vtbl_141344140;
extern "C" u8 g_Vtbl_14133F8D0;
extern "C" u8 g_Vtbl_14132B380;
extern "C" u8 g_Vtbl_141349068;
extern "C" u8 g_Vtbl_141348E58;
extern "C" u8 g_Vtbl_141344A48;
extern "C" u8 g_Vtbl_141344968;
extern "C" u8 g_Vtbl_141348DD0;
extern "C" u8 g_Vtbl_141348F88;
extern "C" u8 g_Vtbl_141344DD8;
extern "C" u8 g_Vtbl_14132A118;
extern "C" u8 g_Vtbl_141329D90;
extern "C" u8 g_Vtbl_1413529B8;
extern "C" u8 g_Vtbl_14133BA48;
extern "C" u8 g_Vtbl_14133DB28;
extern "C" u8 g_Vtbl_14133DB98;
extern "C" u8 g_Vtbl_141348FF8;

typedef void* (*AllocFn)(IMemAlloc*, size_t);

template <typename T>
static FORCEINLINE T* AllocMsg()
{
    IMemAlloc* alloc = g_Global_14D40B538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_140462930();
        g_Global_14D40B538 = alloc;
    }
    void* mem = reinterpret_cast<AllocFn>(reinterpret_cast<void**>(alloc->vtable)[1])(alloc, sizeof(T));
    if (sizeof(T) > 0x48)
        memset_14119FFD0(mem, 0, sizeof(T));
    else
        memset(mem, 0, sizeof(T));
    return reinterpret_cast<T*>(mem);
}

// @decomp va=0x1403058c0 symbol=CClient_ConnectionStart_1403058C0 status=cleaned name=CClient::ConnectionStart subsys=network
extern "C" DECOMP_NOINLINE void CClient_ConnectionStart_1403058C0(u8* self, void* netchan)
{
    {
        Msg428* m = AllocMsg<Msg428>();
        if (m)
        {
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141344810;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
            m->m_pField20 = 0;
            m->m_pHandler = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = self ? (self + 8) : nullptr;
        RegisterNetMsg_140263430(netchan, m);
    }

    void* handler = self ? (self + 8) : nullptr;

    {
        Msg40* m = AllocMsg<Msg40>();
        if (m)
        {
            m->m_bReliable = true;
            _WriteBarrier();
            m->vtable = &g_Vtbl_141329B60;
            _WriteBarrier();
            m->m_pNetChan = nullptr;
            m->m_p20 = 0;
            m->m_p28 = 0;
            m->m_p30 = 0;
            m->m_n38 = 0;
            m->m_pHandler = nullptr;
            m->m_nGroup = 2;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        MsgB0* m = AllocMsg<MsgB0>();
        if (m)
        {
            m->m_bReliable = true;
            _WriteBarrier();
            m->vtable = &g_Vtbl_141344CE0;
            _WriteBarrier();
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
            m->m_pHandler = nullptr;
            m->m_b28 = 0;
            m->m_b68 = 0;
            m->m_b90 = 0;
            m->m_b91 = 0;
            m->m_p88 = 0;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg88* m = AllocMsg<Msg88>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133C5A0;
            m->m_pNetChan = nullptr;
            m->m_buf.Init();
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg28* m = AllocMsg<Msg28>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133E220;
            m->m_pNetChan = nullptr;
            m->m_bReliable = false;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg130* m = AllocMsg<Msg130>();
        if (m)
        {
            memset_14119FFD0(m, 0, sizeof(Msg130));
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141344140;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg90A* m = AllocMsg<Msg90A>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133F8D0;
            m->m_pNetChan = nullptr;
            m->m_buf.Init();
            m->m_bReliable = false;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg90B* m = AllocMsg<Msg90B>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14132B380;
            m->m_pNetChan = nullptr;
            m->m_buf.Init();
            m->m_bReliable = false;
            m->m_p88 = 0;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg98* m = AllocMsg<Msg98>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_141349068;
            m->m_pNetChan = nullptr;
            m->m_buf.Init();
            m->m_bReliable = false;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg230* m = AllocMsg<Msg230>();
        if (m)
        {
            memset_14119FFD0(m, 0, sizeof(Msg230));
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141348E58;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg28* m = AllocMsg<Msg28>();
        if (m)
        {
            memset(&m->m_nGroup, 0, 8);
            memset(&m->m_pHandler, 0, 16);
            _WriteBarrier();
            m->vtable = &g_Vtbl_141344A48;
            _WriteBarrier();
            m->m_bReliable = true;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg20* m = AllocMsg<Msg20>();
        if (m)
        {
            memset(&m->m_nGroup, 0, 8);
            memset(&m->m_pHandler, 0, 8);
            _WriteBarrier();
            m->vtable = &g_Vtbl_141344968;
            _WriteBarrier();
            m->m_bReliable = true;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg430* m = AllocMsg<Msg430>();
        if (m)
        {
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141348DD0;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg48* m = AllocMsg<Msg48>();
        if (m)
        {
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141348F88;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
            u64* sub = &m->m_p20;
            if (sub)
                memset(sub, 0, 8);
            m->m_p28 = 0;
            m->m_p30 = 0;
            m->m_p38 = 0;
            m->m_n40 = 0;
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg120* m = AllocMsg<Msg120>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_141344DD8;
            m->m_pNetChan = nullptr;
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg30* m = AllocMsg<Msg30>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14132A118;
            m->m_pNetChan = nullptr;
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg128* m = AllocMsg<Msg128>();
        if (m)
        {
            memset_14119FFD0(m, 0, sizeof(Msg128));
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_141329D90;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg28Alt* m = AllocMsg<Msg28Alt>();
        if (m)
        {
            m->m_bReliable = true;
            m->vtable = &g_Vtbl_1413529B8;
            m->m_nGroup = 0;
            m->m_pNetChan = nullptr;
            m->m_p18 = nullptr;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg88* m = AllocMsg<Msg88>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133BA48;
            m->m_pNetChan = nullptr;
            m->m_buf.Init();
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg130B* m = AllocMsg<Msg130B>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133DB28;
            m->m_pNetChan = nullptr;
            m->m_bReliable = true;
            m->m_p20 = 0;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        MsgA0* m = AllocMsg<MsgA0>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_14133DB98;
            m->m_pNetChan = nullptr;
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }

    {
        Msg28* m = AllocMsg<Msg28>();
        if (m)
        {
            m->m_nGroup = 0;
            m->vtable = &g_Vtbl_141348FF8;
            m->m_pNetChan = nullptr;
            m->m_bReliable = true;
        }
        else
        {
            m = nullptr;
        }
        m->m_pHandler = handler;
        RegisterNetMsg_140263430(netchan, m);
    }
}
