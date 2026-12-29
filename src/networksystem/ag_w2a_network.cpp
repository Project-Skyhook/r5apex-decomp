// Source Engine: Network server queries, persistence field accessors, client state, registry, and event trace helpers.
#include "tier0/platform.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" void __fastcall Engine_FreeSized(void* ptr, size_t size); // 0x14117fcf0

// =============================================================================
// 0x1403456e0 sprintf_s<256>
// =============================================================================
// @decomp va=0x1403456e0 symbol=sprintf_s_256 status=cleaned name=sprintf_s<256> subsys=network
extern "C" DECOMP_NOINLINE s32 sprintf_s_256(char* dst, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 n = vsprintf_s(dst, 256, fmt, args);
    va_end(args);
    return n;
}

// =============================================================================
// 0x140302b80 NetLag_GetWindow
// =============================================================================
struct NetLagObj
{
    u8 pad00[0x334];
    s32 windowTicks; // +0x334
    u8 pad338[0x40];
    f32 windowTime;  // +0x378
};

extern f32 g_NetTickInterval;

// @decomp va=0x140302b80 symbol=NetLag_GetWindow status=cleaned name=sub_140302b80 subsys=network
extern "C" DECOMP_NOINLINE f32 __fastcall NetLag_GetWindow(const NetLagObj* self, s32 curTick)
{
    s32 winTicks = self->windowTicks;
    if (!winTicks)
        return 0.0f;
    f32 t = self->windowTime;
    s32 startTick = (s32)((t / g_NetTickInterval) + 0.5f);
    if (curTick - startTick < winTicks)
        return 0.0f;
    return t;
}

// =============================================================================
// 0x1402d6cb0 Span_ApproxEqual
// =============================================================================
struct SpanRange
{
    u8 pad00[0x2c];
    s32 start; // +0x2c
    s32 end;   // +0x30
};

struct ConVarIntSpan
{
    u8 pad00[0x6c];
    s32 tol; // +0x6c
};

extern ConVarIntSpan* g_pSpanTolCvar;

// @decomp va=0x1402d6cb0 symbol=Span_ApproxEqual status=cleaned name=sub_1402d6cb0 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall Span_ApproxEqual(const SpanRange* a, const SpanRange* b)
{
    s32 lenA = a->end - a->start;
    s32 lenB = b->end - b->start;
    if (lenA == lenB)
        return true;
    if (abs(lenA - lenB) <= g_pSpanTolCvar->tol && a->start <= b->start && a->end <= b->end)
        return true;
    return false;
}

// =============================================================================
// 0x1403066d0 CClient::vfunc_3
// =============================================================================
struct SignonMsg
{
    u8 pad00[0x20];
    s32 state;      // +0x20
    s32 spawncount; // +0x24
};

struct CClientServerRef
{
    u8 pad00[0x3b8];
    s32 spawncount; // +0x3b8
};

struct CClientObj3
{
    u8 pad00[0x368];
    CClientServerRef* server; // +0x368
    u8 pad370[0x38];
    s32 maxState;             // +0x3a8
};

extern "C" void __fastcall CClient_Reconnect(u8* base); // 0x140303580
extern "C" bool __fastcall CClient_SetSignonState(u8* base, s32 state); // 0x1403032d0

// @decomp va=0x1403066d0 symbol=CClient_vfunc_3 status=cleaned name=CClient::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CClient_vfunc_3(CClientObj3* self, SignonMsg* msg)
{
    s32 state = msg->state;
    if (state == 9)
        return true;
    if (state > 2 && msg->spawncount != self->server->spawncount)
    {
        CClient_Reconnect(reinterpret_cast<u8*>(self) - 8);
        return true;
    }
    if (state > self->maxState)
    {
        CClient_Reconnect(reinterpret_cast<u8*>(self) - 8);
        return true;
    }
    return CClient_SetSignonState(reinterpret_cast<u8*>(self) - 8, state);
}

// =============================================================================
// 0x140315640 CVEngineServer::vfunc_143
// =============================================================================
struct SvClientSlot143
{
    u8 pad00[0x358];
    s32 userId; // +0x358
    u8 pad35c[0x4a164];
};

extern SvClientSlot143 g_SvClientSlots[];
extern "C" void __fastcall Client_DisconnectReason(SvClientSlot143* client, s32 reason); // 0x1403049c0

// @decomp va=0x140315640 symbol=CVEngineServer_vfunc_143 status=cleaned name=CVEngineServer::vfunc_143 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CVEngineServer_vfunc_143(void* self, s16 idx)
{
    (void)self;
    if ((u16)(idx - 1) >= 0x80u)
        Client_DisconnectReason(nullptr, 2);
    else
        Client_DisconnectReason(&g_SvClientSlots[idx - 1], 2);
}

// =============================================================================
// 0x1402cb480 CTextureListPanel::vfunc_37
// =============================================================================
extern void* g_TextureListPanelVtbl[];
extern void* g_pActiveTextureListPanel;
extern "C" void __fastcall Panel_Destroy(void* self); // 0x1404a4cd0

// @decomp va=0x1402cb480 symbol=CTextureListPanel_vfunc_37 status=cleaned name=CTextureListPanel::vfunc_37 subsys=network
extern "C" DECOMP_NOINLINE void* __fastcall CTextureListPanel_vfunc_37(void* self, u32 flags)
{
    g_pActiveTextureListPanel = nullptr;
    *reinterpret_cast<void***>(self) = g_TextureListPanelVtbl;
    Panel_Destroy(self);
    if (flags & 1)
        Engine_FreeSized(self, 0x430);
    return self;
}

// =============================================================================
// 0x140315d50 / 0x140315da0 / 0x140315e00 / 0x140315e50 CVEngineServer::vfunc_187..190
// =============================================================================
struct SvPersistenceClient
{
    u8 pad00[0x3b0];
    s32 signonState;  // +0x3b0
    u8 pad3b4[0x208];
    s32 persistState; // +0x5bc
    u8 pad5c0[0x56];
    u8 persistData[1];// +0x616
    u8 pad617[0x49ea9];
};

struct PersistenceFieldDesc
{
    size_t offset; // +0x00
    u8 pad08[0x18];
};

extern SvPersistenceClient g_SvPersistClients[];
extern PersistenceFieldDesc g_PersistFields[];

static __forceinline u8* GetPersistBase(s32 clientIdx)
{
    SvPersistenceClient* c = &g_SvPersistClients[clientIdx];
    if (!c)
        return nullptr;
    if (c->signonState < 2)
        return nullptr;
    if (c->persistState < 5)
        return nullptr;
    return c->persistData;
}

// @decomp va=0x140315d50 symbol=CVEngineServer_vfunc_187 status=cleaned name=CVEngineServer::vfunc_187 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_187(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return base[g_PersistFields[fieldIdx].offset] != 0;
}

// @decomp va=0x140315da0 symbol=CVEngineServer_vfunc_188 status=cleaned name=CVEngineServer::vfunc_188 subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CVEngineServer_vfunc_188(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return *reinterpret_cast<s32*>(base + g_PersistFields[fieldIdx].offset);
}

// @decomp va=0x140315e00 symbol=CVEngineServer_vfunc_189 status=cleaned name=CVEngineServer::vfunc_189 subsys=network
extern "C" DECOMP_NOINLINE f32 __fastcall CVEngineServer_vfunc_189(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return *reinterpret_cast<f32*>(base + g_PersistFields[fieldIdx].offset);
}

// @decomp va=0x140315e50 symbol=CVEngineServer_vfunc_190 status=cleaned name=CVEngineServer::vfunc_190 subsys=network
extern "C" DECOMP_NOINLINE const char* __fastcall CVEngineServer_vfunc_190(void* self, s32 clientIdx, size_t fieldIdx)
{
    (void)self;
    u8* base = GetPersistBase(clientIdx);
    return reinterpret_cast<const char*>(base + g_PersistFields[fieldIdx].offset);
}

// =============================================================================
// 0x140353a20 CLC_AntiCheat::vfunc_5
// =============================================================================
struct CLC_AntiCheatObj
{
    u8 pad00[0x20];
    void* data; // +0x20
    u32 count;  // +0x28
};

extern "C" void __fastcall BFWrite_WriteUBitLong_AC(void* buf, u32 val, s32 bits); // 0x14046d090
extern "C" bool __fastcall BFWrite_WriteBytes_AC(void* buf, const void* data, size_t len); // 0x14046d130

// @decomp va=0x140353a20 symbol=CLC_AntiCheat_vfunc_5 status=cleaned name=CLC_AntiCheat::vfunc_5 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CLC_AntiCheat_vfunc_5(CLC_AntiCheatObj* self, void* buf)
{
    BFWrite_WriteUBitLong_AC(buf, (u16)self->count, 16);
    u64 count = self->count;
    return BFWrite_WriteBytes_AC(buf, self->data, count * sizeof(u64));
}

// =============================================================================
// 0x14030be60 AstGroup_VisitNet
// =============================================================================
struct AstNetNode
{
    s32 kind;                  // +0x00
    u8 pad04[0x6c];
    struct AstNetGroup* child; // +0x70
    u8 pad78[0x10];
};

struct AstNetGroup
{
    AstNetNode* items; // +0x00
    s32 count;         // +0x08
};

extern "C" void __fastcall AstNetGroup_Process(AstNetGroup* grp, void* ctx, s32 flag); // 0x14030bd30

// @decomp va=0x14030be60 symbol=AstGroup_VisitNet status=cleaned name=sub_14030be60 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall AstGroup_VisitNet(AstNetGroup* self, void* ctx)
{
    AstNetGroup_Process(self, ctx, 0);
    for (s32 i = 0; i < self->count; ++i)
    {
        AstNetNode* node = &self->items[i];
        if (node->kind == 10)
            AstGroup_VisitNet(node->child, ctx);
    }
}

// =============================================================================
// 0x14031cbd0 NetAuth_IsAdminOrOwner
// =============================================================================
struct AuthUserObj
{
    s32 valid;     // +0x00
    u8 pad04[0x498];
    char role[64]; // +0x49c
};

extern AuthUserObj* g_pAuthUser;

// @decomp va=0x14031cbd0 symbol=NetAuth_IsAdminOrOwner status=cleaned name=sub_14031cbd0 subsys=network
extern "C" DECOMP_NOINLINE bool NetAuth_IsAdminOrOwner(void)
{
    AuthUserObj* user = g_pAuthUser;
    const char* role = (user && user->valid) ? user->role : "";
    if (strcmp(role, "admin") == 0)
        return true;
    return strcmp(role, "owner") == 0;
}

// =============================================================================
// 0x1403453e0 CGameUIFuncs::GetButtonCodeForBind
// =============================================================================
struct IInputSystem
{
    void** vtable;
};

extern IInputSystem* g_pInputSystem;
extern "C" bool __fastcall Input_FindBind(const char* bind, s32* outKey, s32* outSlot, s32 player, s32 a, s32 b); // 0x140241900

// @decomp va=0x1403453e0 symbol=CGameUIFuncs_GetButtonCodeForBind status=cleaned name=CGameUIFuncs::GetButtonCodeForBind subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CGameUIFuncs_GetButtonCodeForBind(void* self, const char* bind, s32 player)
{
    (void)self;
    s32 key, slot;
    if (bind && Input_FindBind(bind, &key, &slot, player, 0, -1))
    {
        typedef void* (__fastcall* GetKeyNameFn)(IInputSystem*, s32);
        typedef s32 (__fastcall* GetCodeFn)(IInputSystem*, void*);
        void* name = reinterpret_cast<GetKeyNameFn>(g_pInputSystem->vtable[0xc8 / 8])(g_pInputSystem, key);
        return reinterpret_cast<GetCodeFn>(g_pInputSystem->vtable[0xd0 / 8])(g_pInputSystem, name);
    }
    return 0;
}

// =============================================================================
// 0x140336600 CRegistry::ReadString
// =============================================================================
struct CRegistryObj
{
    u8 pad00[0x08];
    bool valid; // +0x08
    u8 pad09[0x07];
    void* hkey; // +0x10
};

extern char g_RegStrBuf[0x200];
extern "C" __declspec(dllimport) s32 __stdcall RegQueryValueExA_Imp(void* hkey, const char* name, void* reserved, u32* type, char* data, u32* cbData);

// @decomp va=0x140336600 symbol=CRegistry_ReadString status=cleaned name=CRegistry::ReadString subsys=network
extern "C" DECOMP_NOINLINE const char* __fastcall CRegistry_ReadString(CRegistryObj* self, const char* keyName, const char* defaultVal)
{
    g_RegStrBuf[0] = 0;
    u32 cbData = 0x200;
    if (!self->valid)
        return defaultVal;
    u32 type;
    if (RegQueryValueExA_Imp(self->hkey, keyName, nullptr, &type, g_RegStrBuf, &cbData) != 0)
        return defaultVal;
    if (type != 1)
        return defaultVal;
    return g_RegStrBuf;
}

// =============================================================================
// 0x140315770 CVEngineServer::vfunc_93
// =============================================================================
extern void* g_pPlaylistMgr93;
extern void* g_pActivePlaylist93;
extern "C" const char* __fastcall Playlist_GetVarString93(
    void* mgr, void* active, const char* key, bool defVal); // 0x140278190

// @decomp va=0x140315770 symbol=CVEngineServer_vfunc_93 status=cleaned name=CVEngineServer::vfunc_93 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CVEngineServer_vfunc_93(
    void* /*self*/, const char* key, bool defVal)
{
    if (g_pPlaylistMgr93)
    {
        const char* val = Playlist_GetVarString93(g_pPlaylistMgr93, g_pActivePlaylist93, key, defVal);
        if (val)
        {
            if (val[0] == '\0')
                return false;
            if (val[0] == '1')
                return true;
            return strcmp(val, "true") == 0;
        }
    }
    return defVal;
}

// =============================================================================
// 0x140310cd0 Server_SendClientUpdate
// =============================================================================
struct ClientObj310
{
    u8 pad00[0x3b0];
    s32 signonState; // +0x3b0
};

struct UpdateMsgInner310
{
    u8 pad00[0x04];
    s32 id;
};

struct UpdateMsg310
{
    u8 pad00[0x08];
    UpdateMsgInner310* inner;
};

struct SlotPair310
{
    s32 a;
    s32 b;
};

extern ClientObj310* g_pClients310[];
extern SlotPair310 g_ClientPairs310[];
extern UpdateMsg310* g_pUpdateMsg310;
extern "C" void __fastcall Client_SendUpdateA310(ClientObj310* c, UpdateMsg310* msg, s32 a, s32 b); // 0x140307270
extern "C" void __fastcall Client_SendUpdateB310(ClientObj310* c, s32 id); // 0x1403079f0

// @decomp va=0x140310cd0 symbol=Server_SendClientUpdate status=cleaned name=sub_140310cd0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall Server_SendClientUpdate(size_t idx)
{
    ClientObj310* c = g_pClients310[idx];
    if (c->signonState < 2)
        return;
    UpdateMsg310* msg = g_pUpdateMsg310;
    Client_SendUpdateA310(c, msg, g_ClientPairs310[idx].a, g_ClientPairs310[idx].b);
    Client_SendUpdateB310(c, msg->inner->id);
}

// =============================================================================
// 0x14034c2e0 EventTrace_StampSlot
// =============================================================================
struct EventSlot34c
{
    u64 timestamp;
    u8 pad08[0xd0];
};

extern CRITICAL_SECTION g_EventCS34c;
extern EventSlot34c g_EventSlots34c[];
extern "C" u32 __fastcall Plat_MSTime34c(void); // 0x140466c70

// @decomp va=0x14034c2e0 symbol=EventTrace_StampSlot status=cleaned name=sub_14034c2e0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall EventTrace_StampSlot(s32 idx)
{
    u64 t = Plat_MSTime34c();
    EnterCriticalSection(&g_EventCS34c);
    g_EventSlots34c[idx].timestamp = t;
    LeaveCriticalSection(&g_EventCS34c);
}
