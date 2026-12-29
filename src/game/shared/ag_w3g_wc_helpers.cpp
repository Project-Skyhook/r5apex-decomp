// Weapons and combat geometry dirty-list helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct CEntInfo20_w3g_wh {
    void* ptr;
    u32 serial;
    u8 pad0c[0x20 - 0x0c];
};

struct CEntInfo30_w3g_wh {
    void* ptr;
    u32 serial;
    u8 pad0c[0x30 - 0x0c];
};

typedef int s32;

extern "C" {
extern CEntInfo20_w3g_wh g_ClientEntList_w3g_wh[];
extern CEntInfo30_w3g_wh g_ServerEntList_w3g_wh[];
extern u8 g_bSkip_fcce10_w3g_wh;
u8* __fastcall SrvFind_w3g_wh(void* ent);
}

static __forceinline void* LookupClient_w3g_wh(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_ClientEntList_w3g_wh[i].serial == (h >> 16)) {
        return g_ClientEntList_w3g_wh[i].ptr;
    }
    return nullptr;
}

static __forceinline void* LookupServer_w3g_wh(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_ServerEntList_w3g_wh[i].serial == (h >> 16)) {
        return g_ServerEntList_w3g_wh[i].ptr;
    }
    return nullptr;
}

struct DxGeom_w3g_wh {
    u8 pad00[0x20];
    DxGeom_w3g_wh* next;
    DxGeom_w3g_wh** pprev;
    DxGeom_w3g_wh* parent;
    u32 flags;
    u8 pad3c[0x34];
    u8* body;
};

// @decomp va=0x140a816d0 size=134 status=cleaned symbol=dxGeom_MarkMoved_w3g
extern "C" DECOMP_NOINLINE void dxGeom_MarkMoved_w3g(DxGeom_w3g_wh* g) {
    if (g->body) {
        *reinterpret_cast<u64*>(g->body + 0x38) = 0;
    }
    for (DxGeom_w3g_wh* parent = g->parent; parent != nullptr; parent = g->parent) {
        if ((g->flags & 0x41u) == 0x41u) {
            break;
        }
        g->flags |= 0x43u;
        if (g->next) {
            g->next->pprev = g->pprev;
        }
        *g->pprev = g->next;
        DxGeom_w3g_wh** head = reinterpret_cast<DxGeom_w3g_wh**>(reinterpret_cast<u8*>(parent) + 0x2e98);
        g->next = *head;
        g->pprev = head;
        if (*head) {
            (*head)->pprev = &g->next;
        }
        *head = g;
        g = parent;
    }
    g->flags |= 0x43u;
}

// @decomp va=0x1409d55c0 size=129 status=cleaned symbol=Client_CanSpecialMove_w3g
extern "C" DECOMP_NOINLINE bool Client_CanSpecialMove_w3g(u8* self) {
    if (*reinterpret_cast<s32*>(self + 0x2a4c) != 5) {
        return false;
    }
    u8* a = reinterpret_cast<u8*>(LookupClient_w3g_wh(*reinterpret_cast<u32*>(self + 0x313c)));
    void* b = LookupClient_w3g_wh(*reinterpret_cast<u32*>(self + 0x2860));
    if (b != a) {
        return false;
    }
    if (self[0x2800] == 0 && self[0x27bb] == 0) {
        return false;
    }
    return a[0xa2e] != 0;
}

// @decomp va=0x140fcce10 size=111 status=cleaned symbol=Server_CopyEntIndex_w3g
extern "C" DECOMP_NOINLINE void* Server_CopyEntIndex_w3g(void* self, u8* src, void* ret, s32* outIdx) {
    (void)self;
    if (!g_bSkip_fcce10_w3g_wh) {
        void* ent = LookupServer_w3g_wh(*reinterpret_cast<u32*>(src + 0x238));
        u8* found = SrvFind_w3g_wh(ent);
        if (found) {
            *outIdx = *reinterpret_cast<short*>(found + 0x58);
            return ret;
        }
        return nullptr;
    }
    return ret;
}
