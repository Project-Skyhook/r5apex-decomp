// Source Engine client entities: logging, MD5 hashing, UI asset loading, entity property setter,
// and Squirrel player enumeration helpers (200-399 B).
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVarsLike
{
    u8  pad_00[0x34];
    s32 m_maxClients34;
};

struct ConVarInt
{
    u8    pad_00[0x68];
    float m_fVal;
    s32   m_nVal;
};

struct LogInfo908
{
    s32         m_type00;
    u32         pad_04;
    const char* m_file08;
    u8          pad_10[0x08];
    u32         m_flags18;
};

struct LogCtx908
{
    u8          pad_00[0x10];
    const char* m_name10;
};

typedef void (*LogCb908)(const char*, const char*, const char*, bool, bool, bool, bool, const char*);

struct Logger908
{
    u8       pad_00[0x30];
    LogCb908 m_cb30;
};

struct MD5Ctx
{
    u32 m_state[4];
    u32 m_bits[2];
    u8  m_buf[0x40];
};

struct Param6E7
{
    void* m_obj;
    u16   m_idx;
    u16   pad_0A;
    s32   m_type;
    u32   pad_10;
    s32   m_comp;
};

struct Obj16
{
    u64 a;
    u64 b;
};

struct SqObj
{
    s32 type;
    u32 pad_04;
    union
    {
        s32   nVal;
        float fVal;
        u64   uVal;
    };
};

struct SqSub8EF
{
    u8    pad_00[0x4428];
    void* m_p4428;
    u8    pad_4430[8];
    s32   m_n4438;
};

struct SqVM8EF
{
    u8        pad_00[0x58];
    SqObj*    m_stackBase58;
    SqSub8EF* m_sub60;
};

struct EntRefVtbl
{
    u8    pad_00[0x30];
    void* (*GetEnt)(void* self);
};
struct EntRef
{
    EntRefVtbl* vtbl;
};

struct PlayerVtbl
{
    u8  pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct Player8EF
{
    PlayerVtbl* vtbl;
    u8          pad_08[0x50];
    u8          m_flags58;
    u8          pad_59[0x397];
    s32         m_team3F0;
    u8          pad_3F4[0x33C];
    u8          m_b730;
    u8          m_b731;
    u8          pad_732[0x2CE];
    u32         m_handleA00;
    u8          pad_A04[0x183C];
    u8*         m_p2240;
};

struct EntWrapVtbl
{
    u8         pad_00[0x550];
    Player8EF* (*GetPlayer550)(void* self);
};
struct EntWrap
{
    EntWrapVtbl* vtbl;
};
} // namespace

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVarsLike* g_14171f448;
    extern u32 g_1423880e0;

    extern const char* g_14131a530[];

    extern ConVarInt* g_142323fb8;
    extern u32 sub_14046ea40(u32 id);
    extern void sub_14046e940(MD5Ctx* ctx, const void* data, u32 len);
    extern void sub_14046e150(MD5Ctx* ctx, const u8* block);

    extern void sub_1408ddb70(const char* fmt, ...);
    extern s32 sub_140466d30(const char* a, const char* b);
    extern void* sub_14046cd60(const char* s);
    extern void* sub_14046cd70(const char* s);
    extern void* sub_140442170(void* asset);

    extern void sub_141062040(SqVM8EF* vm, s32 n);
    extern Obj16* sub_1407d9330(Player8EF* ent);
    extern void sub_141065150(SqVM8EF* vm, Obj16 obj);
    extern void sub_1410621f0(SqVM8EF* vm, s32 idx);
    extern void sub_141055b50(void* p, SqVM8EF* vm);
    extern bool sub_14082d8a0(s32 a, s32 b);
}

static FORCEINLINE bool StartsWithNoCase(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int ca = *a++;
        int cb = *b++;
        if (ca != cb)
        {
            if ((unsigned)(ca - 'a') <= 25u)
                ca -= 32;
            if ((unsigned)(cb - 'a') <= 25u)
                cb -= 32;
            if (ca != cb)
                return false;
        }
        if (!ca)
            return true;
    }
    return true;
}

static FORCEINLINE void* GetEntRefByIndex(s64 idx)
{
    if (idx <= -2)
        return g_EntityList_141f33f58[0x3FFE - idx].m_pEntity;
    if (idx >= 0)
        return g_EntityList_141f33f58[idx].m_pEntity;
    return nullptr;
}

static FORCEINLINE Player8EF* GetPlayerByIndex(s32 idx)
{
    if (idx < 1 || idx > g_14171f448->m_maxClients34)
        return nullptr;
    EntRef* r = (EntRef*)GetEntRefByIndex(idx);
    if (!r)
        return nullptr;
    EntWrap* w = (EntWrap*)r->vtbl->GetEnt(r);
    return w ? w->vtbl->GetPlayer550(w) : nullptr;
}

static FORCEINLINE void GetSqInt(SqVM8EF* vm, s32 idx, s32* out)
{
    SqObj* o = &vm->m_stackBase58[idx];
    if (o->type & 0x04000000)
        *out = (o->type == 0x05000004) ? (s32)o->fVal : o->nVal;
}

static FORCEINLINE bool MatchTeamFilter(u32 filterTeam, u32 entTeam)
{
    if (filterTeam == (u32)-1)
        return true;
    if (filterTeam == (u32)-2)
        return entTeam != 1;
    return filterTeam == entTeam;
}

static FORCEINLINE bool CheckState2240(Player8EF* p)
{
    u32 s = *(u32*)(p->m_p2240 + g_1423880e0);
    return (s & 0xFFFFFFF9u) == 0 && s != 6;
}

static void SetParamValueImpl(Param6E7* self, float val)
{
    s32 type = self->m_type;
    float buf[4];
    if (type == 1)
    {
        (*(void (**)(void*, u16, float))(*(u8**)self->m_obj + 0x3B8))(self->m_obj, self->m_idx, val);
    }
    else if (type == 0)
    {
        (*(void (**)(void*, u16, s32))(*(u8**)self->m_obj + 0x3B0))(self->m_obj, self->m_idx, (s32)val);
    }
    else if (self->m_comp < type)
    {
        switch (type)
        {
        case 2:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x370))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3C0))(self->m_obj, self->m_idx, buf);
            break;
        case 3:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x378))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3D0))(self->m_obj, self->m_idx, buf);
            break;
        case 4:
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x380))(self->m_obj, self->m_idx, buf);
            buf[self->m_comp] = val;
            (*(void (**)(void*, u16, float*))(*(u8**)self->m_obj + 0x3E0))(self->m_obj, self->m_idx, buf);
            break;
        }
    }
}

// @decomp va=0x140908670 symbol=sub_140908670 status=cleaned subsys=client_entities
extern "C" void sub_140908670(Logger908* self, LogCtx908* ctx, LogInfo908* info, s32 mode, const char* fmt, ...)
{
    if (!self->m_cb30)
        return;
    const char* file = "empty";
    const char* name = "empty";
    u32 flags = 0;
    if (info)
    {
        file = info->m_file08 ? info->m_file08 : "NULL";
        flags = info->m_flags18;
        name = ctx->m_name10;
    }
    char buf[0x1000];
    va_list args;
    va_start(args, fmt);
    int n = _vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    if (n < 0 || n >= (int)sizeof(buf))
        buf[sizeof(buf) - 1] = '\0';
    self->m_cb30(
        name,
        file,
        g_14131a530[info->m_type00],
        (flags & 0x2100u) != 0,
        ((flags >> 10) & 1) != 0,
        mode != 1,
        mode == 2,
        buf);
}

// @decomp va=0x1408ac6d0 symbol=sub_1408ac6d0 status=cleaned subsys=client_entities
extern "C" void sub_1408ac6d0(u8* self)
{
    u32 h;
    if (g_142323fb8->m_nVal)
    {
        h = sub_14046ea40(*(u32*)self);
    }
    else
    {
        MD5Ctx ctx;
        ctx.m_state[0] = 0x67452301;
        ctx.m_state[1] = 0xEFCDAB89;
        ctx.m_state[2] = 0x98BADCFE;
        ctx.m_state[3] = 0x10325476;
        ctx.m_bits[0] = 0;
        ctx.m_bits[1] = 0;
        sub_14046e940(&ctx, self + 0x260, 4);
        sub_14046e940(&ctx, self + 8, 4);
        sub_14046e940(&ctx, self + 0xC, 0xC);
        sub_14046e940(&ctx, self + 0x264, 4);
        u32 idx = (ctx.m_bits[0] >> 3) & 0x3F;
        u8* p = ctx.m_buf + idx;
        *p++ = 0x80;
        u32 rem = 0x3F - idx;
        if (rem < 8)
        {
            memset(p, 0, rem);
            sub_14046e150(&ctx, ctx.m_buf);
            memset(ctx.m_buf, 0, 56);
        }
        else
        {
            memset(p, 0, rem - 8);
        }
        *(u32*)(ctx.m_buf + 56) = ctx.m_bits[0];
        *(u32*)(ctx.m_buf + 60) = ctx.m_bits[1];
        sub_14046e150(&ctx, ctx.m_buf);
        h = ctx.m_state[0];
    }
    *(u32*)(self + 0x184) = h & 0x7FFFFFFFu;
}

// @decomp va=0x1406e7720 symbol=sub_1406e7720 status=cleaned subsys=client_entities
extern "C" void sub_1406e7720(Param6E7* self, float val)
{
    SetParamValueImpl(self, val);
}

// @decomp va=0x140720ea0 symbol=RuiCl_LoadAsset status=cleaned subsys=client_entities
extern "C" void* RuiCl_LoadAsset(const char* name)
{
    if (!StartsWithNoCase(name, "ui/", 3))
    {
        sub_1408ddb70("Asset \"%s\" doesn't start with \"ui/\"", name);
        return nullptr;
    }
    const char* ext = nullptr;
    const char* p = name;
    while (*p)
    {
        if (*p == '.')
            ext = p;
        else if (*p == '\\' || *p == '/')
            ext = nullptr;
        ++p;
    }
    if (sub_140466d30(ext ? ext : p, ".rpak") != 0)
    {
        sub_1408ddb70("Asset \"%s\" doesn't end with \".rpak\"", name);
        return nullptr;
    }
    void* (*hashFn)(const char*) = ((uintptr_t)name & 3) ? sub_14046cd70 : sub_14046cd60;
    void* h = hashFn(name);
    if (h)
    {
        void* asset = sub_140442170(h);
        if (asset)
            return asset;
    }
    sub_1408ddb70("Couldn't find asset \"%s\"", name);
    return nullptr;
}

// @decomp va=0x1408eebb0 symbol=sub_1408eebb0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eebb0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1)
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408eefe0 symbol=sub_1408eefe0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eefe0(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408ef440 symbol=sub_1408ef440 status=cleaned subsys=client_entities
extern "C" s32 sub_1408ef440(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || !CheckState2240(p))
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408ef780 symbol=sub_1408ef780 status=cleaned subsys=client_entities
extern "C" s32 sub_1408ef780(SqVM8EF* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || p->m_team3F0 == 1 || !CheckState2240(p) || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408eee60 symbol=sub_1408eee60 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eee60(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !sub_14082d8a0(team, p->m_team3F0))
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408eece0 symbol=sub_1408eece0 status=cleaned subsys=client_entities
extern "C" s32 sub_1408eece0(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0))
            continue;
        Obj16* obj = sub_1407d9330(p);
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

// @decomp va=0x1408cb790 symbol=sub_1408cb790 status=cleaned subsys=client_entities
extern "C" s32 sub_1408cb790(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0) || !CheckState2240(p))
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    return 1;
}

// @decomp va=0x1408cb910 symbol=sub_1408cb910 status=cleaned subsys=client_entities
extern "C" s32 sub_1408cb910(SqVM8EF* vm)
{
    s32 team;
    GetSqInt(vm, 1, &team);
    sub_141062040(vm, 0);
    for (s32 i = 1; i <= g_14171f448->m_maxClients34; ++i)
    {
        Player8EF* p = GetPlayerByIndex(i);
        if (!p || !MatchTeamFilter(team, p->m_team3F0) || !CheckState2240(p) || p->m_b730)
            continue;
        Obj16* obj = sub_1407d9330(p);
        if (!obj)
            continue;
        sub_141065150(vm, *obj);
        sub_1410621f0(vm, -2);
    }
    return 1;
}
