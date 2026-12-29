// Shared weapons, combat, and entity factory helper functions.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct EntInfo48_w3e_ws {
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x24];
};

struct ClientEntInfo_w3e_ws {
    void* m_pEntity;
    u32 m_SerialNumber;
    u8 pad0c[0x14];
};

struct ServerWep_w3e_ws {
    u8 pad00[0x2454];
    s32 m_mode;
    u8 pad2458[0x4fa];
    u8 m_bFlags[4];
};

struct ScriptVariant_w3e_ws {
    union {
        u64 val;
        bool bVal;
    };
    u16 pad08;
    u16 pad0a;
    u16 flags;
    u16 type;

    __forceinline ScriptVariant_w3e_ws() : bVal(false), flags(0), type(6) {}
    __forceinline ScriptVariant_w3e_ws(u64 v) : val(v), flags(0), type(0x23) {}
};

struct SQHolder_w3e_ws {
    u8 pad00[0x08];
    void* vmWrap;
};

struct IMemAlloc_w3e_ws {
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct NotifyWep_w3e_ws {
    void** vtbl;
    u8 pad08[0x11e8];
    u32 m_hOwner;
};

struct GrapplePlayer_w3e_ws {
    struct Vtbl {
        void* pad[0x550 / 8];
        GrapplePlayer_w3e_ws* (*GetPlayer)(GrapplePlayer_w3e_ws*);
    }* vtbl;
    u8 pad08[0x27b0];
    bool grappleAttached;   // +0x27b8
    u8 pad27b9[0x47];
    bool grappleActive;     // +0x2800
    u8 pad2801[0x24b];
    s32 currentAnim;        // +0x2a4c
    bool animPlaying;       // +0x2a50
    u8 pad2a51[0x6eb];
    u32 hProxy;             // +0x313c
};

extern "C" {
    extern EntInfo48_w3e_ws g_entList48_w3e_ws[0x10000];
    extern ClientEntInfo_w3e_ws g_clientEntList_w3e_ws[0x10000];
    extern void* g_ClientScriptFn_w3e_ws;
    extern SQHolder_w3e_ws* g_pClientVM_w3e_ws;
    extern IMemAlloc_w3e_ws* g_pMemAlloc_w3e_ws;

    const char* GetKey_7bee60_w3e_ws(void* self);
    s32 FindItem_c18a70_w3e_ws(void* ctx, const char* key, s32 a, s32 b, void* c);
    void SetItemF_c19290_w3e_ws(void* ent, void* ctx, s32 idx, float val);
    void SetItemF2_c193c0_w3e_ws(void* ent, void* ctx, s32 idx, float v0, float v1);

    s32 Wep_SelectAct1_w3e_ws(ServerWep_w3e_ws* self, s32 base);
    s32 Wep_SelectAct2_w3e_ws(ServerWep_w3e_ws* self, s32 target);
    bool Wep_PlayAct_w3e_ws(ServerWep_w3e_ws* self, s32 act);

    u64 Ent_GetClientScriptInst_w3e_ws(void* ent);
    void Script_Call_w3e_ws(void* vm, void* fn, ScriptVariant_w3e_ws* args, s32 nargs, ScriptVariant_w3e_ws* ret, void* nullPtr);
    void SQ_ReleaseTable_w3e_ws(void* tbl, u64 val);
    void Mem_Free_w3e_ws(u64 ptr, s32 sz);

    IMemAlloc_w3e_ws* __fastcall CreateGlobalMemAlloc_w3e_ws();
    u8* __fastcall SrvEntCtor_ff9850_w3e_ws(u8* p);
    bool __fastcall SrvEntInit_ce4cd0_w3e_ws(u8* p, void* name);
    void __fastcall SrvEntDtor_ffad20_w3e_ws(u8* p);

    void* __fastcall FactoryMemset_119ffd0_w3e_ws(void* p, s32 val, size_t sz);
    void* __fastcall SrvEntCtor_fbc8a0_w3e_ws(void* p);
    bool __fastcall SrvEntInit_ce4cd0_str_w3e_ws(void* p, const char* name);
    void __fastcall SrvEntDestroy_fbcb00_w3e_ws(void* p, s32 flags);

    bool Wep_CheckOwnerSub_w3e_ws(void* sub, NotifyWep_w3e_ws* self);
    void Wep_OnOwnerValid_w3e_ws(NotifyWep_w3e_ws* self, s32 zero);

    void Warning_w3e_ws(const char* fmt, ...);
    s32 LookupSeq_7c4cb0_w3e_ws(void* proxy, const char* name);
    const char* GetModelName_7dbd40_w3e_ws(void* proxy);
    void PlayGrappleSeq_9d5290_w3e_ws(GrapplePlayer_w3e_ws* player, s32 seq, s32 negOne);
    bool ValidateAmmo_101dd90_w3e_ws(u8* weapon, s32 type, const char* name);

    struct SubObj_w3e_ws {
        void* vtbl;
        s32 a;
        u8 pad[0xc];
        s32 b;
        s32 c;
    };
    struct EntityF815_w3e_ws {
        struct Methods {
            void* first;
            void (*destroy)(EntityF815_w3e_ws*, s32);
            void* reserved[23];
            bool (*init)(EntityF815_w3e_ws*, const char*);
        };
        Methods* volatile methods;
        u8 pad[0x58 - 8];
        volatile s16 index;
        u8 base[0xb10 - 0x5a];
        SubObj_w3e_ws sub1;
        u8 pad_b30[8];
        SubObj_w3e_ws sub2;
        u8 pad_b58[0x18];
        volatile s32 f_b70;
        volatile bool b74;
        volatile bool b75;
        u8 pad_b76[2];
        volatile s32 f_b78;
        u8 pad_b7c[4];
    };
    struct EntGlobals_w3e_ws {
        u8 pad[0x78];
        s16* changeFlags;
    };
    extern EntityF815_w3e_ws::Methods g_vt0_f815_w3e_ws;
    extern EntityF815_w3e_ws::Methods g_vt1_f815_w3e_ws;
    extern EntityF815_w3e_ws::Methods g_vt2_f815_w3e_ws;
    extern EntGlobals_w3e_ws* g_pEntGlobals_w3e_ws;
    void __fastcall SrvEntCtor_e0d910_w3e_ws(EntityF815_w3e_ws* e);
}

static __forceinline void InitSubObj_w3e_ws(SubObj_w3e_ws* s, void* v) {
    *reinterpret_cast<volatile s32*>(&s->a) = 0;
    *reinterpret_cast<volatile s32*>(&s->b) = -1;
    *reinterpret_cast<volatile s32*>(&s->c) = 0;
    *reinterpret_cast<void* volatile*>(&s->vtbl) = v;
}

template<class T>
static __forceinline void SetNetField_w3e_ws(EntityF815_w3e_ws* e, volatile T& f, T v) {
    f = v;
    s16 idx = e->index;
    if (idx != -1) {
        _InterlockedOr16(g_pEntGlobals_w3e_ws->changeFlags + 32 + idx, 0x200);
    }
}

static __forceinline void* LookupEnt48_w3e_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_entList48_w3e_ws[i].m_SerialNumber == static_cast<s32>(h >> 16)) {
        return g_entList48_w3e_ws[i].m_pEntity;
    }
    return nullptr;
}

static __forceinline void* LookupClient_w3e_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    ClientEntInfo_w3e_ws* e = &g_clientEntList_w3e_ws[static_cast<u16>(h)];
    return (e->m_SerialNumber == (h >> 16)) ? e->m_pEntity : nullptr;
}

// @decomp va=0x141036160 size=143 status=cleaned symbol=EntItemSetF_1036160_w3e
extern "C" DECOMP_NOINLINE void EntItemSetF_1036160_w3e(u8* self, void* ctx, float val) {
    const char* key = GetKey_7bee60_w3e_ws(self);
    s32 idx = FindItem_c18a70_w3e_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemF_c19290_w3e_ws(LookupEnt48_w3e_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, val);
    }
}

// @decomp va=0x1410361f0 size=162 status=cleaned symbol=EntItemSetF2_10361f0_w3e
extern "C" DECOMP_NOINLINE void EntItemSetF2_10361f0_w3e(u8* self, void* ctx, float v0, float v1) {
    const char* key = GetKey_7bee60_w3e_ws(self);
    s32 idx = FindItem_c18a70_w3e_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemF2_c193c0_w3e_ws(LookupEnt48_w3e_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, v0, v1);
    }
}

// @decomp va=0x14100dd30 size=204 status=cleaned symbol=ServerWep_PlayAnim_w3e
extern "C" DECOMP_NOINLINE void ServerWep_PlayAnim_w3e(ServerWep_w3e_ws* self, bool a, bool b, s32 off) {
    s32 mode = self->m_mode;
    s32 base = (static_cast<u32>(mode - 1) <= 2 && self->m_bFlags[mode] != 0)
        ? (0x1d4 + mode)
        : 0x1d4;
    s32 act = Wep_SelectAct1_w3e_ws(self, base);
    if (act == 0x1d4 || !Wep_PlayAct_w3e_ws(self, act)) {
        Wep_PlayAct_w3e_ws(self, 0x1d4);
    }
    s32 base2;
    if (b) {
        base2 = a ? 0x205 : 0x1ff;
    } else {
        base2 = a ? 0x1f9 : 0x1f3;
    }
    s32 target = base2 + off;
    s32 act2 = Wep_SelectAct2_w3e_ws(self, target);
    if (act2 == target || !Wep_PlayAct_w3e_ws(self, act2)) {
        Wep_PlayAct_w3e_ws(self, target);
    }
}

// @decomp va=0x1409d9a70 size=291 status=cleaned symbol=Script_CheckPair_Client_w3e
extern "C" DECOMP_NOINLINE bool Script_CheckPair_Client_w3e(void* entA, void* entB) {
    void* fn = g_ClientScriptFn_w3e_ws;
    if (!fn) {
        return true;
    }
    ScriptVariant_w3e_ws ret;
    ret.bVal = false;
    u64 instB = Ent_GetClientScriptInst_w3e_ws(entB);
    u64 instA = Ent_GetClientScriptInst_w3e_ws(entA);

    ScriptVariant_w3e_ws args[2];
    args[0].val = instA;
    args[0].flags = 0;
    args[0].type = 0x23;
    args[1].flags = 0;
    args[1].type = 0x23;
    args[1].val = instB;

    Script_Call_w3e_ws(g_pClientVM_w3e_ws, fn, args, 2, &ret, nullptr);

    bool result = false;
    u16 type = ret.type;
    u64 val = ret.val;
    if (type == 6) {
        result = ret.bVal;
    } else if (type == 0x23 && (*reinterpret_cast<u32*>(val) & 0x8000000u)) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(g_pClientVM_w3e_ws->vmWrap) + 0x60);
        SQ_ReleaseTable_w3e_ws(sub + 0x4050, val);
    }

    if (ret.flags & 1) {
        switch (static_cast<s16>(type)) {
        case 0x22:
        case 0x29:
            Mem_Free_w3e_ws(val, 1);
            break;
        case 0x23:
            Mem_Free_w3e_ws(val, 8);
            break;
        }
    }
    return result;
}

// @decomp va=0x141020c60 size=198 status=cleaned symbol=CEntityFactory_1020c60_w3e
extern "C" DECOMP_NOINLINE void* CEntityFactory_1020c60_w3e(void*, void* name) {
    if (!g_pMemAlloc_w3e_ws) {
        g_pMemAlloc_w3e_ws = CreateGlobalMemAlloc_w3e_ws();
    }
    u8* raw = static_cast<u8*>(g_pMemAlloc_w3e_ws->Allocate(0x2a80));
    std::memset(raw, 0, 0x2a80);
    u8* ent = raw ? SrvEntCtor_ff9850_w3e_ws(raw) : nullptr;
    if (!SrvEntInit_ce4cd0_w3e_ws(ent, name)) {
        if (ent) {
            SrvEntDtor_ffad20_w3e_ws(ent);
            if (!g_pMemAlloc_w3e_ws) {
                g_pMemAlloc_w3e_ws = CreateGlobalMemAlloc_w3e_ws();
            }
            g_pMemAlloc_w3e_ws->Free(ent);
            return nullptr;
        }
    }
    if (!ent) {
        _ReadWriteBarrier();
        return nullptr;
    }
    return ent + 0x40;
}

// @decomp va=0x140fdf610 size=166 status=cleaned symbol=CEntityFactory_fdf610_w3e
extern "C" DECOMP_NOINLINE void* CEntityFactory_fdf610_w3e(void*, const char* name) {
    if (!g_pMemAlloc_w3e_ws) {
        g_pMemAlloc_w3e_ws = CreateGlobalMemAlloc_w3e_ws();
    }
    void* storage = g_pMemAlloc_w3e_ws->Allocate(0x59c0);
    FactoryMemset_119ffd0_w3e_ws(storage, 0, 0x59c0);
    void* ent = storage ? SrvEntCtor_fbc8a0_w3e_ws(storage) : nullptr;
    if (!SrvEntInit_ce4cd0_str_w3e_ws(ent, name)) {
        if (ent) {
            SrvEntDestroy_fbcb00_w3e_ws(ent, 1);
            return nullptr;
        }
    }
    if (!ent) {
        _ReadWriteBarrier();
        return nullptr;
    }
    return static_cast<u8*>(ent) + 0x40;
}

// @decomp va=0x140fffcb0 size=101 status=cleaned symbol=ServerWep_NotifyOwner_fffcb0_w3e
extern "C" DECOMP_NOINLINE void ServerWep_NotifyOwner_fffcb0_w3e(NotifyWep_w3e_ws* self) {
    u32 h = self->m_hOwner;
    if (h == ~0u) {
        return;
    }
    EntInfo48_w3e_ws* e = &g_entList48_w3e_ws[static_cast<u16>(h)];
    if (e->m_SerialNumber != static_cast<s32>(h >> 16)) {
        return;
    }
    NotifyWep_w3e_ws* owner = static_cast<NotifyWep_w3e_ws*>(e->m_pEntity);
    if (!owner) {
        return;
    }
    using GetSubFn = void* (__fastcall*)(NotifyWep_w3e_ws*);
    if (Wep_CheckOwnerSub_w3e_ws(reinterpret_cast<GetSubFn>(owner->vtbl[0xa58 / 8])(owner), self)) {
        Wep_OnOwnerValid_w3e_ws(self, 0);
    }
}

// @decomp va=0x1409d5460 size=348 status=cleaned symbol=PlayGrappleAttachedAnim_Cli_w3e
extern "C" DECOMP_NOINLINE void PlayGrappleAttachedAnim_Cli_w3e(GrapplePlayer_w3e_ws* ent, const char* name) {
    GrapplePlayer_w3e_ws* player = ent ? ent->vtbl->GetPlayer(ent) : nullptr;
    if (!player) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): Given entity is not a player\n");
    }
    if (!name || !*name) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): No animation given\n");
    }
    void* proxy = LookupClient_w3e_ws(player->hProxy);
    if (!proxy) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): No predicted first person proxy on player\n");
    }
    s32 seq = LookupSeq_7c4cb0_w3e_ws(proxy, name);
    if (seq <= -1) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): Animation sequence '%s' not found on model '%s'\n", name, GetModelName_7dbd40_w3e_ws(proxy));
    }
    if (player->currentAnim && player->currentAnim != 5) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): Player is already playing an animation\n");
    }
    if (!player->grappleActive) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): Player's grapple is not active\n");
    }
    if (!player->grappleAttached) {
        return Warning_w3e_ws("PlayGrappleAttachedAnimation(): Player's grapple is not attached\n");
    }
    PlayGrappleSeq_9d5290_w3e_ws(player, seq, -1);
    player->animPlaying = true;
}

// @decomp va=0x14101dec0 size=142 status=cleaned symbol=Server_GetWeaponPrimaryAmmoCount_w3e
extern "C" DECOMP_NOINLINE s32 Server_GetWeaponPrimaryAmmoCount_w3e(u8* weapon, s32 type) {
    if (!ValidateAmmo_101dd90_w3e_ws(weapon, type, "GetWeaponPrimaryAmmoCount")) {
        return 0;
    }
    s32 result;
    if (!type) {
        result = *reinterpret_cast<s32*>(weapon + 0x1228);
    } else {
        u8* owner = static_cast<u8*>(LookupEnt48_w3e_ws(*reinterpret_cast<u32*>(weapon + 0x11f0)));
        u8* data = *reinterpret_cast<u8**>(weapon + 0x15a8);
        s32 idx = *reinterpret_cast<s32*>(data + 0x268);
        result = reinterpret_cast<s32*>(owner + 0x6b28)[idx];
    }
    return result;
}

// @decomp va=0x140f815c0 size=394 status=cleaned symbol=CEntityFactory_f815c0_w3e
extern "C" DECOMP_NOINLINE void* CEntityFactory_f815c0_w3e(void*, const char* name) {
    if (!g_pMemAlloc_w3e_ws) {
        g_pMemAlloc_w3e_ws = CreateGlobalMemAlloc_w3e_ws();
    }
    void* storage = g_pMemAlloc_w3e_ws->Allocate(0xb80);
    FactoryMemset_119ffd0_w3e_ws(storage, 0, 0xb80);
    auto* e = reinterpret_cast<EntityF815_w3e_ws*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage) {
        SrvEntCtor_e0d910_w3e_ws(e);
        e->methods = &g_vt0_f815_w3e_ws;
        InitSubObj_w3e_ws(&e->sub1, &g_vt1_f815_w3e_ws);
        InitSubObj_w3e_ws(&e->sub2, &g_vt2_f815_w3e_ws);
        e->f_b70 = 0;
        SetNetField_w3e_ws(e, e->b74, false);
        SetNetField_w3e_ws(e, e->b75, false);
        SetNetField_w3e_ws(e, e->f_b78, 0);
    } else {
        e = nullptr;
    }
    if (!e->methods->init(e, name)) {
        e->methods->destroy(e, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(e) + 0x40;
}

// @decomp va=0x140fdffd0 size=92 status=cleaned symbol=UtlVec48_FastRemove_fdffd0_w3e
extern "C" DECOMP_NOINLINE void UtlVec48_FastRemove_fdffd0_w3e(u8* self, long long idx) {
    struct Elem48 { u8 data[48]; };
    struct Vec48 { Elem48* mem; u8 pad[0x318]; long long count; };
    Vec48* v = reinterpret_cast<Vec48*>(self);
    if (v->count <= 0) {
        return;
    }
    if (idx != v->count - 1) {
        v->mem[idx] = v->mem[v->count - 1];
    }
    --v->count;
}
