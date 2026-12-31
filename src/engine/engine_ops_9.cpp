// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "tier0/memalloc_init.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstring>
#include <cstdarg>

// --- Merged from engine_ops_28.cpp ---
namespace ag_u0 {
// Engine RBTree RemoveAll and per-node buffer cleanup twin.

namespace AgW2jEngTwinsC
{

struct Node
{
    int left, right, parent, tag;
    void* data;
    s64 capacity;
    s64 grow;
    s64 count;
};
static_assert(sizeof(Node) == 0x30, "Node size");

struct Tree
{
    bool (*less)(const void*, const void*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};

extern "C" Node* TreeLinks_14026B570(Tree*, int);

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

} // namespace AgW2jEngTwinsC

using namespace AgW2jEngTwinsC;

// @decomp va=0x14026b460 symbol=Tree_RemoveAll_14026B460 status=cleaned name=Tree_RemoveAll_14026B460 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RemoveAll_14026B460(Tree* tree)
{
    if (tree->last == -1)
        return;

    int index = 0;
    index = u32(index) >= u32(tree->capacity) ? -1 : index;
    while (index != -1)
    {
        if (u32(index) < u32(tree->capacity) && index <= tree->last && TreeLinks_14026B570(tree, index)->left != index)
        {
            Node& node = tree->nodes[index];
            node.count = 0;
            if (node.grow >= 0)
            {
                void* data = node.data;
                if (data)
                {
                    Allocator* allocator = g_Allocator_14D40B538;
                    if (!allocator)
                    {
                        allocator = CreateAllocator_140462930();
                        data = node.data;
                        g_Allocator_14D40B538 = allocator;
                    }
                    allocator->ops->free(allocator, data);
                    node.data = nullptr;
                }
                node.capacity = 0;
            }
            reinterpret_cast<Node*>(reinterpret_cast<u64>(tree->nodes) + sizeof(Node) * index)->right = tree->freeHead;
            tree->nodes[index].left = index;
            tree->freeHead = index;
        }
        if (index == tree->last)
            break;
        int next = index + 1;
        index = u32(next) < u32(tree->capacity) ? next : -1;
    }
    tree->root = -1;
    tree->count = 0;
}
} // namespace ag_u0

// --- Merged from engine_ops_29.cpp ---
namespace ag_u1 {
// Source Engine: Engine core version string query and hash map slot accessor.

// =============================================================================
// 0x1401ff470 CEngineClient::vfunc_329
// =============================================================================
struct ConVarInt329
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

extern u8 g_bGameVersionLoaded;       // 0x14c119b84
extern char g_szGameVersion[128];     // 0x16710a2b0
extern ConVarInt329* g_cvSpinnerDebug;// 0x14232e648
extern "C" bool __fastcall Engine_ReadVersionFile(const char* filename, char* outBuf, s32 bufSize); // 0x140344830

// @decomp va=0x1401ff470 symbol=CEngineClient_vfunc_329 status=cleaned name=CEngineClient::vfunc_329 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall CEngineClient_vfunc_329(void* /*self*/)
{
    if (!g_bGameVersionLoaded)
    {
        g_bGameVersionLoaded = 1;
        if (!Engine_ReadVersionFile("gameversion.txt", g_szGameVersion, 128))
            strcpy(g_szGameVersion, "(dev)");
        if (g_cvSpinnerDebug->value)
            strcat(g_szGameVersion, " - spinner_debug_info");
    }
    return g_szGameVersion;
}

// =============================================================================
// 0x1401efa00 HashMap_FindValueIfType3
// =============================================================================
struct HashMapSlot
{
    u8 pad00[0x10];
    u8 value[0x0e]; // +0x10
    u16 type;       // +0x1e
};

struct HashMapObj
{
    u32 count;      // +0x00
    u32 pad04;      // +0x04
    u64 basePtr;    // +0x08 (low 48 bits)
};

extern "C" HashMapSlot** __fastcall HashMap_FindSlot(HashMapObj* self, HashMapSlot** outIt, const void* key); // 0x1401f0ec0

// @decomp va=0x1401efa00 symbol=HashMap_FindValueIfType3 status=cleaned name=sub_1401efa00 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall HashMap_FindValueIfType3(HashMapObj* self, const void* key)
{
    HashMapSlot* it;
    HashMap_FindSlot(self, &it, key);
    HashMapSlot* end = (HashMapSlot*)((self->basePtr & 0xffffffffffffull) + ((u64)self->count << 5));
    if (it == end || it->type != 3)
        return nullptr;
    return it->value;
}
} // namespace ag_u1

// --- Merged from engine_ops_3.cpp ---
namespace ag_u2 {
// Source Engine: Core string comparators, command handlers, vector append, stream output, and socket cleanup.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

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
        m = MemAlloc_CreateAs<IMemAlloc>();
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
} // namespace ag_u2

// --- Merged from engine_ops_30.cpp ---
namespace ag_u3 {
// Source Engine: Engine core utility, UTF-8 encoding, hashing, key bindings, and client helpers.

// =============================================================================
// 0x1404725d0 - 8-byte table hash (16-bit result)
// =============================================================================
extern const u32 g_HashTable256[256]; // 0x141314aa0

// @decomp va=0x1404725d0 symbol=Hash8_Table16 status=cleaned name=sub_1404725d0 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 __fastcall Hash8_Table16(const u32* data)
{
    u32 d0 = data[0];
    u32 d1 = data[1];
    u32 h = g_HashTable256[(d0 >> 8) & 0xff];
    h = g_HashTable256[h ^ (d0 >> 24)];
    h = g_HashTable256[(h ^ (d0 >> 16)) & 0xff];
    h = g_HashTable256[(h ^ (d0 >> 8)) & 0xff];
    h = g_HashTable256[h ^ (d0 & 0xff)];
    h = g_HashTable256[h ^ (d1 >> 24)];
    h = g_HashTable256[(h ^ (d1 >> 16)) & 0xff];
    u32 h1 = g_HashTable256[(h ^ (d1 >> 8)) & 0xff];
    u32 h0 = g_HashTable256[h1 ^ (d1 & 0xff)];
    return (h1 << 8) | h0;
}

// =============================================================================
// 0x1401f3300 - Encode Unicode code point as UTF-8 into cursor buffer
// =============================================================================
struct Utf8OutCursor
{
    u8* base;
    u8* cur; // +0x08
};

// @decomp va=0x1401f3300 symbol=Utf8_EncodeCodePoint status=cleaned name=sub_1401f3300 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall Utf8_EncodeCodePoint(Utf8OutCursor* out, u32 cp)
{
    if (cp <= 0x7f)
    {
        *out->cur++ = (u8)cp;
    }
    else if (cp <= 0x7ff)
    {
        *out->cur++ = (u8)(0xc0 | (cp >> 6));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
    else if (cp <= 0xffff)
    {
        *out->cur++ = (u8)(0xe0 | (cp >> 12));
        *out->cur++ = (u8)(0x80 | ((cp >> 6) & 0x3f));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
    else
    {
        *out->cur++ = (u8)(0xf0 | (cp >> 18));
        *out->cur++ = (u8)(0x80 | ((cp >> 12) & 0x3f));
        *out->cur++ = (u8)(0x80 | ((cp >> 6) & 0x3f));
        *out->cur++ = (u8)(0x80 | (cp & 0x3f));
    }
}

// =============================================================================
// 0x1401e1740 - CScriptLib::vfunc_0
// =============================================================================
struct ScriptLibObj
{
    u8 pad00[0x29];
    u8 flags; // +0x29
};

struct IScriptSubSys
{
    u8 pad00[0x08];
    struct Vtbl {
        u8 pad00[0x70];
        bool (__fastcall *Query)(void* self, void* a2, void* a3, ScriptLibObj* obj, void* a5, void* a6, void* a7);
    }* vtbl;
};

extern IScriptSubSys* g_pScriptSubSys; // 0x14d40b390

// @decomp va=0x1401e1740 symbol=CScriptLib_vfunc_0 status=cleaned name=CScriptLib::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool __fastcall CScriptLib_vfunc_0(void* /*self*/, void* a2, ScriptLibObj* obj, bool enable)
{
    IScriptSubSys* sub = (IScriptSubSys*)((u8*)g_pScriptSubSys + 8);
    auto vtbl = *(IScriptSubSys::Vtbl**)sub;
    if (!vtbl->Query(sub, a2, nullptr, obj, nullptr, nullptr, nullptr))
        return false;
    if (enable)
    {
        obj->flags |= 1;
        obj->flags |= 4;
    }
    else
    {
        obj->flags &= ~1;
        obj->flags &= ~4;
    }
    return true;
}

// =============================================================================
// 0x1402af6e0 - Schedule job callback on flag transition
// =============================================================================
struct JobQueueSlot
{
    u8  pad00[8];
    u8* base;    // +0x08
    u32 offset;  // +0x10
};

struct JobTarget2af6e0
{
    u8 pad00[0x10b];
    u8 flags; // +0x10b
};

extern void (__fastcall *g_pfnJobCallback)(void*);                  // 0x1402af4a0
extern void (__fastcall *g_pfnJobQueueOwner)(void*);                // 0x1402a0370
extern JobQueueSlot* (__fastcall *g_pfnAllocJob)(void*, s32, s32);  // 0x14c1df318
extern void (__fastcall *g_pfnSubmitJob)(s32);                      // 0x14c1df328

// @decomp va=0x1402af6e0 symbol=JobTarget_Schedule status=cleaned name=sub_1402af6e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall JobTarget_Schedule(JobTarget2af6e0* self)
{
    if (!(self->flags & 2))
        return;
    self->flags = (self->flags & ~2) | 1;
    JobQueueSlot* slot = g_pfnAllocJob((void*)&g_pfnJobQueueOwner, 16, 7);
    void** payload = (void**)(slot->base + slot->offset);
    payload[0] = (void*)&g_pfnJobCallback;
    payload[1] = self;
    g_pfnSubmitJob(16);
}

// =============================================================================
// 0x140474f90 - KeyValues::SetColor
// =============================================================================
struct Color4Bytes { u8 r, g, b, a; };

struct KeyValues474
{
    u8 pad00[0x18];
    u8 color[4]; // +0x18
    u8 pad1c[0x0c];
    u8 type;     // +0x28
};

extern "C" KeyValues474* __fastcall KeyValues_FindKey(void* self, const char* name, bool create); // 0x1404744e0

// @decomp va=0x140474f90 symbol=KeyValues_SetColor status=cleaned name=sub_140474f90 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall KeyValues_SetColor(void* self, const char* name, Color4Bytes c)
{
    KeyValues474* kv = KeyValues_FindKey(self, name, true);
    if (kv)
    {
        kv->type = 6;
        kv->color[0] = c.r;
        kv->color[1] = c.g;
        kv->color[2] = c.b;
        kv->color[3] = c.a;
    }
}

// =============================================================================
// 0x140203e10 - CEngineClient::vfunc_48
// =============================================================================
struct RenderItem58
{
    u8  pad00[0x48];
    u16 id;    // +0x48
    u8  pad4a[6];
    void* ptr; // +0x50
};

struct RenderList203
{
    u8 pad00[0x160];
    RenderItem58* items; // +0x160
    s32 count;           // +0x168
};

extern RenderList203* g_pRenderList203; // 0x141740d58

// @decomp va=0x140203e10 symbol=CEngineClient_vfunc_48 status=cleaned name=CEngineClient::vfunc_48 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_48(void* /*self*/, s32 id, void* ptr)
{
    s32 n = g_pRenderList203->count;
    for (s32 i = 0; i < n; ++i)
    {
        if (g_pRenderList203->items[i].id == id)
            g_pRenderList203->items[i].ptr = ptr;
    }
}

// =============================================================================
// 0x140204340 - CGameUIFuncs::GetBindingForButtonCode
// =============================================================================
extern const char* g_ButtonBindings[310][5]; // 0x160676ee0
extern const char g_szEmpty204[];            // 0x141324120

// @decomp va=0x140204340 symbol=CGameUIFuncs_GetBindingForButtonCode status=cleaned name=CGameUIFuncs::GetBindingForButtonCode subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall CGameUIFuncs_GetBindingForButtonCode(
    void* /*self*/, s32 code, s32 slot)
{
    if (code < 0 || code > 0x135)
        return g_szEmpty204;
    const char* s = g_ButtonBindings[code][slot];
    return s ? s : g_szEmpty204;
}

// =============================================================================
// 0x140241f00 - Get button binding string
// =============================================================================
// @decomp va=0x140241f00 symbol=Key_GetBinding status=cleaned name=sub_140241f00 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall Key_GetBinding(s32 code, s32 slot)
{
    if (code < 0 || code > 0x135)
        return g_szEmpty204;
    const char* s = g_ButtonBindings[code][slot];
    if (!s)
        return g_szEmpty204;
    return s;
}

// =============================================================================
// 0x1401ff960 - CEngineClient::vfunc_351
// =============================================================================
struct IEngineSlotMgr202
{
    u8 pad00[0x28];
    s32 (__fastcall *GetActiveSlot)(void* self);
};

extern struct { IEngineSlotMgr202* vtbl; } g_EngineSlotMgr202; // 0x14180a080
extern s64 g_SlotFieldOffsets351[];                            // 0x1635172f0
extern u8  g_SlotBase351[];                                    // 0x14180a3d8

static inline s64 ResolveSlotIdx351(s32 slotIdx)
{
    if (slotIdx == -1)
        return g_EngineSlotMgr202.vtbl->GetActiveSlot(&g_EngineSlotMgr202);
    return slotIdx;
}

// @decomp va=0x1401ff960 symbol=CEngineClient_vfunc_351 status=cleaned name=CEngineClient::vfunc_351 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CEngineClient_vfunc_351(void* /*self*/, s32 slotIdx, s64 fieldIdx)
{
    s64 slotOff = ResolveSlotIdx351(slotIdx) * 0x34a28;
    s64 fieldOff = g_SlotFieldOffsets351[fieldIdx * 4];
    return g_SlotBase351 + slotOff + fieldOff;
}
} // namespace ag_u3

// --- Merged from engine_ops_31.cpp ---
namespace ag_u4 {
// Source Engine: Engine core COM query and Origin checkout helpers.

struct ConVarIntB3 { u8 pad00[0x6c]; s32 value; };

// =============================================================================
// 0x1402a4510 - MonitorDeviceChanges::QueryInterface
// =============================================================================
struct ComGuid { u64 lo; u64 hi; };
extern const ComGuid g_IID_IUnknown2a4; // 0x1412ecc90
extern const ComGuid g_IID_Monitor2a4;  // 0x14133c240

// @decomp va=0x1402a4510 symbol=MonitorDeviceChanges_QueryInterface status=cleaned name=MonitorDeviceChanges::QueryInterface subsys=engine_core
extern "C" DECOMP_NOINLINE HRESULT __fastcall MonitorDeviceChanges_QueryInterface(
    void* self, const ComGuid* riid, void** ppv)
{
    if (IsEqualGUID(*(const GUID*)&g_IID_IUnknown2a4, *(const GUID*)riid) ||
        IsEqualGUID(*(const GUID*)&g_IID_Monitor2a4, *(const GUID*)riid))
    {
        typedef void (__fastcall* AddRefFn)(void*);
        (*(AddRefFn**)self)[0x08 / 8](self);
        *ppv = self;
        return 0;
    }
    *ppv = nullptr;
    return (HRESULT)0x80004002;
}

// =============================================================================
// 0x140202760 - CEngineClient::vfunc_35 (OriginShowCheckoutUI)
// =============================================================================
extern const char** g_pOfferStrings202;   // 0x160697a80
extern void* g_pOriginCtx202;             // 0x1634f16b0
extern s32 g_OriginLastStatus202;         // 0x1634f16a8
extern ConVarIntB3* g_pOriginCvA202;      // 0x141871ad8
extern ConVarIntB3* g_pOriginCvB202;      // 0x141871d58
extern const char g_szOriginFmt202[];     // 0x14134c208
extern "C" s32 __fastcall OriginShowCheckoutUI(void* ctx, const char** offers, s32 count, s32 a4, void* a5); // 0x1410a3db0
extern "C" void __fastcall Origin_LogError202(const char* fmt, const char* fn, s32 code); // 0x140234980

// @decomp va=0x140202760 symbol=CEngineClient_vfunc_35 status=cleaned name=CEngineClient::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_35(void* /*self*/, s32 offerIdx)
{
    const char* offer = g_pOfferStrings202[offerIdx];
    if (!offer[0])
        return;
    const char* offers[1];
    offers[0] = offer;
    s32 err = OriginShowCheckoutUI(g_pOriginCtx202, offers, 1, 0, nullptr);
    if (err && g_pOriginCvA202->value != 0)
    {
        g_OriginLastStatus202 = err;
        if (g_pOriginCvB202->value != 0)
            Origin_LogError202(g_szOriginFmt202, "OriginShowCheckoutUI", err);
    }
}

// =============================================================================
// 0x14046f1d0 - Compact slice list into 0x2000-byte scratch and copy back
// =============================================================================
struct Slice46f { u64 pad00; u64 off; u64 len; u64 pad18; u64 pad20; Slice46f* next; };
struct SliceArena46f { u8 data[0x2000]; u64 used; u8 pad2008[0x18]; Slice46f* head; };

// @decomp va=0x14046f1d0 symbol=SliceArena_Compact status=cleaned name=sub_14046f1d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall SliceArena_Compact(SliceArena46f* self)
{
    u8 scratch[0x2000];
    self->used = 0;
    for (Slice46f* s = self->head; s; s = s->next)
    {
        u64 dstOff = self->used;
        memcpy(scratch + dstOff, self->data + s->off, s->len);
        s->off = dstOff;
        self->used += s->len;
    }
    memcpy(self->data, scratch, self->used);
}
} // namespace ag_u4

// --- Merged from engine_ops_32.cpp ---
namespace ag_u5 {
// Engine Core: Realloc-and-zero and lazy critical-section initialization.

struct IMemAlloc_eng_w6e {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
    virtual size_t GetSize(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_eng_w6e* g_pMemAlloc;                               // 0x14d40b538
    IMemAlloc_eng_w6e* __cdecl CreateGlobalMemAlloc();                   // 0x140462930
    void* __fastcall Heap_Realloc_w6e(void* ptr, size_t newSize);        // 0x140461330
    __declspec(dllimport) s32 __stdcall InitializeCriticalSectionAndSpinCount(void* cs, u32 spin); // 0x1412969b8
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs); // 0x1412969c0
}

// @decomp va=0x140461420 symbol=Engine_ReallocZero_w6e status=cleaned name=sub_140461420 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall Engine_ReallocZero_w6e(void* ptr, size_t newSize)
{
    size_t oldSize;
    if (!ptr)
    {
        oldSize = 0;
    }
    else
    {
        IMemAlloc_eng_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        oldSize = pAlloc->GetSize(ptr);
    }
    void* out = Heap_Realloc_w6e(ptr, newSize);
    if (out && oldSize < newSize)
        memset((u8*)out + oldSize, 0, newSize - oldSize);
    return out;
}

// @decomp va=0x1404652a0 symbol=Engine_LazyInitAndLockCS_w6e status=cleaned name=sub_1404652a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void** __fastcall Engine_LazyInitAndLockCS_w6e(void** out, void** slot)
{
    if (!*slot)
    {
        IMemAlloc_eng_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        void* cs = pAlloc->Alloc(0x28);
        if (cs)
            InitializeCriticalSectionAndSpinCount(cs, 0xfa0);
        else
            cs = nullptr;
        _InterlockedCompareExchangePointer((void* volatile*)slot, cs, nullptr);
    }
    void* p = *slot;
    *out = p;
    EnterCriticalSection(p);
    return out;
}
} // namespace ag_u5

// --- Merged from engine_ops_4.cpp ---
namespace ag_u6 {
// Source Engine: Engine core string append, collision map reset, buffer entry writers, and log channel dispatch.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

struct EngineString
{
    union
    {
        char buf[16];
        char* ptr;
    };
    size_t size;   // +0x10
    size_t res;    // +0x18
};

struct CollisionVtbl
{
    void* pad00[26];
    void (__fastcall* Destroy)(void* self, void* model); // +0xd0
};

struct Collision
{
    CollisionVtbl* vtbl;
};

struct EngineBufSub
{
    u8 pad00[0x18];
    u8* cur;       // +0x18
    u8* end;       // +0x20
};

struct EngineLogMsg
{
    u64 pad00;
    s64 offset;    // +0x08
};

struct ScopedCSLock
{
    CRITICAL_SECTION* cs;
    DECOMP_FORCEINLINE ScopedCSLock(CRITICAL_SECTION* lock) : cs(lock) { EnterCriticalSection(cs); }
    DECOMP_FORCEINLINE ~ScopedCSLock() { LeaveCriticalSection(cs); }
};

extern s32 g_MapReferences_16073AE08;         // 0x16073ae08
extern s32 g_ModelCount_1634F14E8;            // 0x1634f14e8
extern void** g_Models_1634F14F0;             // 0x1634f14f0
extern Collision* g_Collision_14D40B328;      // 0x14d40b328
extern __m128i g_Bounds_1634F14B0[3];         // 0x1634f14b0
extern s32 g_NodeCount_1634F1500;             // 0x1634f1500
extern s32 g_SurfaceCount_1634F1490;          // 0x1634f1490
extern char g_MapName_1634F1430[];            // 0x1634f1430
extern void* g_ModelData_1634F14E0;           // 0x1634f14e0
extern void* g_MapData_1634F1638;             // 0x1634f1638

extern s32 g_LogLevel;                        // 0x141740d64
extern const char g_LogEmptyStr[];            // 0x141324120
extern CRITICAL_SECTION g_LogLock;            // 0x15fa75eb8
extern u8 g_LogRing1[];                       // 0x15fa851a8
extern u8 g_LogRing2[];                       // 0x15fa87840
extern u8 g_LogRing3[];                       // 0x15fa89ed8

extern "C" {
    void* AllocateAlignedBytes_1401E1650(size_t bytes);                                  // 0x1401e1650
    void  operator_delete_sized(void* ptr, size_t bytes);                        // 0x14117fcf0
    __declspec(noreturn) void ThrowStringTooLong();               // 0x1401e1700
    __declspec(noreturn) void EngineString_InvalidParameter_1411BABF4();               // 0x1411babf4

    void CM_ClearCollision();                                                // 0x140270210
    void EngineBuf_Grow(EngineBufSub* sub);                                  // 0x1401f33a0
    void Engine_LogAppend(void* ring, const char* msg, s32 zero, s32 neg1);  // 0x14046edf0
}

// @decomp va=0x1401e1300 symbol=EngineString_Assign status=cleaned name=sub_1401e1300 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineString* EngineString_Assign(EngineString* self, const char* ptr, size_t count)
{
    size_t oldRes = self->res;
    if (count <= oldRes)
    {
        char* dst = self->buf;
        if (oldRes >= 16)
            dst = self->ptr;
        self->size = count;
        memmove(dst, ptr, count);
        dst[count] = 0;
        return self;
    }

    static const size_t maxSize = 0x7fffffffffffffffULL;
    if (count > maxSize)
        ThrowStringTooLong();

    size_t newSize = count;
    size_t masked = newSize | 15;
    size_t newCap;
    if (masked > maxSize)
    {
        newCap = maxSize;
    }
    else
    {
        size_t half = oldRes >> 1;
        if (oldRes > maxSize - half)
            newCap = maxSize;
        else
        {
            size_t grown = oldRes + half;
            newCap = (masked < grown) ? grown : masked;
        }
    }

    char* newPtr = (char*)AllocateAlignedBytes_1401E1650(newCap + 1);
    self->size = newSize;
    self->res = newCap;
    memmove(newPtr, ptr, count);
    newPtr[count] = 0;
    if (oldRes >= 16)
    {
        char* oldPtr = self->ptr;
        size_t bytes = oldRes + 1;
        if (bytes >= 0x1000)
        {
            const uintptr_t userPtr = (uintptr_t)oldPtr;
            const uintptr_t containerPtr = ((uintptr_t*)userPtr)[-1];
            bytes += 0x27;
            const uintptr_t backShift = userPtr - containerPtr;
            if (backShift < sizeof(void*) || backShift > 0x27)
                EngineString_InvalidParameter_1411BABF4();
            oldPtr = (char*)containerPtr;
        }
        operator_delete_sized(oldPtr, bytes);
    }
    self->ptr = newPtr;
    return self;
}

// @decomp va=0x1401e1410 symbol=EngineString_Append status=cleaned name=sub_1401e1410 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineString* EngineString_Append(EngineString* self, const char* ptr, size_t count)
{
    size_t oldSize = self->size;
    size_t oldRes = self->res;
    if (count <= oldRes - oldSize)
    {
        self->size = oldSize + count;
        char* dst = self->buf;
        if (oldRes >= 16)
            dst = self->ptr;
        memmove(dst + oldSize, ptr, count);
        dst[oldSize + count] = '\0';
        return self;
    }

    static const size_t maxSize = 0x7fffffffffffffffULL;
    if (maxSize - oldSize < count)
        ThrowStringTooLong();

    size_t newSize = oldSize + count;
    size_t masked = newSize | 15;
    size_t newCap;
    if (masked > maxSize)
    {
        newCap = maxSize;
    }
    else
    {
        size_t half = oldRes >> 1;
        if (oldRes > maxSize - half)
            newCap = maxSize;
        else
        {
            size_t grown = oldRes + half;
            newCap = (masked < grown) ? grown : masked;
        }
    }

    char* newPtr = (char*)AllocateAlignedBytes_1401E1650(newCap + 1);
    self->size = newSize;
    self->res = newCap;
    if (oldRes >= 16)
    {
        char* oldPtr = self->ptr;
        memmove(newPtr, oldPtr, oldSize);
        memmove(newPtr + oldSize, ptr, count);
        newPtr[oldSize + count] = '\0';
        size_t bytes = oldRes + 1;
        if (bytes >= 0x1000)
        {
            const uintptr_t userPtr = (uintptr_t)oldPtr;
            const uintptr_t containerPtr = ((uintptr_t*)userPtr)[-1];
            bytes += 0x27;
            const uintptr_t backShift = userPtr - containerPtr;
            if (backShift < sizeof(void*) || backShift > 0x27)
                EngineString_InvalidParameter_1411BABF4();
            oldPtr = (char*)containerPtr;
        }
        operator_delete_sized(oldPtr, bytes);
        self->ptr = newPtr;
    }
    else
    {
        memmove(newPtr, self->buf, oldSize);
        memmove(newPtr + oldSize, ptr, count);
        newPtr[oldSize + count] = '\0';
        self->ptr = newPtr;
    }
    return self;
}

// @decomp va=0x140239540 symbol=CM_FreeMap status=cleaned name=CM_FreeMap subsys=engine_core
extern "C" DECOMP_NOINLINE void CM_FreeMap(bool force)
{
    if (!force && g_MapReferences_16073AE08 > 0)
        return;
    for (s32 i = 0; i < g_ModelCount_1634F14E8; ++i)
    {
        void*& model = g_Models_1634F14F0[i];
        if (model)
        {
            g_Collision_14D40B328->vtbl->Destroy(g_Collision_14D40B328, model);
            model = nullptr;
        }
    }
    g_ModelCount_1634F14E8 = 0;
    __m128 zeroPs = _mm_setzero_ps();
    _mm_store_si128(g_Bounds_1634F14B0 + 0, _mm_setzero_si128());
    _mm_store_si128(g_Bounds_1634F14B0 + 1, _mm_castps_si128(zeroPs));
    _mm_store_si128(g_Bounds_1634F14B0 + 2, _mm_setzero_si128());
    g_NodeCount_1634F1500 = 0;
    g_SurfaceCount_1634F1490 = 0;
    g_MapName_1634F1430[0] = '\0';
    g_ModelData_1634F14E0 = nullptr;
    g_MapData_1634F1638 = nullptr;
    CM_ClearCollision();
}

// @decomp va=0x1401f30c0 symbol=EngineBuf_WriteStringRef status=cleaned name=sub_1401f30c0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineBuf_WriteStringRef(u8* self, u64 ptr, u32 len)
{
    EngineBufSub* sub = (EngineBufSub*)(self + 0x20);
    if (sub->cur + 0x10 > sub->end)
        EngineBuf_Grow(sub);
    u8* p = sub->cur;
    sub->cur = p + 0x10;
    memset(p, 0, 0x10);
    *(u16*)(p + 0x0e) = 0x405;
    *(u64*)(p + 8) = (*(u64*)(p + 8) & 0xffff000000000000ULL) | ptr;
    *(u32*)(p + 0) = len;
    return true;
}

// @decomp va=0x1401f31a0 symbol=EngineBuf_WriteTag status=cleaned name=sub_1401f31a0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineBuf_WriteTag(u8* self, u8 tag)
{
    EngineBufSub* sub = (EngineBufSub*)(self + 0x20);
    if (sub->cur + 0x10 > sub->end)
        EngineBuf_Grow(sub);
    u8* p = sub->cur;
    sub->cur = p + 0x10;
    memset(p, 0, 0x10);
    *(u16*)(p + 0x0e) = (u16)(tag + 9);
    return true;
}

static DECOMP_FORCEINLINE void Engine_LogChannelImpl(u8* ring, s32 minLevel, EngineLogMsg* msg)
{
    if (g_LogLevel > minLevel)
    {
        const char* s = msg->offset ? ((const char*)msg + msg->offset + 0x10) : g_LogEmptyStr;
        ScopedCSLock lock(&g_LogLock);
        Engine_LogAppend(ring, s, 0, -1);
    }
}

// @decomp va=0x140212a90 symbol=Engine_LogChannel1 status=cleaned name=sub_140212a90 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel1(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing1, 1, msg);
}

// @decomp va=0x140212b00 symbol=Engine_LogChannel2 status=cleaned name=sub_140212b00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel2(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing2, 2, msg);
}

// @decomp va=0x140212b70 symbol=Engine_LogChannel3 status=cleaned name=sub_140212b70 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel3(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing3, 3, msg);
}
} // namespace ag_u6

// --- Merged from engine_ops_5.cpp ---
namespace ag_u7 {
// Source Engine: Engine core string cleanup, map material teardown, BSP lump reading,
// raw buffer detachment, COM_Parse tokenizer, hunk info query, and model material checks.

namespace
{
// ---------------------------------------------------------------------------
// Shared allocator interface (IMemAlloc)
// ---------------------------------------------------------------------------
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

struct IMemAllocAlt
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static DECOMP_FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* m = g_pMemAlloc_14D40B538;
    if (!m)
    {
        m = CreateMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = m;
    }
    return m;
}

static DECOMP_FORCEINLINE void FreeWithGlobalAlloc(void* data)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    reinterpret_cast<IMemAllocAlt*>(g_pMemAlloc_14D40B538)->Free(data);
}

// ---------------------------------------------------------------------------
// 0x1401e12a0: EngineString_Reset (std::string SSO reset & aligned dealloc)
// ---------------------------------------------------------------------------
struct EngineString
{
    union
    {
        char local[16];
        char* heap;
    };
    size_t length;
    size_t capacity;
};

extern "C" void SizedDelete_14117FCF0(void* ptr, size_t bytes);
extern "C" __declspec(noreturn) void InvalidParameter_1411BABF4();

static DECOMP_FORCEINLINE void DeallocateStringBuffer(void* ptr, size_t bytes)
{
    if (bytes >= 4096)
    {
        const uintptr_t userPtr = reinterpret_cast<uintptr_t>(ptr);
        const uintptr_t containerPtr = reinterpret_cast<uintptr_t*>(userPtr)[-1];
        bytes += 39;
        const uintptr_t backShift = userPtr - containerPtr;
        if (backShift < sizeof(void*) || backShift > 39)
            InvalidParameter_1411BABF4();
        ptr = reinterpret_cast<void*>(containerPtr);
    }
    SizedDelete_14117FCF0(ptr, bytes);
}

// ---------------------------------------------------------------------------
// 0x14024b750 / 0x14024bb50: Map material / render context cleanup
// ---------------------------------------------------------------------------
struct MapRenderBuffer
{
    u8 header[8];
    void* data;
    u8 reserved[0x10];
};

struct MapVertexData
{
    u8 header[0x18];
    void* handle;
    u8 reserved[0x10];
};

struct MapVertexStream
{
    u8 pad[0x18];
    void* handle;
    u8 reserved[0x10];
};

struct MapBufferEntry
{
    void* reserved;
    void* data;
    u8 pad[0x10];
};

struct IMatRenderContext
{
    struct Methods
    {
        void* addRef;
        void (*Release)(IMatRenderContext*);
        void* reserved0[76];
        void (*ClearVertexData)(IMatRenderContext*, MapVertexData*);
        void* reserved1;
        void (*ClearBuffer)(IMatRenderContext*, MapRenderBuffer*);
    }* methods;
};

struct IMaterialSystem
{
    struct Methods
    {
        void* reserved0[75];
        void* (*GetTransientAllocator)(IMaterialSystem*, int);
        void* reserved1[50];
        IMatRenderContext* (*GetRenderContext)(IMaterialSystem*);
    }* methods;
};

struct CMatRenderContextPtr
{
    IMatRenderContext* ctx;
    DECOMP_FORCEINLINE explicit CMatRenderContextPtr(IMatRenderContext* p) : ctx(p) {}
    DECOMP_FORCEINLINE ~CMatRenderContextPtr()
    {
        if (ctx)
            ctx->methods->Release(ctx);
    }
};

extern "C" IMaterialSystem* g_pMaterialSystem_14D40B378;
extern "C" IMaterialSystem* g_pAllocatorSystem_14D40B390;
extern "C" MapVertexData g_MapVertexData_14B37BD28;
extern "C" MapRenderBuffer g_MapVertexBuffer_14B37BD60;
extern "C" MapVertexStream g_MapVertexStreams_14B37BD80[4];
extern "C" MapVertexData g_MapInstancedData_14B37C390;
extern "C" MapVertexData g_MapOverlayData_14B37C4B0;
extern "C" u32 g_MapBufferCount_14B37BF80;
extern "C" MapBufferEntry* g_pMapBuffers_14B37BF88;
extern "C" void* g_pMapBufferStorage_14B37BCB8;
extern "C" void* g_pMapScratch_14B37BD18;
extern "C" u32 g_MapScratchCount_14B37BD24;

// ---------------------------------------------------------------------------
// 0x1401dfed0: BSP lump reader
// ---------------------------------------------------------------------------
struct BspLump
{
    u32 offset;
    u32 length;
    u32 version;
    u32 unpackedLength;
};

struct BspHeader
{
    s32 magic;
    s32 version;
    s32 revision;
    u32 lastLump;
    BspLump lumps[];

    DECOMP_FORCEINLINE BspLump* GetLump(s32 index)
    {
        return static_cast<u32>(index) > lastLump ? nullptr : &lumps[index];
    }
};

struct BspByteBuffer
{
    u8* data;
    u32 count;
    u32 capacity;
    size_t reserved;
    struct Allocator
    {
        void* (*Allocate)(Allocator*, size_t, s32);
        void (*Release)(Allocator*, void*);
    }* allocator;

    DECOMP_FORCEINLINE void Resize(u32 newSize)
    {
        const u32 oldCap = capacity;
        if (newSize > oldCap)
        {
            u8* replacement = static_cast<u8*>(allocator->Allocate(allocator, newSize, alignof(u8)));
            for (u32 i = 0; i < oldCap; ++i)
                replacement[i] = data[i];
            u8* previous = data;
            Allocator* owner = allocator;
            if (previous)
                owner->Release(owner, previous);
            data = replacement;
            capacity = newSize;
        }
        count = newSize;
    }
};

extern "C" BspHeader* g_pBspHeader_14832D538;
extern "C" bool g_BspLumpLoaded_148185490[];
extern "C" void* BSP_DecompressLump_1401DC3F0(void* src, u32 unpackedSize);

// ---------------------------------------------------------------------------
// 0x140269550: RawBufVec_DetachGrow
// ---------------------------------------------------------------------------
struct RawBufVec
{
    void* data;
    size_t size;
    s64 growSize;
};

// ---------------------------------------------------------------------------
// 0x140210750: COM_Parse
// ---------------------------------------------------------------------------
extern "C" u8 g_ComParseAlt_14B37BF84;
extern "C" u8 g_ComSpecialA_1662E24A0[256];
extern "C" u8 g_ComSpecialB_1662C9D00[256];
extern "C" char g_ComToken_14B37B8A0[1024];

// ---------------------------------------------------------------------------
// 0x140205970: CEngineClient_GetHunkInfo
// ---------------------------------------------------------------------------
extern "C" u32 g_HunkSize_14B37BF98;
extern "C" const char* g_HunkName_14B37BF90;
extern "C" s32 g_HunkActive_14B37BE44;
extern "C" u32 Engine_GetHunkSize_1402702D0();

// ---------------------------------------------------------------------------
// 0x140258530: CModelInfoClient_IsUniformMaterial
// ---------------------------------------------------------------------------
struct MaterialInterface
{
    s32 (*IsUniform)(void* self);
};

struct ModelSurfaceMatSlot
{
    void* pad00;
    void* pad08;
    MaterialInterface** material;
};

struct ModelSurfaceMatTable
{
    u8 pad00[0x78];
    ModelSurfaceMatSlot* entries;
};

struct ModelSurfaceInfo
{
    u8 pad00[0x140];
    ModelSurfaceMatTable* table;
    u32 first;
    u32 count;
};
} // namespace

// Releases any heap buffer backing an EngineString and resets it to empty SSO state.
// @decomp va=0x1401e12a0 symbol=EngineString_Reset status=cleaned name=sub_1401e12a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineString_Reset(EngineString* dest)
{
    if (dest->capacity >= 16)
        DeallocateStringBuffer(dest->heap, dest->capacity + 1);
    dest->length = 0;
    dest->capacity = 15;
    dest->local[0] = '\0';
}

// Clears map vertex buffers and vertex stream handles on the active render context.
// @decomp va=0x14024b750 symbol=Map_ClearMaterialData status=cleaned name=sub_14024b750 subsys=engine_core
extern "C" DECOMP_NOINLINE void Map_ClearMaterialData()
{
    CMatRenderContextPtr renderCtx(g_pMaterialSystem_14D40B378->methods->GetRenderContext(g_pMaterialSystem_14D40B378));
    if (g_MapVertexBuffer_14B37BD60.data)
        renderCtx.ctx->methods->ClearBuffer(renderCtx.ctx, &g_MapVertexBuffer_14B37BD60);
    if (g_MapVertexData_14B37BD28.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapVertexData_14B37BD28);
    const bool transient = g_pAllocatorSystem_14D40B390->methods->GetTransientAllocator(g_pAllocatorSystem_14D40B390, 0) != nullptr;
    for (u32 i = 0; i < 4; ++i)
    {
        if (g_MapVertexStreams_14B37BD80[i].handle)
        {
            if (transient)
                g_MapVertexStreams_14B37BD80[i].handle = nullptr;
            else
                renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, reinterpret_cast<MapVertexData*>(&g_MapVertexStreams_14B37BD80[i]));
        }
    }
}

// Releases map instanced/overlay vertex data and frees map material buffer allocations.
// @decomp va=0x14024bb50 symbol=Map_FreeMaterialData status=cleaned name=sub_14024bb50 subsys=engine_core
extern "C" DECOMP_NOINLINE void Map_FreeMaterialData()
{
    CMatRenderContextPtr renderCtx(g_pMaterialSystem_14D40B378->methods->GetRenderContext(g_pMaterialSystem_14D40B378));
    if (g_MapInstancedData_14B37C390.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapInstancedData_14B37C390);
    if (g_MapOverlayData_14B37C4B0.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapOverlayData_14B37C4B0);
    if (g_pMapBuffers_14B37BF88)
    {
        for (u32 i = 0; i < g_MapBufferCount_14B37BF80; ++i)
        {
            if (g_pMapBuffers_14B37BF88[i].data)
                renderCtx.ctx->methods->ClearBuffer(renderCtx.ctx, reinterpret_cast<MapRenderBuffer*>(&g_pMapBuffers_14B37BF88[i]));
        }
        IMemAlloc* alloc = GetMemAlloc();
        alloc->vtbl->Free(alloc, g_pMapBuffers_14B37BF88);
        g_pMapBuffers_14B37BF88 = nullptr;
    }
    g_MapBufferCount_14B37BF80 = 0;
    if (g_pMapBufferStorage_14B37BCB8)
    {
        IMemAlloc* alloc = GetMemAlloc();
        alloc->vtbl->Free(alloc, g_pMapBufferStorage_14B37BCB8);
        g_pMapBufferStorage_14B37BCB8 = nullptr;
    }
    g_pMapScratch_14B37BD18 = nullptr;
    g_MapScratchCount_14B37BD24 = 0;
}

// Reads a BSP lump into the target byte buffer, decompressing it when packed.
// @decomp va=0x1401dfed0 symbol=BSP_ReadLumpBytes status=cleaned name=sub_1401dfed0 subsys=engine_core
extern "C" DECOMP_NOINLINE void BSP_ReadLumpBytes(void*, s32 index, BspByteBuffer* buffer)
{
    BspLump* source = g_pBspHeader_14832D538->GetLump(index);
    buffer->Resize(source->length);
    u8* output = buffer->data;
    g_BspLumpLoaded_148185490[index] = true;
    BspHeader* header = g_pBspHeader_14832D538;
    BspLump* lump = header->GetLump(index);
    u32 len = lump->length;
    u8* bytes = reinterpret_cast<u8*>(header) + lump->offset;
    if (lump->unpackedLength)
    {
        bytes = static_cast<u8*>(BSP_DecompressLump_1401DC3F0(bytes, lump->unpackedLength));
        len = lump->unpackedLength;
    }
    memcpy(output, bytes, len);
    if (lump->unpackedLength)
        FreeWithGlobalAlloc(bytes);
}

// Converts an externally owned raw buffer vector into a heap-allocated growable buffer.
// @decomp va=0x140269550 symbol=RawBufVec_DetachGrow status=cleaned name=sub_140269550 subsys=engine_core
extern "C" DECOMP_NOINLINE void RawBufVec_DetachGrow(RawBufVec* self, s64 newGrow)
{
    if (self->growSize >= 0)
        return;
    const size_t sz = self->size;
    self->growSize = newGrow;
    if (sz)
    {
        IMemAlloc* m = GetMemAlloc();
        void* p = m->vtbl->Alloc(m, sz);
        memcpy(p, self->data, sz);
        self->data = p;
    }
    else
    {
        self->data = nullptr;
    }
}

// Standard Source engine script/config token parser into g_ComToken.
// @decomp va=0x140210750 symbol=COM_Parse status=cleaned name=sub_140210750 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* COM_Parse(const char* data)
{
    const u8* special = !g_ComParseAlt_14B37BF84 ? g_ComSpecialA_1662E24A0 : g_ComSpecialB_1662C9D00;
    s32 len = 0;
    g_ComToken_14B37B8A0[0] = '\0';
    if (!data)
        return nullptr;
skipwhite:
    u8 c;
    while ((c = static_cast<u8>(*data)) <= ' ')
    {
        if (c == 0)
            return nullptr;
        ++data;
    }
    if (c == '/' && data[1] == '/')
    {
        while (*data && *data != '\n')
            ++data;
        goto skipwhite;
    }
    if (c == '"')
    {
        ++data;
        while (true)
        {
            c = static_cast<u8>(*data++);
            if (c == '"' || !c)
            {
                g_ComToken_14B37B8A0[len] = '\0';
                return data;
            }
            g_ComToken_14B37B8A0[len++] = static_cast<char>(c);
        }
    }
    if (special[c])
    {
        g_ComToken_14B37B8A0[0] = static_cast<char>(c);
        g_ComToken_14B37B8A0[1] = '\0';
        return data + 1;
    }
    do
    {
        g_ComToken_14B37B8A0[len++] = static_cast<char>(c);
        c = static_cast<u8>(*++data);
        if (special[c])
            break;
    } while (c > ' ');
    g_ComToken_14B37B8A0[len] = '\0';
    return data;
}

// Populates hunk memory descriptor metadata for engine diagnostics.
// @decomp va=0x140205970 symbol=CEngineClient_GetHunkInfo status=cleaned name=CEngineClient::vfunc_313 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_GetHunkInfo(void*, const void** outInfo)
{
    if (!outInfo)
        return 0;
    const u32 sz = Engine_GetHunkSize_1402702D0();
    g_HunkName_14B37BF90 = "Hunk";
    g_HunkSize_14B37BF98 = sz;
    g_HunkActive_14B37BE44 = 1;
    *outInfo = &g_HunkName_14B37BF90;
    return 1;
}

// Returns non-zero if all surface slots share a single material and it passes its check.
// @decomp va=0x140258530 symbol=CModelInfoClient_IsUniformMaterial status=cleaned name=CModelInfoClient::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoClient_IsUniformMaterial(void*, const ModelSurfaceInfo* info)
{
    ModelSurfaceMatSlot* base = info->table->entries;
    MaterialInterface** mat = base[info->first].material;
    for (u32 i = 1; i < info->count; ++i)
    {
        if (base[info->first + i].material != mat)
            return 0;
    }
    return (*mat)->IsUniform(mat);
}
} // namespace ag_u7

// --- Merged from engine_ops_6.cpp ---
namespace ag_u8 {
// Source Engine: Net channel message dispatch helper with scoped SRW lock guard.

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

namespace
{
struct CNetChan;

struct INetMessage
{
    virtual void Slot0();
    virtual void SetNetChannel(CNetChan* chan);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool IsReliable();
    virtual void Slot7();
    virtual s32 GetType();
};

struct NetChanStream
{
    u8 pad[12];
    s32 maxBits;
    s32 curBit;
    u8 reserved[36];
};

struct CNetChan
{
    u8 pad[0x20];
    void* lock;
    NetChanStream reliable;
    NetChanStream unreliable;
    NetChanStream voice;
    u8 padD0[0x1ab0 - 0xd0];
    s32 addressType;
};

struct ScopedSRWLockExclusive
{
    void* lock;
    DECOMP_FORCEINLINE explicit ScopedSRWLockExclusive(void* p) : lock(p)
    {
        AcquireSRWLockExclusive(lock);
    }
    DECOMP_FORCEINLINE ~ScopedSRWLockExclusive()
    {
        ReleaseSRWLockExclusive(lock);
    }
};

extern "C" bool NetChan_WriteMessage_140350F50(INetMessage* msg, NetChanStream* stream);
} // namespace

// Dispatches an INetMessage to the voice, reliable, or unreliable stream under the channel SRW lock.
// @decomp va=0x1402632e0 symbol=NetChan_SendMessage status=cleaned name=sub_1402632e0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetChan_SendMessage(CNetChan* chan, INetMessage* msg, bool forceReliable, bool voice)
{
    if (!chan->addressType)
        return true;

    NetChanStream* stream = &chan->unreliable;
    const bool reliable = msg->IsReliable() || forceReliable;
    if (voice)
        stream = &chan->voice;
    else if (reliable)
        stream = &chan->reliable;

    if (stream == &chan->unreliable && ((stream->maxBits - stream->curBit) & ~7) < 2048)
        return true;

    ScopedSRWLockExclusive guard(&chan->lock);
    return NetChan_WriteMessage_140350F50(msg, stream);
}
} // namespace ag_u8

// --- Merged from engine_ops_7.cpp ---
namespace ag_u9 {
// Source Engine: Engine core utility functions (level asset precache notification,
// MD5 32-bit hashing, network string table change broadcast, intrusive tree list insertion,
// table element lookup, visible panel event broadcast, and MDL cache data validation).

struct SRWLOCK
{
    void* Ptr;
};

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(SRWLOCK* lock);
    __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLOCK* lock);
    void* _alloca(size_t size);
}

// =============================================================================
// 0x140201540: NotifyAllLevelAssetsLoaded (234 B)
// =============================================================================
struct IConVarVal_201540
{
    struct Vtbl
    {
        void* pad0;
        void (*SetValue)(IConVarVal_201540*, s32); // +0x08
    }* vtbl;
};

struct ConVarObj_201540
{
    u8 pad0[0x40];
    IConVarVal_201540 val;
};

struct ICvarLookup_201540
{
    struct Vtbl
    {
        void* pad[16];
        ConVarObj_201540* (*FindVar)(ICvarLookup_201540*, const char*); // +0x80
    }* vtbl;
};

struct IEngineProgressFS_201540
{
    struct Vtbl
    {
        void* pad[57];
        void (*SetProgress)(IEngineProgressFS_201540*, const char*, const char*); // +0x1c8
    }* vtbl;
};

extern ICvarLookup_201540* g_pCVar_201540;             // 0x14d40b348
extern ConVarObj_201540 g_defaultConVar_201540;        // 0x141f0a360
extern IEngineProgressFS_201540* g_pFullFileSystem_201540; // 0x14d40b390
extern u8 g_bIntraLevelReadsDefault_201540;            // 0x1427d7d3f
extern "C" void V_strncpy_fmt_201540(char* dst, size_t size, const char* fmt); // 0x14047cbe0

// Updates fs_intralevel_reads and reports precache completion progress to the filesystem.
// @decomp va=0x140201540 symbol=NotifyAllLevelAssetsLoaded status=cleaned name=NotifyAllLevelAssetsLoaded subsys=engine_core
extern "C" DECOMP_NOINLINE void NotifyAllLevelAssetsLoaded(bool showProgress)
{
    ConVarObj_201540* cvar = g_pCVar_201540
        ? g_pCVar_201540->vtbl->FindVar(g_pCVar_201540, "fs_intralevel_reads")
        : &g_defaultConVar_201540;
    IConVarVal_201540* val = cvar ? &cvar->val : nullptr;
    if (!val)
        val = &g_defaultConVar_201540.val;

    if (val == &g_defaultConVar_201540.val)
    {
        if (g_pCVar_201540 || g_bIntraLevelReadsDefault_201540 != 0)
            g_bIntraLevelReadsDefault_201540 = 0;
    }
    else if (g_pCVar_201540 || g_bIntraLevelReadsDefault_201540 != 0)
    {
        // ConVar lookup succeeded; keep default-initialization flag unchanged.
    }

    if (showProgress)
    {
        char buf[0x104];
        V_strncpy_fmt_201540(buf, 0x104, "[precache] All assets for this level assumed complete!\n");
        g_pFullFileSystem_201540->vtbl->SetProgress(g_pFullFileSystem_201540, "progress", buf);
        g_pFullFileSystem_201540->vtbl->SetProgress(g_pFullFileSystem_201540, "UUID", "");
        val->vtbl->SetValue(val, 1);
    }
    else
    {
        val->vtbl->SetValue(val, 0);
    }
}

// =============================================================================
// 0x14046ea40: MD5_HashUInt32 (220 B)
// =============================================================================
extern "C" {
    void MD5_Update_46ea40(void* ctx, const void* buf, u32 len); // 0x14046e940
    void MD5_Transform_46ea40(u32 state[4], const u8 block[64]); // 0x14046e150
}

struct MD5Context_46ea40
{
    u32 buf[4];
    u32 bits[2];
    u8 in[64];
};
static_assert(sizeof(MD5Context_46ea40) == 0x58, "MD5Context_46ea40");

// Computes the MD5 digest of a 32-bit integer and returns a 32-bit slice at digest offset 6.
// @decomp va=0x14046ea40 symbol=MD5_HashUInt32 status=cleaned name=sub_14046ea40 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 MD5_HashUInt32(u32 val)
{
    MD5Context_46ea40 ctx;
    std::memset(&ctx, 0, sizeof(ctx));
    ctx.buf[0] = 0x67452301u;
    ctx.buf[1] = 0xefcdab89u;
    ctx.buf[2] = 0x98badcfeu;
    ctx.buf[3] = 0x10325476u;
    ctx.bits[0] = 0;
    ctx.bits[1] = 0;

    MD5_Update_46ea40(&ctx, &val, 4);

    u32 count = (ctx.bits[0] >> 3) & 0x3f;
    u8* p = ctx.in + count;
    *p++ = 0x80;
    count = 63 - count;
    if (count < 8)
    {
        std::memset(p, 0, count);
        MD5_Transform_46ea40(ctx.buf, ctx.in);
        std::memset(ctx.in, 0, 56);
    }
    else
    {
        std::memset(p, 0, count - 8);
    }
    *(u32*)(ctx.in + 56) = ctx.bits[0];
    *(u32*)(ctx.in + 60) = ctx.bits[1];
    MD5_Transform_46ea40(ctx.buf, ctx.in);

    return *(u32*)((u8*)ctx.buf + 6);
}

// =============================================================================
// 0x14025cdb0: CNetworkStringTable::vfunc_24 (229 B)
// =============================================================================
struct StringTableEntry_25cdb0
{
    const char* str;
    s32 pad08;
    s32 tickChanged; // 0x0c
};

struct IStringTableDict_25cdb0
{
    struct Vtbl
    {
        void (*Destroy)(IStringTableDict_25cdb0*, s32); // +0x00
        s32 (*GetNumStrings)(IStringTableDict_25cdb0*); // +0x08
        void* pad1[1];
        void* (*GetUserData)(IStringTableDict_25cdb0*, s32); // +0x18
        bool (*HasUserData)(IStringTableDict_25cdb0*, s32);  // +0x20
        void (*AddString)(IStringTableDict_25cdb0*, const char*); // +0x28
        void* pad2[3];
        StringTableEntry_25cdb0* (*GetEntry)(IStringTableDict_25cdb0*, s32); // +0x48
    }* vtbl;
};

struct CNetworkStringTable_25cdb0
{
    u8 pad0[0x38];
    void (*changeCallback)(void*, void*, s32, void*, const char*); // 0x38
    void* callbackUser;                  // 0x40
    IStringTableDict_25cdb0* items;      // 0x48
    IStringTableDict_25cdb0* clientItems; // 0x50
};

// Invokes the registered string table change callback for all entries modified after tick.
// @decomp va=0x14025cdb0 symbol=CNetworkStringTable_vfunc_24 status=cleaned name=CNetworkStringTable::vfunc_24 subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringTable_vfunc_24(CNetworkStringTable_25cdb0* self, s32 tick)
{
    if (!self->changeCallback)
        return;

    s32 num = self->items->vtbl->GetNumStrings(self->items);
    for (s32 i = 0; i < num; ++i)
    {
        StringTableEntry_25cdb0* e = self->items->vtbl->GetEntry(self->items, i);
        if (e->tickChanged > tick)
        {
            const char* str = e->str;
            s32 idx = i;
            IStringTableDict_25cdb0* dict = self->items;
            if (self->clientItems && i < -1)
            {
                dict = self->clientItems;
                idx = -i;
            }
            void* userData = dict->vtbl->HasUserData(dict, idx) ? dict->vtbl->GetUserData(dict, idx) : nullptr;
            self->changeCallback(self->callbackUser, self, i, userData, str);
        }
    }
}

// =============================================================================
// 0x1401c7b90: TreeList_InsertAfter (217 B)
// =============================================================================
struct TreeEntry_1c7b90
{
    u8 pad0[0x14];
    u16 parent;     // 0x14
    u16 firstChild; // 0x16
    u16 prevSib;    // 0x18
    u16 nextSib;    // 0x1a
};
static_assert(sizeof(TreeEntry_1c7b90) == 0x1c, "TreeEntry_1c7b90");

struct TreeList_1c7b90
{
    TreeEntry_1c7b90* nodes; // 0x00
    u8 pad08[0x10];
    u16 root;                // 0x18
};

extern "C" {
    u16 TreeList_AllocNode_1c7d00(TreeList_1c7b90* self);           // 0x1401c7d00
    void TreeList_InitNode_1c7c70(TreeList_1c7b90* self, u16 idx);  // 0x1401c7c70
}

// Allocates a node and links it into an intrusive sibling/child tree list after a given sibling.
// @decomp va=0x1401c7b90 symbol=TreeList_InsertAfter status=cleaned name=sub_1401c7b90 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 TreeList_InsertAfter(TreeList_1c7b90* self, u16 parent, u16 after)
{
    u16 idx = TreeList_AllocNode_1c7d00(self);
    TreeList_InitNode_1c7c70(self, idx);
    TreeEntry_1c7b90* n = &self->nodes[idx];
    n->parent = parent;
    n->prevSib = after;
    if (after != 0xffff)
    {
        TreeEntry_1c7b90* a = &self->nodes[after];
        n->nextSib = a->nextSib;
        a->nextSib = idx;
    }
    else if (parent != 0xffff)
    {
        TreeEntry_1c7b90* p = &self->nodes[parent];
        n->nextSib = p->firstChild;
        p->firstChild = idx;
    }
    else
    {
        n->nextSib = self->root;
        if (self->root != 0xffff)
            self->nodes[self->root].prevSib = idx;
        self->root = idx;
    }
    if (n->nextSib != 0xffff)
        self->nodes[n->nextSib].prevSib = idx;
    return idx;
}

// =============================================================================
// 0x1401cb240: Tbl_GetElementInt (206 B)
// =============================================================================
struct TblSub_1cb240
{
    u8 pad0[0x68];
    u8* entries;    // 0x68 (stride 0xf0)
    u8 pad70[0x38];
    s32* map;       // 0xa8 (stride 8 = 2 ints)
};

struct TblObj_1cb240
{
    u8 pad0[0x128];
    s32 baseOff;    // 0x128
};

struct TblCtx_1cb240
{
    u8 pad0[0x08];
    TblObj_1cb240* base; // 0x08
    TblSub_1cb240* sub;  // 0x10
};

struct ITblDict_1cb240
{
    struct Vtbl
    {
        void* pad0[13];
        TblObj_1cb240* (*GetObj)(ITblDict_1cb240*, u16, s32); // +0x68
    }* vtbl;
};

extern ITblDict_1cb240* g_pTblDict_14D40B328; // 0x14d40b328

// Reads a 32-bit element from a table slot, resolving indirection when a sub-table override is present.
// @decomp va=0x1401cb240 symbol=Tbl_GetElementInt status=cleaned name=sub_1401cb240 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Tbl_GetElementInt(TblCtx_1cb240* self, s32 slot, s32 elem)
{
    TblSub_1cb240* sub = self->sub;
    if (!sub)
    {
        TblObj_1cb240* obj = self->base;
        u8* p = (u8*)obj + obj->baseOff + (s64)slot * 0x14;
        return *(s32*)(p + *(s32*)(p + 0x0c) + (s64)elem * 0x10);
    }
    s32 entryIdx = sub->map[(s64)slot * 2];
    u8* entry = sub->entries + (s64)entryIdx * 0xf0;
    TblObj_1cb240* obj = g_pTblDict_14D40B328->vtbl->GetObj(g_pTblDict_14D40B328, *(u16*)entry, 0);
    s32 objSlot = self->sub->map[(s64)slot * 2 + 1];
    u8* p = (u8*)obj + obj->baseOff + (s64)objSlot * 0x14;
    s32 valIdx = *(s32*)(p + *(s32*)(p + 0x0c) + (s64)elem * 0x10);
    return (*(s32**)(entry + 0x30))[valIdx];
}

// @decomp va=0x1401cb310 symbol=Tbl_GetElementVec3 status=cleaned name=Tbl_GetElementVec3 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tbl_GetElementVec3(TblCtx_1cb240* self, s32 slot, s32 out[3])
{
    TblSub_1cb240* sub = self->sub;
    if (!sub)
    {
        TblObj_1cb240* obj = self->base;
        u8* p = (u8*)obj + obj->baseOff + (s64)slot * 0x14;
        s32 off = *(s32*)(p + 0x0c);
        out[0] = *(s32*)(p + off + 0x00);
        out[1] = *reinterpret_cast<s32*>(p + (off + 16));
        out[2] = *reinterpret_cast<s32*>(p + (off + 32));
        return;
    }
    s32 entryIdx = sub->map[(s64)slot * 2];
    u8* entry = sub->entries + (s64)entryIdx * 0xf0;
    TblObj_1cb240* obj = g_pTblDict_14D40B328->vtbl->GetObj(g_pTblDict_14D40B328, *(u16*)entry, 0);
    s32 objSlot = self->sub->map[(s64)slot * 2 + 1];
    u8* p = (u8*)obj + obj->baseOff + (s64)objSlot * 0x14;
    s32* vals = PointerOps::ThroughSimd(*reinterpret_cast<s32**>(entry + 0x30));
    s32 off = *(s32*)(p + 0x0c);
    const s32 value0 = vals[*reinterpret_cast<s32*>(p + off)];
    const s32 index1 = *reinterpret_cast<const volatile s32*>(p + off + 0x10);
    static_cast<volatile s32&>(out[0]) = value0;
    const s32 value1 = vals[index1];
    const s32 index2 = *reinterpret_cast<const volatile s32*>(p + off + 0x20);
    static_cast<volatile s32&>(out[1]) = value1;
    out[2] = vals[index2];
}

// =============================================================================
// 0x1402888f0: Panels_BroadcastVisible (213 B)
// =============================================================================
struct ConVarInt_2888f0
{
    u8 pad0[0x6c];
    s32 val; // 0x6c
};

struct IPanelList_2888f0
{
    struct Vtbl
    {
        void* pad0[104];
        s32 (*GetCount)(IPanelList_2888f0*);        // +0x340
        void* (*GetPanel)(IPanelList_2888f0*, s32); // +0x348
    }* vtbl;
};

struct IPanelMgr_2888f0
{
    struct Vtbl
    {
        void* pad0[31];
        bool (*IsVisible)(IPanelMgr_2888f0*, void*);  // +0xf8
        void* pad1[7];
        void* (*GetParent)(IPanelMgr_2888f0*, void*); // +0x138
    }* vtbl;
};

extern IPanelList_2888f0* g_pPanelList_2888f0; // 0x14d40b3b0
extern ConVarInt_2888f0* g_pIgnoreVis_2888f0;  // 0x141740e58
extern IPanelMgr_2888f0* g_pPanelMgr_2888f0;   // 0x14d40b358
extern "C" void Panel_DispatchEvent_2881b0(void* panel, void* arg, s32 flag); // 0x1402881b0

// Dispatches an event to all registered panels whose full parent chain is visible.
// @decomp va=0x1402888f0 symbol=Panels_BroadcastVisible status=cleaned name=sub_1402888f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Panels_BroadcastVisible(void* arg)
{
    s32 count = g_pPanelList_2888f0->vtbl->GetCount(g_pPanelList_2888f0);
    for (s32 i = 0; i < count; ++i)
    {
        void* panel = g_pPanelList_2888f0->vtbl->GetPanel(g_pPanelList_2888f0, i);
        if (!g_pIgnoreVis_2888f0->val)
        {
            void* cur = panel;
            while (cur)
            {
                if (!g_pPanelMgr_2888f0->vtbl->IsVisible(g_pPanelMgr_2888f0, cur))
                    goto next;
                cur = g_pPanelMgr_2888f0->vtbl->GetParent(g_pPanelMgr_2888f0, cur);
            }
        }
        Panel_DispatchEvent_2881b0(panel, arg, 1);
    next:
        ;
    }
}

// =============================================================================
// 0x1401e7b70: CMDLCache::vfunc_19 (283 B)
// =============================================================================
struct MDLTempSub_1e7b70
{
    u8 pad0[0x08];
    u16* pHandle; // 0x08
};

struct MDLTempEntry_1e7b70
{
    MDLTempSub_1e7b70* sub; // 0x00
    u8 pad08[0x0a];
    u8 flags;               // 0x12
    u8 pad13[0x0d];
    u8* data;               // 0x20
};

extern SRWLOCK g_mdlCheckLock_1e7b70; // 0x15fa44bc0
extern "C" {
    void MDL_FillEntries_1e3c60(MDLTempEntry_1e7b70** dst, void* src, s32 count); // 0x1401e3c60
    void CMDLCache_CheckData_1eb950(u16* handles, s64 count);                     // 0x1401eb950
}

// Gathers resident model data pointers and validates any pending handles under the cache SRW lock.
// @decomp va=0x1401e7b70 symbol=CMDLCache_vfunc_19 status=cleaned name=CMDLCache::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_vfunc_19(void* self, void** out, void* src, s32 count)
{
    MDLTempEntry_1e7b70** entries = (MDLTempEntry_1e7b70**)_alloca(((s64)count * sizeof(MDLTempEntry_1e7b70*) + 15) & ~15);
    MDL_FillEntries_1e3c60(entries, src, count);
    u16* handles = (u16*)_alloca(((s64)count * sizeof(u16) + 15) & ~15);
    s32 numCheck = 0;
    for (s32 i = 0; i < count; ++i)
    {
        MDLTempEntry_1e7b70* e = entries[i];
        if (e->sub)
        {
            handles[numCheck++] = *e->sub->pHandle;
        }
        out[i] = (e->flags & 1) ? (e->data + 0x10) : nullptr;
    }
    if (numCheck > 0)
    {
        AcquireSRWLockExclusive(&g_mdlCheckLock_1e7b70);
        CMDLCache_CheckData_1eb950(handles, (s64)numCheck);
        ReleaseSRWLockExclusive(&g_mdlCheckLock_1e7b70);
    }
}
} // namespace ag_u9

// --- Merged from engine_ops_8.cpp ---
namespace ag_u10 {
// Source Engine: Engine core utilities (frame stack push helpers, bounded printf
// wrappers, single-character table scans, AVI init, dispatch chain, resource
// registration, and Bink queue submission).

struct SRWLOCK_EC
{
    void* Ptr;
};

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(void* cs); // 0x141296960
    __declspec(dllimport) void ReleaseSRWLockExclusive(void* cs); // 0x141296968
    __declspec(dllimport) void AVIFileInit();           // 0x1412960d8
}

// =============================================================================
// 0x1401f2fa0, 0x1401f3030: Stack frame push helpers (2 x 131 B)
// =============================================================================
struct StackFrameFooter
{
    u32 count;             // -0x10
    u32 capacity;          // -0x0c
    union
    {
        u64 dataPtrAndHi;  // -0x08
        struct
        {
            u16 pad[3];
            u16 typeTag;   // -0x02
        };
    };
};
static_assert(sizeof(StackFrameFooter) == 0x10, "StackFrameFooter");

struct FrameAllocState
{
    u8 pad0[0x10];
    void* allocator; // +0x10
    u8 pad18[0x20];
    u8* top;         // +0x38
};

extern "C" void* FrameAlloc_Alloc(void* allocator, u64 bytes); // 0x1401f3200

// Pushes a type-4 array of 16-byte elements onto the frame stack and copies its payload.
// @decomp va=0x1401f2fa0 symbol=FrameStack_Push16 status=cleaned name=sub_1401f2fa0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool FrameStack_Push16(FrameAllocState* state, u32 count)
{
    u64 byteSize = (u64)count << 4;
    u8* top = state->top - byteSize;
    state->top = top;
    StackFrameFooter* ftr = (StackFrameFooter*)(top - 0x10);
    void* allocator = state->allocator;
    ftr->typeTag = 4;
    if (count != 0)
    {
        void* dst = FrameAlloc_Alloc(allocator, byteSize);
        ftr->dataPtrAndHi = (ftr->dataPtrAndHi & 0xffff000000000000ull) | (u64)dst;
        std::memcpy(dst, top, byteSize);
    }
    else
    {
        ftr->dataPtrAndHi &= 0xffff000000000000ull;
    }
    ftr->capacity = count;
    ftr->count = count;
    return true;
}

// Pushes a type-3 array of 32-byte elements onto the frame stack and copies its payload.
// @decomp va=0x1401f3030 symbol=FrameStack_Push32 status=cleaned name=sub_1401f3030 subsys=engine_core
extern "C" DECOMP_NOINLINE bool FrameStack_Push32(FrameAllocState* state, u32 count)
{
    u64 byteSize = (u64)count << 5;
    u8* top = state->top - byteSize;
    state->top = top;
    StackFrameFooter* ftr = (StackFrameFooter*)(top - 0x10);
    void* allocator = state->allocator;
    ftr->typeTag = 3;
    if (count != 0)
    {
        void* dst = FrameAlloc_Alloc(allocator, byteSize);
        ftr->dataPtrAndHi = (ftr->dataPtrAndHi & 0xffff000000000000ull) | (u64)dst;
        std::memcpy(dst, top, byteSize);
    }
    else
    {
        ftr->dataPtrAndHi &= 0xffff000000000000ull;
    }
    ftr->capacity = count;
    ftr->count = count;
    return true;
}

// =============================================================================
// 0x1402700d0, 0x14046d020, 0x140463760: Safe snprintf wrappers
// =============================================================================
extern "C" {
    u64* COM_GetPrintMessageBuffer();                                                                          // 0x1401b5a00
    s32 stdio_vsprintf_A(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);         // 0x1411ac17c
    s32 stdio_vsprintf_B(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);         // 0x1411ac1e0
    s32 stdio_vsnprintf_11abdec(
        u64 opts, char* dst, size_t dstSize, size_t maxCount, const char* fmt, void* locale, va_list ap);      // 0x1411abdec
}

// Formats a string using option table A and clamps negative results to -1.
// @decomp va=0x1402700d0 symbol=V_snprintf_A status=cleaned name=sub_1402700d0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_A(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_A(opts, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// Formats a string using option table B and clamps negative results to -1.
// @decomp va=0x14046d020 symbol=V_snprintf_B status=cleaned name=sub_14046d020 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_B(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_B(opts, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// Formats into a bounded buffer using maxCount and returns -1 on error.
// @decomp va=0x140463760 symbol=V_snprintf_Count status=cleaned name=sub_140463760 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_Count(
    char* dst, size_t dstSize, size_t maxCount, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsnprintf_11abdec(opts, dst, dstSize, maxCount, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// =============================================================================
// 0x140200df0, 0x1402010e0: EngineClient table scan helpers (2 x 67 B)
// =============================================================================
struct NamedSlotEntry
{
    char name[2]; // +0x00
    u8 pad2[2];
    s32 value;    // +0x04
};

struct SlotTable
{
    s64 n;
    u64 pad;
    NamedSlotEntry* arr[1];
};

extern SlotTable g_tblA; // 0x167105ba0
extern SlotTable g_tblB; // 0x167105c18

// Finds the next single-character entry in table A starting at index idx.
// @decomp va=0x140200df0 symbol=CEngineClient_vfunc_438 status=cleaned name=CEngineClient::vfunc_438 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_438(void* self, s32 idx)
{
    for (; idx < (s32)g_tblA.n; ++idx)
    {
        NamedSlotEntry* e = g_tblA.arr[idx];
        if (e->name[0] != 0 && e->name[1] == 0)
            return e->value;
    }
    return -1;
}

// Finds the next single-character entry in table B starting at index idx.
// @decomp va=0x1402010e0 symbol=CEngineClient_vfunc_447 status=cleaned name=CEngineClient::vfunc_447 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_447(void* self, s32 idx)
{
    for (; idx < (s32)g_tblB.n; ++idx)
    {
        NamedSlotEntry* e = g_tblB.arr[idx];
        if (e->name[0] != 0 && e->name[1] == 0)
            return e->value;
    }
    return -1;
}

// =============================================================================
// 0x1402abd10: CAvi::Init (49 B)
// =============================================================================
extern void* g_pCVar_2abd10; // 0x14d40b348
extern "C" void ConnectTier_46f2a0(s32 flags, s32 unused); // 0x14046f2a0

// Initializes tier connections and platform AVI subsystem state.
// @decomp va=0x1402abd10 symbol=CAvi_Init status=cleaned name=CAvi::Init subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CAvi_Init(void* self)
{
    ConnectTier_46f2a0(8, 0);
    if (g_pCVar_2abd10)
        ConnectTier_46f2a0(0, 0);
    AVIFileInit();
    return 1;
}

// =============================================================================
// 0x140242870: Dispatch helper chain (117 B)
// =============================================================================
extern "C" {
    bool DispatchSlot_2426d0(void* obj, s32 slot, void (*fn)()); // 0x1402426d0
    void Handler_1f9930(); // 0x1401f9930
    void Handler_242540(); // 0x140242540
    void Handler_2423d0(); // 0x1402423d0
    void Handler_2424f0(); // 0x1402424f0
}

// Attempts four ordered handler dispatches and returns true on the first match.
// @decomp va=0x140242870 symbol=DispatchAnyHandler status=cleaned name=sub_140242870 subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchAnyHandler(void* obj)
{
    if (DispatchSlot_2426d0(obj, 6, Handler_1f9930))
        return true;
    if (DispatchSlot_2426d0(obj, 5, Handler_242540))
        return true;
    if (DispatchSlot_2426d0(obj, 2, Handler_2423d0))
        return true;
    if (DispatchSlot_2426d0(obj, 4, Handler_2424f0))
        return true;
    return false;
}

// =============================================================================
// 0x1404566f0: Acquire mutex, register resource, invoke callback if needed (141 B)
// =============================================================================
struct IResItem_4566f0
{
    struct Vtbl
    {
        void* pad[0x298 / 8];
        void (*OnRegistered)(IResItem_4566f0*); // +0x298
    }* vtbl;
};

struct IResMgr_4566f0
{
    struct Vtbl
    {
        void* pad0[0xa0 / 8];
        bool (*IsDeferred)(IResMgr_4566f0*); // +0xa0
        void* pad1[(0x338 - 0xa8) / 8];
        IResItem_4566f0* (*Register)(IResMgr_4566f0*, void* desc, u8 flag, s32 mode, bool b, void* extra); // +0x338
    }* vtbl;
};

struct ResDesc_4566f0
{
    u8 pad0[0x108];
    void* extra108;         // +0x108
    u8 flag110;             // +0x110
    u8 pad111[7];
    IResItem_4566f0** out;  // +0x118
};

extern u8 g_resCS_4566f0[];              // 0x1641e43c0
extern IResMgr_4566f0* g_pResMgr_4566f0; // 0x14d40b320

// Registers a resource descriptor under lock and notifies the resulting item when non-deferred.
// @decomp va=0x1404566f0 symbol=ResMgr_RegisterItem status=cleaned name=sub_1404566f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ResMgr_RegisterItem(ResDesc_4566f0* desc)
{
    AcquireSRWLockExclusive(g_resCS_4566f0);
    IResItem_4566f0* item = g_pResMgr_4566f0->vtbl->Register(
        g_pResMgr_4566f0, desc, desc->flag110, 3, true, desc->extra108);
    *desc->out = item;
    if (!g_pResMgr_4566f0->vtbl->IsDeferred(g_pResMgr_4566f0))
        (*desc->out)->vtbl->OnRegistered(*desc->out);
    ReleaseSRWLockExclusive(g_resCS_4566f0);
}

// =============================================================================
// 0x1402b1af0: CBik::vfunc_31 (124 B)
// =============================================================================
struct BikQueueBuf_2b1af0
{
    u8 pad0[0x08];
    u8* base;   // +0x08
    u32 offset; // +0x10
};

struct BikQueueApi_2b1af0
{
    u8 pad0[0x18];
    BikQueueBuf_2b1af0* (*Alloc)(void* execFn, s32 sz, s32 align); // +0x18
    u64 pad20;
    void (*Commit)(s32 sz);                                        // +0x28
};

struct BikQueueCmd_2b1af0
{
    void* handler; // +0x00
    void* slot;    // +0x08
};

extern BikQueueApi_2b1af0 g_bikQueue_2b1af0; // 0x14c1df300
extern "C" {
    void BikCmd_Exec_2a0370();    // 0x1402a0370
    void BikCmd_Handler_2af090(); // 0x1402af090
}

// Enqueues update commands for all ten Bink texture slots.
// @decomp va=0x1402b1af0 symbol=CBik_vfunc_31 status=cleaned name=CBik::vfunc_31 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_vfunc_31(u8* self)
{
    u8* slot = self + 0x88;
    for (s32 i = 0; i < 10; ++i)
    {
        BikQueueBuf_2b1af0* buf = g_bikQueue_2b1af0.Alloc((void*)BikCmd_Exec_2a0370, 0x10, 7);
        BikQueueCmd_2b1af0* cmd = (BikQueueCmd_2b1af0*)(buf->base + buf->offset);
        cmd->handler = (void*)BikCmd_Handler_2af090;
        cmd->slot = slot;
        g_bikQueue_2b1af0.Commit(0x10);
        slot += 0x7b0;
    }
}
} // namespace ag_u10

// --- Merged from engine_ops_9.cpp ---
namespace ag_u11 {
// Source Engine: Engine core client accessors, trace wrappers, model info
// lookups, client state dispatch, and async file close helpers.

extern "C" {
    void JT_WaitForJobAndOnlyHelpWithJobTypes(s32 jobId, void* unused, u64 mask); // 0x14045bf20
    void* KeyValues_FindKey(void* kv, const char* key, bool create);              // 0x1404744e0
    u32 strtoul_11ade6c(const char* s, char** end, s32 radix);                    // 0x1411ade6c
    void EngineClient_SetCmd(void* dst, bool flag, const char* empty, u32 val);   // 0x1403338c0
    __declspec(dllimport) s32 CloseHandle(void* h);                           // 0x141296928
}

extern s32 g_ObjA_Enabled;            // 0x141860638
extern s32 g_ObjA_State;              // 0x1418604c0
extern s32 g_ObjB_Enabled;            // 0x141851260
extern s32 g_ObjB_State;              // 0x1418510e8
extern s32 g_WaitJobId;               // 0x141716e1c
extern void** g_ClientEntityList;     // 0x14b37bca8
extern void (*g_PreWaitCallback)();   // 0x14c1df340
extern s32 g_PendingJobId;            // 0x14b37d080
extern const char g_EmptyStr[];       // 0x141324120
extern void** g_ModelTable;           // 0x1634f13d8
extern void* g_ModelStringTable;      // 0x14173b210
extern const char g_EmptyModel[];     // 0x1413325e0
extern void* g_ClientModelTable;      // 0x14182ea78
extern u8 g_ClientMgr;                // 0x14180a080
extern s32 g_ClientThreshold;         // 0x141810388
extern float g_ClientVecBase;         // 0x141822da0
extern void* g_ClientEventSink;       // 0x14b37c3c0
extern u32 g_EngineFlags_23b540;      // 0x141739174
extern void* g_EngineSrc_23b540;      // 0x141732048
extern void* g_EngineDst_23b540;      // 0x141739188

// @decomp va=0x140200c20 symbol=CEngineClient_GetObjA status=cleaned name=CEngineClient::vfunc_426 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetObjA()
{
    if (g_ObjA_Enabled && g_ObjA_State == 1)
        return &g_ObjA_State;
    return nullptr;
}

// @decomp va=0x140200c40 symbol=CEngineClient_GetObjB status=cleaned name=CEngineClient::vfunc_427 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetObjB()
{
    if (g_ObjB_Enabled && g_ObjB_State == 1)
        return &g_ObjB_State;
    return nullptr;
}

// @decomp va=0x14022ca70 symbol=WaitAndResetJobId status=cleaned name=sub_14022ca70 subsys=engine_core
extern "C" DECOMP_NOINLINE void WaitAndResetJobId()
{
    JT_WaitForJobAndOnlyHelpWithJobTypes(g_WaitJobId, nullptr, ~0ull);
    g_WaitJobId = 0x3000;
}

struct KVNode
{
    u8 pad00[0x18];
    s32 iVal; // +0x18
    u8 pad1c[0x0c];
    u8 type;  // +0x28
};

// @decomp va=0x140229760 symbol=KeyValues_SetBool status=cleaned name=sub_140229760 subsys=engine_core
extern "C" DECOMP_NOINLINE void KeyValues_SetBool(void* kv, const char* key, bool value)
{
    KVNode* node = (KVNode*)KeyValues_FindKey(kv, key, true);
    if (node)
    {
        node->iVal = value ? 1 : 0;
        node->type = 2;
    }
}

// @decomp va=0x140220db0 symbol=CEngineTraceClient_GetWorldCollideable status=cleaned name=CEngineTraceClient::GetWorldCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceClient_GetWorldCollideable()
{
    void* entList = g_ClientEntityList;
    void** vtbl = *(void***)entList;
    void* ent = ((void* (*)(void*, s32))vtbl[0x20 / 8])(entList, 0);
    if (ent)
    {
        void** evtbl = *(void***)ent;
        return ((void* (*)(void*))evtbl[0x10 / 8])(ent);
    }
    return nullptr;
}

struct RefObjMonitor
{
    void** vtbl;
    volatile long refCount; // +0x08
};

// @decomp va=0x1402a44e0 symbol=MonitorDeviceChanges_Release status=cleaned name=MonitorDeviceChanges::Release subsys=engine_core
extern "C" DECOMP_NOINLINE s32 MonitorDeviceChanges_Release(RefObjMonitor* self)
{
    s32 ref = _InterlockedDecrement(&self->refCount);
    if (ref == 0 && self)
        ((void (*)(RefObjMonitor*, s32))self->vtbl[0x40 / 8])(self, 1);
    return ref;
}

// @decomp va=0x140236610 symbol=FlushPendingJob status=cleaned name=sub_140236610 subsys=engine_core
extern "C" DECOMP_NOINLINE void FlushPendingJob()
{
    g_PreWaitCallback();
    if (g_PendingJobId)
    {
        JT_WaitForJobAndOnlyHelpWithJobTypes(g_PendingJobId, nullptr, ~0ull);
        g_PendingJobId = 0;
    }
}

// @decomp va=0x1402009a0 symbol=CEngineClient_vfunc414 status=cleaned name=CEngineClient::vfunc_414 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc414(void* self, void* dst, const char* numStr)
{
    (void)self;
    u32 val = strtoul_11ade6c(numStr, nullptr, 10);
    EngineClient_SetCmd(dst, true, g_EmptyStr, val);
}

// @decomp va=0x140258c20 symbol=CModelInfoServer_vfunc2 status=cleaned name=CModelInfoServer::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoServer_vfunc2()
{
    void* tbl = g_ModelTable;
    if (!tbl)
        return -1;
    void** vtbl = *(void***)tbl;
    s32 idx = ((s32 (*)(void*))vtbl[0x48 / 8])(tbl);
    return (idx == 0xffff) ? -1 : idx;
}

struct TraceHandleRef
{
    u64 pad00;
    u32 index; // +0x08
};

// @decomp va=0x14021de80 symbol=CEngineTraceClient_GetCollideable status=cleaned name=CEngineTraceClient::GetCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceClient_GetCollideable(void* self, const TraceHandleRef* ref)
{
    (void)self;
    u32 idx = ref->index;
    void* entList = g_ClientEntityList;
    void** vtbl = *(void***)entList;
    void* ent = ((void* (*)(void*, const u32*))vtbl[0x18 / 8])(entList, &idx);
    void** evtbl = *(void***)ent;
    return ((void* (*)(void*))evtbl[0x10 / 8])(ent);
}

// @decomp va=0x140257df0 symbol=CModelInfoClient_vfunc4 status=cleaned name=CModelInfoClient::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CModelInfoClient_vfunc4(void* self)
{
    void** vtbl = *(void***)self;
    void* mod = ((void* (*)(void*))vtbl[0x08 / 8])(self);
    if (mod)
        return ((const char* (*)(void*, void*))(*(void***)&g_ModelStringTable)[0x20 / 8])(&g_ModelStringTable, mod);
    return g_EmptyModel;
}

// @decomp va=0x140258c90 symbol=CModelInfoClient_vfunc2 status=cleaned name=CModelInfoClient::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoClient_vfunc2(void* self, const void* mod)
{
    (void)self;
    if (!mod)
        return -1;
    void* tbl = g_ClientModelTable;
    if (!tbl)
        return -1;
    void** vtbl = *(void***)tbl;
    s32 idx = ((s32 (*)(void*, const void*))vtbl[0x48 / 8])(tbl, mod);
    return (idx == 0xffff) ? -1 : idx;
}

#pragma pack(push, 1)
struct ClientSlot
{
    u8 pad00[0x171];
    u16 word171;     // +0x171
    u8 pad173[0x01];
    s32 dword174;    // +0x174
    s32 dword178;    // +0x178
    s32 dword17c;    // +0x17c
    u8 pad180[0x18b98];
    u8 flag18d18;    // +0x18d18
    u8 pad18d19[0x57];
    u8 flag18d70;    // +0x18d70
    u8 pad18d71[0x1bcb7];
};
#pragma pack(pop)
static_assert(sizeof(ClientSlot) == 0x34a28, "ClientSlot");

struct Vec3f_ec { float x, y, z; };

// @decomp va=0x140204070 symbol=CEngineClient_vfunc58 status=cleaned name=CEngineClient::vfunc_58 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc58(void* self, Vec3f_ec* out)
{
    (void)self;
    void** vtbl = *(void***)&g_ClientMgr;
    s32 slot = ((s32 (*)(void*))vtbl[0x28 / 8])(&g_ClientMgr);
    const Vec3f_ec* src = (const Vec3f_ec*)((u8*)&g_ClientVecBase + (s64)slot * 0x34a28);
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

// @decomp va=0x1402027e0 symbol=CEngineClient_vfunc36 status=cleaned name=CEngineClient::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc36(void* self)
{
    (void)self;
    void** vtbl = *(void***)&g_ClientMgr;
    s32 slot = ((s32 (*)(void*))vtbl[0x28 / 8])(&g_ClientMgr);
    ClientSlot* c = &((ClientSlot*)&g_ClientMgr)[slot];
    if (c->dword178 > g_ClientThreshold || c->flag18d18)
        return c->dword17c + 1;
    return c->dword178;
}

struct EngineClient370State
{
    u8 pad00[0x6c];
    s32 val6c; // +0x6c
};

extern void* g_ViewRenderA;                // 0x141739ef8
extern EngineClient370State* g_ViewStateA; // 0x141737ea8
extern EngineClient370State* g_ViewStateB; // 0x14173b718
extern void* g_ViewRenderB;                // 0x14173ccb8
extern __m128 g_ViewClearVec;              // 0x14b37c980

// @decomp va=0x1401fffd0 symbol=CEngineClient_vfunc370 status=cleaned name=CEngineClient::vfunc_370 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc370(void* self, bool clear)
{
    (void)self;
    if (clear)
    {
        void* a = g_ViewRenderA;
        ((void (*)(void*, s32))(*(void***)a)[0x80 / 8])(a, 0);
        EngineClient370State* st = g_ViewStateA;
        g_ViewClearVec = _mm_setzero_ps();
        void* b = g_ViewRenderB;
        ((void (*)(void*, s32))(*(void***)b)[0x80 / 8])(b, st->val6c);
    }
    else
    {
        EngineClient370State* st = g_ViewStateB;
        void* b = g_ViewRenderB;
        ((void (*)(void*, s32))(*(void***)b)[0x80 / 8])(b, st->val6c);
    }
}

struct ClientEventMsg
{
    u8 pad00[0x20];
    s32 a20;      // +0x20
    s32 a24;      // +0x24
    s32 a28;      // +0x28
    s32 a2c;      // +0x2c
    s32 a30;      // +0x30
    u8 data34[1]; // +0x34
};

struct ClientState18
{
    u8 pad00[0x88];
    s32 state; // +0x88
};

// @decomp va=0x14028e840 symbol=CClientState_vfunc18 status=cleaned name=CClientState::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_vfunc18(ClientState18* self, ClientEventMsg* msg)
{
    if (self->state < 2)
        return false;
    void* sink = g_ClientEventSink;
    void** vtbl = *(void***)sink;
    ((void (*)(void*, s32, s32, void*, s32, s32, s32))vtbl[0x158 / 8])(
        sink, msg->a20, msg->a24, msg->data34, msg->a28, msg->a2c, msg->a30);
    return true;
}

struct ConVarHolder
{
    u8 pad00[0x58];
    const char* strVal; // +0x58
};

extern ConVarHolder* g_ConVar_23b540; // 0x141739188

// @decomp va=0x14023b540 symbol=Engine_ForwardIfActive status=cleaned name=sub_14023b540 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ForwardIfActive()
{
    if (g_EngineFlags_23b540 & 0x1000)
        return;
    const char* s = g_ConVar_23b540->strVal;
    if (!s)
        s = g_EmptyStr;
    if (s[0] != 0)
        return;
    void* src = g_EngineSrc_23b540;
    void* res = ((void* (*)(void*))(*(void***)src)[0x78 / 8])(src);
    void* dst = g_EngineDst_23b540;
    ((void (*)(void*, void*))(*(void***)dst)[0x70 / 8])(dst, res);
}

struct NetStrTableObj
{
    u8 pad00[0x48];
    void* primary;   // +0x48
    void* secondary; // +0x50
};

// @decomp va=0x14025d0f0 symbol=CNetworkStringTable_vfunc10 status=cleaned name=CNetworkStringTable::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CNetworkStringTable_vfunc10(NetStrTableObj* self, s32 idx)
{
    void* tbl = self->primary;
    if (self->secondary && idx < -1)
    {
        tbl = self->secondary;
        idx = -idx;
    }
    void** vtbl = *(void***)tbl;
    if (((bool (*)(void*, s32))vtbl[0x20 / 8])(tbl, idx))
        return ((void* (*)(void*, s32))(*(void***)tbl)[0x18 / 8])(tbl, idx);
    return nullptr;
}

struct HandleSlot1f1660
{
    u8 valid;     // +0x00
    u8 pad01[0x07];
    void* handle; // +0x08
};

struct AsyncObj1f1660
{
    HandleSlot1f1660* slot;                 // +0x00
    s32 state;                              // +0x08
    u32 pad0c;
    u64 pad10;
    void (*callback)(u32 code, void* data); // +0x18
    u8 pad20[0x40];
    u32 code;                               // +0x60
    u8 data[1];                             // +0x64
};

// @decomp va=0x1401f1660 symbol=AsyncObj_Close status=cleaned name=sub_1401f1660 subsys=engine_core
extern "C" DECOMP_NOINLINE void AsyncObj_Close(AsyncObj1f1660* self)
{
    if (self->callback && (self->state == 1 || self->state == 3))
        self->callback(self->code, self->data);
    HandleSlot1f1660* s = self->slot;
    CloseHandle(s->handle);
    s->handle = (void*)-1;
    s->valid = 0;
    self->state = 0;
}
} // namespace ag_u11
