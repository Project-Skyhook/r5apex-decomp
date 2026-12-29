// Source Engine client entities: ambient generic, handle cleanup, entity queries, and render checks (200-399 B).
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVarsLike
{
    u8    pad_00[0x10];
    float m_curTime10;
    u8    pad_14[0x1C];
    float m_f30;
    s32   m_maxClients34;
};

struct ConVarInt
{
    u8  pad_00[0x68];
    float m_fVal;
    s32 m_nVal;
};

struct HashNode5E2
{
    u32 m_next;
    u32 m_pad;
    u64 m_hash;
    u8  m_val[0x20];
};

struct Ambient5E2
{
    u8  pad_00[0xA08];
    u64 m_soundHashA08;
};

struct DebugOverlayMgr
{
    void* m_a00;
    void* m_b08;
};

struct DebugLinePacket
{
    void* m_self;
    Vec3  m_v1;
    Vec3  m_v2;
    Vec3  m_v3;
    Vec3  m_v4;
    float m_f38;
    u8    m_b3C;
};

struct PlayerSubVtbl
{
    u8 pad_00[0x4B8];
    bool (*IsActive)(void* self);
};
struct PlayerSub { PlayerSubVtbl* vtbl; };

struct Player5C2Vtbl
{
    u8 pad_00[0x550];
    PlayerSub* (*GetSub)(void* self);
};
struct Player5C2 { Player5C2Vtbl* vtbl; };

struct Ent5C2Vtbl
{
    u8 pad_00[0x30];
    Player5C2* (*GetPlayer)(void* self);
};
struct Ent5C2 { Ent5C2Vtbl* vtbl; };

struct Graph916
{
    u8  pad_0000[0x2DF0];
    u16 m_adj[0x8000];
    u16 m_count[0x400];
    u32 m_offset[0x3FF];
    u16 m_visited[0xBFD];
    u16 m_depth[0x3FF];
    s32 m_state[0x400];
};

struct Node84C
{
    u32      m_handle;
    u32      m_pad;
    Node84C* m_next;
};
struct List84C
{
    u8       pad_00[0x08];
    Node84C* m_head;
};
struct Mgr84CVtbl
{
    u8 pad_00[0x08];
    List84C* (*Find)(void* self, void* ent);
};
struct Mgr84C { Mgr84CVtbl* vtbl; };
struct Ent84C
{
    u8  pad_00[0x8BC];
    u32 m_flags8BC;
};

struct Ent6C3Vtbl
{
    u8 pad_00[0x328];
    void (*OnUpdate)(void* self);
    u8 pad_330[0x70];
    void (*OnFloat)(void* self, float v);
};
struct Ent6C3
{
    Ent6C3Vtbl* vtbl;
    u8          pad_08[0xB48];
    u8          m_flagsB50;
    u8          pad_B51[0x28B];
    u32         m_hDDC;
    u32         m_hDE0;
    u8          pad_DE4[0xED];
    u8          m_bitsED1;
};

struct Ent883Vtbl
{
    u8 pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
    u8 pad_2C8[0x3F0];
    bool (*IsSpecial)(void* self);
};
struct Ent883
{
    Ent883Vtbl* vtbl;
    u8          pad_08[0x9E0];
    u64         m_mask9E8;
    u8          pad_9F0[0x9E0];
    s32         m_mode13D0;
};
struct Filter883
{
    u8 pad_00[0x2488];
    u8 m_sameTeam;
    u8 m_enemyTeam;
    u8 m_neutral;
    u8 m_special;
};

struct Engine85EVtbl
{
    u8 pad_00[0x7B0];
    bool (*IsPlayingDemo)(void* self);
};
struct Engine85E { Engine85EVtbl* vtbl; };
struct Ent85E
{
    u8  pad_00[0x452];
    u8  m_b452;
    u8  pad_453[0x1311];
    s32 m_n1764;
    u8  pad_1768[0xAD8];
    u8* m_p2240;
    u8  pad_2248[0x5B8];
    u8  m_b2800;
};

struct Arg84D
{
    u8    pad_00[0x28];
    float m_f28;
    u8    pad_2C[0x34];
    void* m_p60;
};
struct Ent84DVtbl
{
    u8 pad_00[0x2F8];
    bool (*Check2F8)(void* self, void* arg);
    u8 pad_300[0x370];
    float (*GetFloat670)(void* self);
};
struct Ent84D
{
    Ent84DVtbl* vtbl;
    u8          pad_08[0x138];
    Vec3        m_v140;
    u8          pad_14C[0x284];
    Vec3        m_v3D0;
};

struct Render5FCVtbl
{
    u8 pad_00[0x20];
    bool (*ShouldDraw)(void* self);
};
struct Render5FC { Render5FCVtbl* vtbl; };
struct Ent5FCVtbl
{
    u8 pad_00[0x138];
    bool (*Check138)(void* self);
    bool (*Check140)(void* self);
    u8 pad_148[0x280];
    bool (*Check3C8)(void* self);
    u8 pad_3D0[0x218];
    bool (*Check5E8)(void* self);
    u8 pad_5F0[0x208];
    bool (*Check7F8)(void* self);
};
struct Ent5FC
{
    Ent5FCVtbl* vtbl;
    u8          pad_08[0x08];
    Render5FC   m_render10;
    u8          pad_18[0x72C];
    s32         m_n744;
    u8          pad_748[0x2E6];
    u8          m_bA2E;
};
struct Spec5FCVtbl
{
    u8 pad_00[0x110];
    bool (*Check110)(void* self, s32 idx);
};
struct Spec5FC { Spec5FCVtbl* vtbl; };

struct Obj16 { u64 a, b; };
struct Slot8EF { u8 pad_00[8]; u32 m_handle; };
struct EntRefVtbl
{
    u8 pad_00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntRef { EntRefVtbl* vtbl; };
struct EntListVtbl
{
    u8 pad_00[0x28];
    EntRef* (*GetByHandle28)(void* self, const u32* h);
};
struct EntList { EntListVtbl* vtbl; };
struct SqSub8EF
{
    u8    pad_00[0x4428];
    void* m_p4428;
    u8    pad_4430[8];
    s32   m_n4438;
};
struct SqVM8EF
{
    u8        pad_00[0x60];
    SqSub8EF* m_sub60;
};
struct Ent8EF
{
    u8  pad_00[0x58];
    u32 m_flags58;
    u8  pad_5C[0x6D4];
    u8  m_b730;
};

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVarsLike* g_14171f448;

    extern u32 g_Buckets5E2_14d4e0ae8[];
    extern HashNode5E2* g_Nodes5E2_14d4e4ae8;
    extern void sub_1408ddb70(const char* fmt, ...);

    extern DebugOverlayMgr* g_Mgr63C_1417242e8;
    extern u8 g_Flag63C_14d4dd016;
    extern void sub_14069aee0(void* self, const DebugLinePacket* pkt);
    extern void sub_14063c0f0(void* self, const Vec3* a, const Vec3* b, const Vec3* c, const Vec3* d, float f);

    extern Graph916 g_Graph_164c7c9c0;

    extern Mgr84C* g_Mgr84C_142322ce8;
    extern Node84C* g_Free84C_14232b490;
    extern s32 g_Count84C_14232b47c;
    extern void sub_14084c870(Ent84C* self, void* target);
    extern void sub_14084c500(Ent84C* self, s32 zero);

    extern bool sub_1406c3800(void* p);

    extern Engine85E* g_14d415040;
    extern u32 g_1423880e0;
    extern bool sub_140869ea0(Ent85E* self);
    extern void sub_140858710(Ent85E* self, Vec3* out, bool flag);
    extern void sub_140856db0(Ent85E* self, Vec3* out);
    extern s32 sub_14085d900(Ent85E* self, const Vec3* a, const Vec3* b, float dist, u8 flag);

    extern void sub_140620060(Ent84D* self);
    extern void sub_14061ef30(Ent84D* self, const Vec3* v);
    extern void sub_14084eeb0(Ent84D* self, void* arg);
    extern ConVarInt* g_14231ed78;

    extern ConVarInt* g_141f20b88;
    extern Spec5FC g_1422d0710;

    extern EntList g_1421b3fa8;
    extern s32 g_164c7c8f8;
    extern Slot8EF** g_164c7c8e0;
    extern void sub_141062040(SqVM8EF* vm, s32 n);
    extern Obj16* sub_1407d9330(Ent8EF* ent);
    extern void sub_141065150(SqVM8EF* vm, Obj16 obj);
    extern void sub_1410621f0(SqVM8EF* vm, s32 idx);
    extern void sub_141055b50(void* p, SqVM8EF* vm);
}

static FORCEINLINE u64 Fnv1aLowerDot(const char* s)
{
    u64 h = 0xCBF29CE484222325ull;
    for (; *s; ++s)
    {
        u8 c = (u8)*s;
        if ((u8)(c - 'A') <= 25u)
            c += 32;
        else if (c == '.')
            c = '_';
        h *= 0x100000001B3ull;
        h ^= c;
    }
    return h;
}

static FORCEINLINE void* ResolveHandleRef(const u32& h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
    return (e->m_SerialNumber == (s32)(h >> 16)) ? e->m_pEntity : nullptr;
}

static FORCEINLINE void* ResolveHandleDirect(const u32& h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    if (g_EntityList_141f33f58[h & 0xFFFFu].m_SerialNumber == (s32)(h >> 16))
        return g_EntityList_141f33f58[h & 0xFFFFu].m_pEntity;
    return nullptr;
}

static FORCEINLINE void VectorAdd(Vec3* out, const Vec3& a, const Vec3& b)
{
    out->x = a.x + b.x;
    out->y = a.y + b.y;
    out->z = a.z + b.z;
}
} // namespace

// @decomp va=0x1405e2cb0 symbol=sub_1405e2cb0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_1405e2cb0(Ambient5E2* self, const char* name)
{
    if (!name || !name[0])
    {
        sub_1408ddb70("Empty soundName specified for AmbientGeneric.");
        return;
    }

    u64 h = Fnv1aLowerDot(name);
    u32 idx = g_Buckets5E2_14d4e0ae8[h & 0xFFF];
    HashNode5E2* node = &g_Nodes5E2_14d4e4ae8[idx];
    while (node->m_hash != h && node->m_next != 0)
        node = &g_Nodes5E2_14d4e4ae8[node->m_next];

    u64 h2 = Fnv1aLowerDot(name);
    if (!h2)
    {
        sub_1408ddb70("Tried to set soundName %s for the AmbientGeneric, but no corresponding soundID could be found.", name);
        return;
    }
    self->m_soundHashA08 = h2;
}

// @decomp va=0x14063c5d0 symbol=sub_14063c5d0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14063c5d0(
    void* self, const Vec3* v1, const Vec3* v2, const Vec3* v3, const Vec3* v4, float f)
{
    if (g_Mgr63C_1417242e8 && g_Mgr63C_1417242e8->m_a00 && g_Mgr63C_1417242e8->m_b08 && g_Flag63C_14d4dd016)
    {
        DebugLinePacket pkt;
        pkt.m_self = self;
        pkt.m_v1.x = v1->x; pkt.m_v1.y = v1->y; pkt.m_v1.z = v1->z;
        pkt.m_v2.x = v2->x; pkt.m_v2.y = v2->y; pkt.m_v2.z = v2->z;
        pkt.m_v3.x = v3->x; pkt.m_v3.y = v3->y; pkt.m_v3.z = v3->z;
        pkt.m_v4.x = v4->x; pkt.m_v4.y = v4->y; pkt.m_v4.z = v4->z;
        pkt.m_f38 = f;
        pkt.m_b3C = 0;
        sub_14069aee0(self, &pkt);
        return;
    }
    sub_14063c0f0(self, v1, v2, v3, v4, f);
}

// @decomp va=0x1405c22a0 symbol=sub_1405c22a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1405c22a0()
{
    s32 count = 0;
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Ent5C2* e = nullptr;
        if (i >= 1 && i <= g_14171f448->m_maxClients34)
        {
            s64 idx = (s64)i;
            if (idx <= -2)
                e = (Ent5C2*)g_EntityList_141f33f58[0x3FFF - idx].m_pEntity;
            else if (idx >= 0)
                e = (Ent5C2*)g_EntityList_141f33f58[idx].m_pEntity;
        }
        if (e)
        {
            Player5C2* p = e->vtbl->GetPlayer(e);
            if (p)
            {
                PlayerSub* s = p->vtbl->GetSub(p);
                if (s && s->vtbl->IsActive(s))
                    ++count;
            }
        }
    }
    return count;
}

// @decomp va=0x140916350 symbol=sub_140916350 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_140916350(u32 node, u32 minDepth)
{
    s32 st = g_Graph_164c7c9c0.m_state[node];
    if (st == -3)
    {
        g_Graph_164c7c9c0.m_state[node] = -2;
        return;
    }
    if (st != -4)
        return;

    u16* adj = &g_Graph_164c7c9c0.m_adj[g_Graph_164c7c9c0.m_offset[node]];
    for (u32 i = 0; i < g_Graph_164c7c9c0.m_count[node]; ++i)
    {
        u16* pn = &adj[i];
        ++g_Graph_164c7c9c0.m_visited[*pn];
        if (g_Graph_164c7c9c0.m_visited[*pn] == 1 && g_Graph_164c7c9c0.m_depth[*pn] >= minDepth)
            sub_140916350(*pn, minDepth);
    }
    g_Graph_164c7c9c0.m_state[node] = -1;
}

// @decomp va=0x14084c9a0 symbol=sub_14084c9a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14084c9a0(Ent84C* self)
{
    if (!(self->m_flags8BC & 1) || !g_Mgr84C_142322ce8)
        return;

    List84C* list = g_Mgr84C_142322ce8->vtbl->Find(g_Mgr84C_142322ce8, self);
    if (!list)
        return;

    for (Node84C* cur = list->m_head; cur && cur != (Node84C*)list; )
    {
        Node84C* next = cur->m_next;
        sub_14084c870(self, ResolveHandleRef(cur->m_handle));
        --g_Count84C_14232b47c;
        *(Node84C**)cur = g_Free84C_14232b490;
        g_Free84C_14232b490 = cur;
        cur = next;
    }
    sub_14084c500(self, 0);
}

// @decomp va=0x1406c3880 symbol=sub_1406c3880 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_1406c3880(Ent6C3* self)
{
    bool active = sub_1406c3800(ResolveHandleDirect(self->m_hDDC)) || sub_1406c3800(ResolveHandleDirect(self->m_hDE0));
    bool cur = (self->m_bitsED1 >> 3) & 1;
    if (active != cur)
    {
        self->m_bitsED1 = (self->m_bitsED1 & ~0x08) | ((u8)active << 3);
        self->m_bitsED1 &= ~0x04;
        if ((self->m_bitsED1 & 0x08) && (self->m_flagsB50 & 0x08))
            self->vtbl->OnFloat(self, -1293.0f);
        self->vtbl->OnUpdate(self);
    }
}

// @decomp va=0x1408838f0 symbol=sub_1408838f0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool sub_1408838f0(Ent883* a, Ent883* b, Filter883* flt, s32 mode)
{
    s32 ta = a->vtbl->GetTeam(a);
    s32 tb = b->vtbl->GetTeam(b);
    if ((u32)ta <= 1u) { if (!flt->m_neutral) return false; }
    else if (tb == ta) { if (!flt->m_sameTeam) return false; }
    else if (!flt->m_enemyTeam) return false;
    if (!(static_cast<volatile Ent883*>(b)->m_mask9E8 & a->m_mask9E8)) return false;
    if (a->vtbl->IsSpecial(a) && !flt->m_special) return false;
    s32 ma = a->m_mode13D0;
    if (ma == 3 && mode != 3) return false;
    return ma == 4 || mode == 4 || ma == mode;
}

// @decomp va=0x14085e8c0 symbol=sub_14085e8c0 status=cleaned subsys=client_entities
extern "C" s32 sub_14085e8c0(Ent85E* self, bool flag)
{
    if (g_14d415040->vtbl->IsPlayingDemo(g_14d415040))
        return 0;
    if (self->m_b452 == 12)
        return 0;
    if (self->m_n1764 && !sub_140869ea0(self))
        return 0;
    if (self->m_b2800)
        return 0;
    s32 st = *(s32*)(self->m_p2240 + g_1423880e0);
    float dist = 0.0f;
    if (st == 0 || st == 2 || st == 4)
        dist = 210.0f;
    else if (st == 1 || st == 3)
        dist = 450.0f;
    if (dist == 0.0f)
        return 0;
    Vec3 a, b;
    sub_140858710(self, &a, true);
    sub_140856db0(self, &b);
    return sub_14085d900(self, &a, &b, dist, flag);
}

// @decomp va=0x14084ddb0 symbol=shared_vfunc_84ddb0 status=cleaned subsys=client_entities
extern "C" void shared_vfunc_84ddb0(Ent84D* self, Arg84D* arg, Vec3* out)
{
    if ((double)arg->m_f28 <= 0.7)
        return;
    sub_140620060(self);
    VectorAdd(out, self->m_v140, self->m_v3D0);
    void* p = arg->m_p60;
    if (self->vtbl->GetFloat670(self) * g_14231ed78->m_fVal * g_14171f448->m_f30 > out->z)
    {
        sub_140620060(self);
        Vec3 v = self->m_v140;
        v.z = 0.0f;
        sub_14061ef30(self, &v);
    }
    if (self->vtbl->Check2F8(self, p))
        sub_14084eeb0(self, p);
}

// @decomp va=0x1405fc6f0 symbol=sub_1405fc6f0 status=cleaned subsys=client_entities
extern "C" bool sub_1405fc6f0(Ent5FC* self)
{
    if (!self->m_n744 && !self->vtbl->Check140(self) && !self->vtbl->Check7F8(self) && !self->vtbl->Check138(self))
        return true;
    if (self->vtbl->Check3C8(self))
        return true;
    if (!self->m_render10.vtbl->ShouldDraw(&self->m_render10))
        return true;
    if (self->vtbl->Check5E8(self))
    {
        if (self->m_bA2E)
            return false;
        return g_141f20b88->m_nVal != 0;
    }
    if (g_1422d0710.vtbl->Check110(&g_1422d0710, -1))
    {
        if (self->vtbl->Check140(self) || self->vtbl->Check138(self))
            return true;
    }
    return false;
}

// @decomp va=0x1408efae0 symbol=sub_1408efae0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408efae0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 0; i < g_164c7c8f8; ++i)
    {
        Slot8EF* s = g_164c7c8e0[i];
        if (!s)
            continue;
        u32 h = s->m_handle;
        EntRef* ref = g_1421b3fa8.vtbl->GetByHandle28(&g_1421b3fa8, &h);
        if (!ref)
            continue;
        Ent8EF* ent = (Ent8EF*)ref->vtbl->GetEnt(ref);
        if (!ent || (ent->m_flags58 & 1) || ent->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(ent);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    if (!vm->m_sub60->m_n4438)
        return 1;
    sub_141055b50(vm->m_sub60->m_p4428, vm);
    return -1;
}
