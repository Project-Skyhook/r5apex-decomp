// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>
#include "vscript/script_instance.h"

// --- Merged from sh_combat_ops.cpp ---
namespace ag_u0 {
// Shared script predicate invocation helper for entity pairs.

struct ScriptVariant
{
    union
    {
        u64  val;
        bool bVal;
    };
    u16 pad08;
    u16 pad0a;
    u16 flags;  // +0x0c
    u16 type;   // +0x0e

    FORCEINLINE ScriptVariant() : bVal(false), flags(0), type(6) {}
    FORCEINLINE ScriptVariant(u64 v) : val(v), flags(0), type(0x23) {}
};
static_assert(sizeof(ScriptVariant) == 0x10, "ScriptVariant size");

struct SQHolder
{
    u8    pad00[0x08];
    void* vmWrap; // +0x08
};

extern "C" {
extern void*     g_ScriptFn_141725c58;
extern SQHolder* g_pScriptVM_14d4ea680;
u64  Ent_GetScriptInstance_140b5eb70(void* ent);
void Script_Call_141055bf0(void* vm, void* fn, ScriptVariant* args, s32 nargs, ScriptVariant* ret, void* nullPtr);
void SQ_ReleaseTable_140b34440(void* tbl, u64 val);
void Mem_Free_14117fcf0(u64 ptr, s32 sz);
}

// @decomp va=0x140fa1990 symbol=Script_CheckPair_140FA1990 status=cleaned name=sub_140fa1990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Script_CheckPair_140FA1990(void* entA, void* entB)
{
    void* fn = g_ScriptFn_141725c58;
    if (!fn)
        return true;

    ScriptVariant ret;
    ret.bVal = false;
    u64 instB = Ent_GetScriptInstance_140b5eb70(entB);
    u64 instA = Ent_GetScriptInstance_140b5eb70(entA);

    ScriptVariant args[2];
    args[0].val = instA;
    args[0].flags = 0;
    args[0].type = 0x23;
    args[1].flags = 0;
    args[1].type = 0x23;
    args[1].val = instB;

    Script_Call_141055bf0(g_pScriptVM_14d4ea680, fn, args, 2, &ret, nullptr);

    bool result = false;
    u16 type = ret.type;
    u64 val = ret.val;
    if (type == 6)
    {
        result = ret.bVal;
    }
    else if (type == 0x23 && (*reinterpret_cast<u32*>(val) & 0x8000000u))
    {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(g_pScriptVM_14d4ea680->vmWrap) + 0x60);
        SQ_ReleaseTable_140b34440(sub + 0x4050, val);
    }

    if (ret.flags & 1)
    {
        switch (static_cast<s16>(type))
        {
        case 0x22:
        case 0x29:
            Mem_Free_14117fcf0(val, 1);
            break;
        case 0x23:
            Mem_Free_14117fcf0(val, 8);
            break;
        }
    }
    return result;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_10.cpp ---
namespace ag_u1 {
// Shared weapons, combat, and entity factory helper functions.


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
} // namespace ag_u1

// --- Merged from sh_combat_ops_11.cpp ---
namespace ag_u2 {
// Shared weapons/combat Squirrel script bindings.

using namespace ScriptBinding;

struct SQRefObj_w3e_sq {
    void** vtbl;
    u32 refs;
};

struct SQValObj_w3e_sq {
    u32 type;
    u32 flags;
    union {
        s32 nInt;
        void* pPtr;
    };
};

struct SQSharedErr_w3e_sq {
    u8 pad00[0x4428];
    void* err;
    u8 pad4430[8];
    s32 hasErr;
};

struct SQVM_w3e_sq {
    u8 pad00[0x58];
    SQValObj_w3e_sq* args;
    SQSharedErr_w3e_sq* shared;
    u8 pad68[0x10];
    u32 top;
    u8 pad7c[0xc];
    SQValObj_w3e_sq* stack;
};

extern "C" {
    extern SQTypeTag g_EntTypeTag_w3e_sq;

    void PushEntity_w3e_sq(VM* vm, void* ent);
    void* FindEntityA_w3e_sq(const void*, const void*, void*, void*);
    void* FindEntityB_w3e_sq(const void*, const void*, void*, void*, void*);

    bool sq_getent_w3e_sq(SQVM_w3e_sq* vm, void** outEnt);
    void sq_handleerr_w3e_sq(void* err, SQVM_w3e_sq* vm);
}

static __forceinline void SqPushInt_w3e_sq(SQVM_w3e_sq* vm, s32 val) {
    SQValObj_w3e_sq o;
    o.type = 0x5000002u;
    o.flags = 0;
    o.pPtr = nullptr;
    o.nInt = val;
    u32 t = vm->top;
    vm->top = t + 1;
    SQValObj_w3e_sq* d = &vm->stack[t];
    if (d->type & 0x8000000u) {
        SQRefObj_w3e_sq* r = static_cast<SQRefObj_w3e_sq*>(d->pPtr);
        *d = o;
        if (--r->refs == 0) {
            reinterpret_cast<void(*)(SQRefObj_w3e_sq*)>(r->vtbl[1])(r);
        }
    } else {
        *d = o;
    }
}

static __forceinline s32 SqFinish_w3e_sq(SQVM_w3e_sq* vm, s32 ret) {
    SQSharedErr_w3e_sq* s = vm->shared;
    if (!s->hasErr) {
        return ret;
    }
    sq_handleerr_w3e_sq(s->err, vm);
    return -1;
}

// @decomp va=0x140fe1b60 size=128 status=cleaned symbol=SQ_FindByClass_fe1b60_w3e
extern "C" DECOMP_NOINLINE s32 SQ_FindByClass_fe1b60_w3e(VM* vm) {
    const char* s = vm->args[4].stringObject;
    Value arg = vm->args[3];
    void* ent = CastType(vm, &arg, &g_EntTypeTag_w3e_sq);
    const u8* base = reinterpret_cast<const u8*>(vm->args);
    PushEntity_w3e_sq(vm, FindEntityA_w3e_sq(base + 0x14, base + 0x24, ent, const_cast<char*>(s) + 0x40));
    return Finish(vm, 1);
}

// @decomp va=0x140fe1be0 size=141 status=cleaned symbol=SQ_FindByClass2_fe1be0_w3e
extern "C" DECOMP_NOINLINE s32 SQ_FindByClass2_fe1be0_w3e(VM* vm) {
    const char* s2 = vm->args[5].stringObject + 0x40;
    const char* s1 = vm->args[4].stringObject + 0x40;
    Value arg = vm->args[3];
    void* ent = CastType(vm, &arg, &g_EntTypeTag_w3e_sq);
    const u8* base = reinterpret_cast<const u8*>(vm->args);
    PushEntity_w3e_sq(vm, FindEntityB_w3e_sq(base + 0x14, base + 0x24, ent, const_cast<char*>(s1), const_cast<char*>(s2)));
    return Finish(vm, 1);
}

// @decomp va=0x141027e40 size=179 status=cleaned symbol=SQ_Weapon_GetInt1224_w3e
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetInt1224_w3e(SQVM_w3e_sq* vm) {
    void* self;
    if (!sq_getent_w3e_sq(vm, &self)) {
        return -1;
    }
    s32 val = *reinterpret_cast<s32*>(static_cast<u8*>(self) + 0x1ac8) <= 0
        ? 0
        : *reinterpret_cast<s32*>(static_cast<u8*>(self) + 0x1224);
    SqPushInt_w3e_sq(vm, val);
    return SqFinish_w3e_sq(vm, 1);
}
} // namespace ag_u2

// --- Merged from sh_combat_ops_12.cpp ---
namespace ag_u3 {
// Shared weapons and combat helper functions and Squirrel bindings.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct ServerEntEntry_w3f_wd {
    void* ent;
    u32 serial;
    u8 pad0c[0x24];
};

struct SQRefObj_w3f_wd {
    void** vtbl;
    u32 refs;
};

struct SQValObj_w3f_wd {
    u32 type;
    u32 flags;
    union {
        s32 nInt;
        float fFloat;
        const char* str;
        void* pPtr;
    };
};

struct SQSharedErr_w3f_wd {
    u8 pad00[0x4428];
    void* err;
    u8 pad4430[8];
    s32 hasErr;
};

struct SQVM_w3f_wd {
    u8 pad00[0x58];
    SQValObj_w3f_wd* args;
    SQSharedErr_w3f_wd* shared;
    u8 pad68[0x10];
    u32 top;
    u8 pad7c[0xc];
    SQValObj_w3f_wd* stack;
};

extern "C" {
    extern ServerEntEntry_w3f_wd g_ServerEntList_w3f_wd[];

    bool __fastcall sq_getentity_w3f_wd(SQVM_w3f_wd* vm, u8** outEnt);
    void __fastcall sq_handleerr_w3f_wd(void* err, SQVM_w3f_wd* vm);
}

static __forceinline void* ResolveServerEnt_w3f_wd(u32 h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    ServerEntEntry_w3f_wd* e = &g_ServerEntList_w3f_wd[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}

static __forceinline void SqPushInt_w3f_wd(SQVM_w3f_wd* vm, s32 val) {
    SQValObj_w3f_wd o;
    o.type = 0x5000002u;
    o.flags = 0;
    o.pPtr = nullptr;
    o.nInt = val;
    u32 t = vm->top;
    vm->top = t + 1;
    SQValObj_w3f_wd* d = &vm->stack[t];
    if (d->type & 0x8000000u) {
        SQRefObj_w3f_wd* r = static_cast<SQRefObj_w3f_wd*>(d->pPtr);
        *d = o;
        if (--r->refs == 0) {
            reinterpret_cast<void (__fastcall*)(SQRefObj_w3f_wd*)>(r->vtbl[1])(r);
        }
    } else {
        *d = o;
    }
}

static __forceinline s32 SqFinish_w3f_wd(SQVM_w3f_wd* vm, s32 ret) {
    SQSharedErr_w3f_wd* s = vm->shared;
    if (!s->hasErr) {
        return ret;
    }
    sq_handleerr_w3f_wd(s->err, vm);
    return -1;
}

// @decomp va=0x14101dd30 size=81 status=cleaned symbol=CWeaponX_GetPrimaryAmmoCountUnchecked_w3f
extern "C" DECOMP_NOINLINE s32 CWeaponX_GetPrimaryAmmoCountUnchecked_w3f(u8* self, s32 type) {
    if (type == 0) {
        return *reinterpret_cast<s32*>(self + 0x1228);
    }
    u8* owner = static_cast<u8*>(ResolveServerEnt_w3f_wd(*reinterpret_cast<u32*>(self + 0x11f0)));
    u8* data = *reinterpret_cast<u8**>(self + 0x15a8);
    s32 idx = *reinterpret_cast<s32*>(data + 0x268);
    return *reinterpret_cast<s32*>(owner + 0x6b28 + static_cast<s64>(idx) * 4);
}

// @decomp va=0x140fe2c90 size=179 status=cleaned symbol=SQ_Weapon_GetInt15D0_w3f
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetInt15D0_w3f(SQVM_w3f_wd* vm) {
    u8* self;
    if (!sq_getentity_w3f_wd(vm, &self)) {
        return -1;
    }
    s32 val;
    if (self[0x2388] == 0) {
        val = 0;
    } else {
        val = *reinterpret_cast<s32*>(self + 0x15d0);
    }
    SqPushInt_w3f_wd(vm, val);
    return SqFinish_w3f_wd(vm, 1);
}
} // namespace ag_u3

// --- Merged from sh_combat_ops_13.cpp ---
namespace ag_u4 {
// Weapons and combat geometry dirty-list helpers.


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
} // namespace ag_u4

// --- Merged from sh_combat_ops_14.cpp ---
namespace ag_u5 {
// Weapon entity handle lookup, viewmodel updates, game-mode tags, and predicate helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct CEntInfo20_w3h {
    void* ptr;
    u32 serial;
    u8 pad0c[0x20 - 0x0c];
};

struct ConVar_w3h {
    u8 pad00[0x6c];
    s32 nValue;
};

struct GlobalVars_w3h {
    u8 pad00[0x3c];
    s32 maxClients;
};

extern "C" {
extern CEntInfo20_w3h g_ClientEntList_w3h[];
extern GlobalVars_w3h* g_pCliGlobals_w3h;
extern GlobalVars_w3h* g_pSrvGlobals_w3h;
extern ConVar_w3h* g_pConVar_Cmp_w3h;

s32 __fastcall C_WeaponX_vfunc19_w3h(void* wep);
u8* __fastcall FindViewModel_w3h(u8* owner, u8* wep);
s32 __fastcall C_BaseViewModel_vfunc19_w3h(u8* vm);
void __fastcall VM_ApplyBody_w3h(u8* vm, const u8* src, u8* wep);
void __fastcall VM_PostBody_w3h(u8* vm);
bool __fastcall Player_CheckWepSlot_w3h(u8* owner, s32 val);
void __fastcall Wep_ResetSlot_w3h(u8* wep, s32 zero);
void __fastcall Wep_UpdateHidden_w3h(u8* wep);
void __fastcall VM_Refresh_w3h(u8* vm);
s32 __fastcall MatStrCmp_w3h(const char* a, const char* b);
void __fastcall EntityWarn_w3h(const char* msg);
bool __fastcall Wep_Base102_w3h(u8* wep, s32 arg);
}

static __forceinline u8* LookupClientEnt_w3h(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_ClientEntList_w3h[i].serial == (h >> 16)) {
        return static_cast<u8*>(g_ClientEntList_w3h[i].ptr);
    }
    return nullptr;
}

static __forceinline bool IsClientOnly_w3h(u8* ent) {
    if (!ent) {
        EntityWarn_w3h("IsClientOnly called on a null entity.\n");
        return false;
    }
    return ent[0x520] != 0;
}

// @decomp va=0x140a400f0 size=322 status=cleaned symbol=C_WeaponX_GetModelIndices_w3h
extern "C" DECOMP_NOINLINE void C_WeaponX_GetModelIndices_w3h(u8* self, s32* outA, s32* outB, s32* outC) {
    *outC = -1;
    u32 hOwner = *reinterpret_cast<u32*>(self + 0x1300);
    *outA = -1;
    *outB = -1;
    u8* owner = LookupClientEnt_w3h(hOwner);
    if (!owner) {
        return;
    }
    s32 slot = *reinterpret_cast<s32*>(self + 0x1434);
    u8* data;
    s32 a;
    s32 idx;
    if ((slot >= 0 && (data = *reinterpret_cast<u8**>(self + 0x16b8), data[(static_cast<u64>(slot) << 8) + 0x581d8] != 0))
        || *reinterpret_cast<u16*>(self + 0x2806) != 0) {
        a = C_WeaponX_vfunc19_w3h(self);
        idx = *reinterpret_cast<s32*>(self + 0x8);
    } else {
        idx = *reinterpret_cast<s32*>(owner + 0x8);
        a = *reinterpret_cast<s32*>(self + 0x29d4);
    }
    *outA = a;
    *outC = idx;

    void** vt = *reinterpret_cast<void***>(owner);
    u8* sub = reinterpret_cast<u8* (__fastcall*)(u8*)>(vt[0x550 / 8])(owner);
    if (sub) {
        u8* vm = FindViewModel_w3h(sub, self);
        if (vm) {
            *outB = C_BaseViewModel_vfunc19_w3h(vm);
        }
    }

    vt = *reinterpret_cast<void***>(owner);
    u8* sub2 = reinterpret_cast<u8* (__fastcall*)(u8*)>(vt[0x550 / 8])(owner);
    if (sub2) {
        void** vt2 = *reinterpret_cast<void***>(sub2);
        if (reinterpret_cast<bool (__fastcall*)(u8*)>(vt2[0x4b8 / 8])(sub2) && sub2[0x3a92] != 0) {
            u8* vm2 = FindViewModel_w3h(sub2, self);
            if (vm2) {
                *outC = *reinterpret_cast<s32*>(vm2 + 0x8);
            }
        }
    }
}

// @decomp va=0x140a394c0 size=344 status=cleaned symbol=C_WeaponX_UpdateViewModel_w3h
extern "C" DECOMP_NOINLINE void C_WeaponX_UpdateViewModel_w3h(u8* self) {
    u8* owner = LookupClientEnt_w3h(*reinterpret_cast<u32*>(self + 0x1300));
    if (!owner) {
        return;
    }
    void** vt = *reinterpret_cast<void***>(owner);
    u8* vmOwner = reinterpret_cast<u8* (__fastcall*)(u8*)>(vt[0x550 / 8])(owner);
    if (!vmOwner) {
        return;
    }
    u8* vm = FindViewModel_w3h(vmOwner, self);
    if (!vm) {
        return;
    }
    s32 slot = *reinterpret_cast<s32*>(self + 0x1434);
    u8* data = *reinterpret_cast<u8**>(self + 0x16b8);
    const u8* src;
    if (slot >= 0 && *(src = data + 0x579d8 + (static_cast<u64>(slot) << 8)) != 0) {
        // use slot table
    } else {
        src = data + 0x6e4 + *reinterpret_cast<u16*>(self + 0x2804);
    }
    VM_ApplyBody_w3h(vm, src, self);
    VM_PostBody_w3h(vm);
    if (*reinterpret_cast<s32*>(self + 0x1354) == -1 && Player_CheckWepSlot_w3h(vmOwner, *reinterpret_cast<s32*>(self + 0x29c0))) {
        Wep_ResetSlot_w3h(self, 0);
    }
    s32 mode = *reinterpret_cast<s32*>(self + 0x13fc);
    u8* d2 = *reinterpret_cast<u8**>(self + 0x16b8);
    u8 flag;
    switch (mode) {
    case 0:
        flag = d2[0x6e0];
        break;
    case 1:
        flag = d2[0x6e1];
        break;
    case 2:
        flag = d2[0x6e2];
        break;
    case 3:
        flag = d2[0x6e3];
        break;
    default:
        flag = 1;
        break;
    }
    self[0x13ad] = (flag == 0);
    Wep_UpdateHidden_w3h(self);
    VM_Refresh_w3h(vm);
}

// @decomp va=0x1409eec00 size=60 status=cleaned symbol=Cli_MatchGameModeTag_w3h
extern "C" DECOMP_NOINLINE bool Cli_MatchGameModeTag_w3h(const char* tag) {
    const char* s = (tag[0] == '$') ? (tag + 1) : tag;
    if (g_pCliGlobals_w3h->maxClients == 3) {
        return MatStrCmp_w3h(s, "sp") == 0;
    }
    return MatStrCmp_w3h(s, "mp") == 0;
}

// @decomp va=0x140fb2cc0 size=60 status=cleaned symbol=Srv_MatchGameModeTag_w3h
extern "C" DECOMP_NOINLINE bool Srv_MatchGameModeTag_w3h(const char* tag) {
    const char* s = (tag[0] == '$') ? (tag + 1) : tag;
    if (g_pSrvGlobals_w3h->maxClients == 3) {
        return MatStrCmp_w3h(s, "sp") == 0;
    }
    return MatStrCmp_w3h(s, "mp") == 0;
}

// @decomp va=0x1409c8190 size=69 status=cleaned symbol=C_PredictedFirstPersonProxy_vfunc209_w3h
extern "C" DECOMP_NOINLINE bool C_PredictedFirstPersonProxy_vfunc209_w3h(u8* self) {
    if (!IsClientOnly_w3h(self)) {
        void* sub = self + 0x10;
        void** vt = *reinterpret_cast<void***>(sub);
        if (reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x58 / 8])(sub) != nullptr) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x140a56400 size=86 status=cleaned symbol=CliWep_GetOwnerSubIfReady_w3h
extern "C" DECOMP_NOINLINE u8* CliWep_GetOwnerSubIfReady_w3h(u8* self) {
    u8* owner = LookupClientEnt_w3h(*reinterpret_cast<u32*>(self + 0x1300));
    if (owner) {
        void** vt = *reinterpret_cast<void***>(owner);
        u8* sub = reinterpret_cast<u8* (__fastcall*)(u8*)>(vt[0x550 / 8])(owner);
        if (sub) {
            if (!*reinterpret_cast<u64*>(sub + 0x2f50)) {
                sub = nullptr;
            }
            return sub;
        }
    }
    return nullptr;
}

// @decomp va=0x140a56200 size=106 status=cleaned symbol=CliWep_CheckFlagAndOwner_w3h
extern "C" DECOMP_NOINLINE bool CliWep_CheckFlagAndOwner_w3h(u8* self) {
    if (self[0x1a0d]) {
        return false;
    }
    if (!self[0x26fd]) {
        return false;
    }
    u8* owner = LookupClientEnt_w3h(*reinterpret_cast<u32*>(self + 0x1300));
    if (owner) {
        void** vt = *reinterpret_cast<void***>(owner);
        if (reinterpret_cast<void* (__fastcall*)(u8*)>(vt[0x550 / 8])(owner)) {
            if (g_pConVar_Cmp_w3h->nValue == 0) {
                return false;
            }
        }
    }
    return true;
}

// @decomp va=0x140a3aa80 size=108 status=cleaned symbol=C_WeaponX_vfunc102_w3h
extern "C" DECOMP_NOINLINE bool C_WeaponX_vfunc102_w3h(u8* self, s32 arg) {
    if (Wep_Base102_w3h(self, arg)) {
        return true;
    }
    u8* owner = LookupClientEnt_w3h(*reinterpret_cast<u32*>(self + 0x1300));
    if (owner) {
        void** vt = *reinterpret_cast<void***>(owner);
        if (reinterpret_cast<bool (__fastcall*)(u8*, s32)>(vt[0x330 / 8])(owner, arg)) {
            return true;
        }
    }
    return false;
}
} // namespace ag_u5

// --- Merged from sh_combat_ops_15.cpp ---
namespace ag_u6 {
// Weapons and combat leaf helpers.


typedef unsigned char u8;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnLeavesW3I {

struct GlobalStateA {
    u8 pad00[0x6c];
    s32 flag;
};

extern "C" {
extern GlobalStateA* g_pStateA_1423405F8_w3iwlv;
extern void* g_pSysA_14D415040_w3iwlv;
extern u8 g_bFlagA_1423312E8_w3iwlv;
extern u8 g_bFlagB_1423312F8_w3iwlv;
}

} // namespace WpnLeavesW3I

using namespace WpnLeavesW3I;

// @decomp va=0x140a59a00 size=75 status=cleaned symbol=Weapon_CheckSystemActive_w3i
extern "C" DECOMP_NOINLINE u8 Weapon_CheckSystemActive_w3i() {
    if (!g_pStateA_1423405F8_w3iwlv->flag) {
        return 0;
    }
    void** vt = *reinterpret_cast<void***>(g_pSysA_14D415040_w3iwlv);
    if (reinterpret_cast<u8 (__fastcall*)(void*)>(vt[0x7e8 / 8])(g_pSysA_14D415040_w3iwlv)) {
        return 1;
    }
    if (!g_bFlagA_1423312E8_w3iwlv) {
        return 0;
    }
    return g_bFlagB_1423312F8_w3iwlv != 0;
}
} // namespace ag_u6

// --- Merged from sh_combat_ops_16.cpp ---
namespace ag_u7 {
// Joint/batch list update and client weapon viewmodel helpers.

namespace {

struct Item250_w3j {
    void* ptr08;
    s32   res10;
    u32   pad0c;
    u8    data18[0x240];
};
static_assert(sizeof(Item250_w3j) == 0x250, "Item250_w3j size");

struct List250_w3j {
    s32         count;
    u32         pad04;
    Item250_w3j items[1];
};

struct GlobalVars_w3j {
    u8 pad00[0x3c];
    s32 mode3c;
};

} // namespace

extern "C" {
s32 __fastcall ProcessItem_140A8BE10_w3jt(void* ptr, void* data);
extern GlobalVars_w3j* g_pGlobals_w3jwf2;
void __fastcall SyncAnim_140623050_w3jwf2(u8* self);
u8 __fastcall TryUpdate_1408E6440_w3jwf2(u32 a, void* b, void* c, u8 d, u8 e, u32 f);
void __fastcall PostUpdate_140A584F0_w3jwf2(u8* self);
}

// @decomp va=0x140aa4a20 size=89 status=cleaned symbol=Weapon_ProcessBatch_w3j
extern "C" DECOMP_NOINLINE void Weapon_ProcessBatch_w3j(void* /*self*/, List250_w3j* list) {
    for (s32 i = 0; i < list->count; ++i) {
        void* p = list->items[i].ptr08;
        list->items[i].res10 = ProcessItem_140A8BE10_w3jt(p, &list->items[i].data18);
    }
}

// @decomp va=0x140a5bfa0 size=100 status=cleaned symbol=C_Wpn_UpdateViewmodel_w3j
extern "C" DECOMP_NOINLINE void C_Wpn_UpdateViewmodel_w3j(u8* self) {
    SyncAnim_140623050_w3jwf2(self);
    u32 id = *reinterpret_cast<u32*>(self + 0x168c);
    void* info = *reinterpret_cast<void**>(self + 0x16b8);
    s32 mode = g_pGlobals_w3jwf2->mode3c;
    if (TryUpdate_1408E6440_w3jwf2(id, info, self + 0x1870, mode == 3, mode == 2, 0)) {
        PostUpdate_140A584F0_w3jwf2(self);
    }
}
} // namespace ag_u7

// --- Merged from sh_combat_ops_17.cpp ---
namespace ag_u8 {
// game/shared: weapon owner SendProxy fallback routine.

namespace WcProxiesW3L {

struct Entity;
struct Methods {
    u8 pad[0x2e8];
    bool (*IsPlayer)(Entity*);
};

struct Entity {
    Methods* methods;
};

struct Entry {
    Entity* entity;
    u32 serial;
    u32 pad;
    u8 rest[0x20];
};
static_assert(sizeof(Entry) == 0x30, "Entry size");

struct ConVar {
    u8 pad[0x6c];
    s32 m_nValue;
};

extern "C" {
extern Entry g_entList_14241F1A8_w3lp[];
extern bool g_SendAll_14D4EBF4D_w3lp;
extern ConVar* g_cv_142345CA8_w3lp;
extern ConVar* g_cv_1427D46F8_w3lp;
}

static FORCEINLINE Entity* Resolve(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    const Entry& e = g_entList_14241F1A8_w3lp[static_cast<u16>(handle)];
    return (e.serial == (handle >> 16)) ? e.entity : nullptr;
}

} // namespace WcProxiesW3L

using namespace WcProxiesW3L;

// @decomp va=0x140fed7a0 size=200 status=cleaned symbol=SendWeaponOwnerData_Fallback_w3l
extern "C" DECOMP_NOINLINE const u8* SendWeaponOwnerData_Fallback_w3l(void*, const u8* weapon, const u8* data, s32* recipient) {
    if (g_SendAll_14D4EBF4D_w3lp) {
        return data;
    }
    Entity* owner = Resolve(*reinterpret_cast<const u32*>(weapon + 0x11f0));
    if (g_cv_142345CA8_w3lp->m_nValue >= 2 && g_cv_1427D46F8_w3lp->m_nValue != 0) {
        if (owner) {
            if (!owner->methods->IsPlayer(owner)) {
                return nullptr;
            }
            *recipient = *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(owner) + 0x58);
        }
        return data;
    }
    if (owner && owner->methods->IsPlayer(owner)) {
        return data;
    }
    return nullptr;
}
} // namespace ag_u8

// --- Merged from sh_combat_ops_18.cpp ---
namespace ag_u9 {
// game/shared: weapon handle queries, net-handle setters, and SmartAmmo validation.

namespace WcTwinsW3L {

struct SvEntInfo {
    u8* m_pEntity;      // 0x00
    u32 m_serialNumber; // 0x08
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(SvEntInfo) == 0x30, "SvEntInfo size");

struct ClEntInfo {
    u8* m_pEntity;      // 0x00
    u32 m_serialNumber; // 0x08
    u8 m_rest[0x14];
};
static_assert(sizeof(ClEntInfo) == 0x20, "ClEntInfo size");

extern "C" {
extern SvEntInfo g_svEntList_14241f1a8_w3l[];
extern ClEntInfo g_clEntList_141f33f58_w3l[];

bool __fastcall CheckPlayerStatus_140BF6880_w3l(u8* ent);
bool __fastcall ValidateAmmo_140A5A950_w3l(u8* weapon, s32 type, const char* fnName);
void __cdecl DevWarning_1408DDB70_w3l(const char* fmt, ...);
bool __fastcall SmartAmmoCanTarget_140FB7D80_w3l(u8* weapon, u8* target);
}

static FORCEINLINE u8* ResolveSvHandle(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    SvEntInfo& e = g_svEntList_14241f1a8_w3l[static_cast<u16>(handle)];
    return (e.m_serialNumber == (handle >> 16)) ? e.m_pEntity : nullptr;
}

static FORCEINLINE u8* ResolveSvHandleCheck(u32 handle) {
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu) {
        SvEntInfo& e = g_svEntList_14241f1a8_w3l[static_cast<u16>(handle)];
        if (e.m_serialNumber == (handle >> 16)) {
            return e.m_pEntity;
        }
    }
    return nullptr;
}

static FORCEINLINE u8* ResolveClHandle(u32 handle) {
    if (handle == 0xFFFFFFFFu) {
        return nullptr;
    }
    ClEntInfo& e = g_clEntList_141f33f58_w3l[static_cast<u16>(handle)];
    return (e.m_serialNumber == (handle >> 16)) ? e.m_pEntity : nullptr;
}

template<size_t Off>
struct CNetHandleField {
    u32 m_Index;

    FORCEINLINE u8* Get() const {
        return ResolveSvHandle(m_Index);
    }

    FORCEINLINE void Notify() {
        u8* outer = reinterpret_cast<u8*>(this) - Off;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[0])(outer, this);
    }

    FORCEINLINE void Set(u8* val) {
        if (Get() != val) {
            Notify();
            if (val) {
                m_Index = *reinterpret_cast<const u32*>(val + 8);
            } else {
                m_Index = 0xFFFFFFFFu;
            }
        }
    }
};

template<size_t Off>
struct NetHandleReset {
    u32 m_Index;

    FORCEINLINE void Clear() {
        if (m_Index != 0xFFFFFFFFu) {
            u8* outer = reinterpret_cast<u8*>(this) - Off;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[0])(outer, this);
            m_Index = 0xFFFFFFFFu;
        }
    }
};

struct ActiveEntObj {
    void** vtbl;
    u8 pad08[0xd48];
    u32 m_hD50;
    u8 padd54[0x8c];
    u32 m_hDE0;
};

} // namespace WcTwinsW3L

using namespace WcTwinsW3L;

// @decomp va=0x141020310 size=117 status=cleaned symbol=Weapon_SetNetHandle12D0_w3l
extern "C" DECOMP_NOINLINE void Weapon_SetNetHandle12D0_w3l(u8* self, u8* val) {
    reinterpret_cast<CNetHandleField<0x78>*>(self + 0x12d0)->Set(val);
}

// @decomp va=0x140ffafb0 size=94 status=cleaned symbol=Weapon_OwnerHasFlag6106_w3l
extern "C" DECOMP_NOINLINE bool Weapon_OwnerHasFlag6106_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && reinterpret_cast<bool(__fastcall*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner)) {
        return owner[0x6106] != 0;
    }
    return false;
}

// @decomp va=0x140a13ff0 size=114 status=cleaned symbol=Client_GetActiveHandleEnt_w3l
extern "C" DECOMP_NOINLINE u8* Client_GetActiveHandleEnt_w3l(ActiveEntObj* self) {
    u32 h;
    if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4e0 / 8])(self)) {
        h = self->m_hD50;
    } else if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4e8 / 8])(self)) {
        return nullptr;
    } else if (reinterpret_cast<bool(*)(void*)>(self->vtbl[0x4f0 / 8])(self)) {
        h = self->m_hDE0;
    } else {
        return nullptr;
    }
    return ResolveClHandle(h);
}

// @decomp va=0x140fb5960 size=178 status=cleaned symbol=SmartAmmo_ValidateTarget_Sv_w3l
extern "C" DECOMP_NOINLINE bool SmartAmmo_ValidateTarget_Sv_w3l(u8* entity, u8* target) {
    if (!entity) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): No weapon entity given.\n");
        return false;
    }
    using QueryFn = u8*(__fastcall*)(u8*);
    u8* weapon = (*reinterpret_cast<QueryFn**>(entity))[0x250 / 8](entity);
    if (!weapon) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): Weapon entity given is not a WeaponX.\n");
        return false;
    }
    if (!ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0))) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): Weapon has no owner.\n");
        return false;
    }
    if (!target) {
        DevWarning_1408DDB70_w3l("SmartAmmo_IsValidTarget(): No entity given.\n");
        return false;
    }
    return SmartAmmoCanTarget_140FB7D80_w3l(weapon, target);
}

// @decomp va=0x140a5aa90 size=139 status=cleaned symbol=Client_GetWeaponPrimaryAmmoCount_w3l
extern "C" DECOMP_NOINLINE s32 Client_GetWeaponPrimaryAmmoCount_w3l(u8* weapon, s32 type) {
    if (!ValidateAmmo_140A5A950_w3l(weapon, type, "GetWeaponPrimaryAmmoCount")) {
        return 0;
    }
    s32 result;
    if (!type) {
        result = *reinterpret_cast<s32*>(weapon + 0x1338);
    } else {
        u8* owner = ResolveClHandle(*reinterpret_cast<u32*>(weapon + 0x1300));
        u8* data = *reinterpret_cast<u8**>(weapon + 0x16b8);
        s32 idx = *reinterpret_cast<s32*>(data + 0x268);
        result = reinterpret_cast<s32*>(owner + 0x1ec8)[idx];
    }
    return result;
}

// @decomp va=0x14101ab30 size=97 status=cleaned symbol=Weapon_CheckOwnerStatus_w3l
extern "C" DECOMP_NOINLINE bool Weapon_CheckOwnerStatus_w3l(u8* weapon) {
    u8* owner = ResolveSvHandleCheck(*reinterpret_cast<u32*>(weapon + 0x11f0));
    if (owner && reinterpret_cast<bool(__fastcall*)(u8*)>((*reinterpret_cast<void***>(owner))[0x2e8 / 8])(owner)) {
        return CheckPlayerStatus_140BF6880_w3l(owner) != false;
    }
    return false;
}

// @decomp va=0x14102f9f0 size=76 status=cleaned symbol=Player_GetState6AB4Ent_w3l
extern "C" DECOMP_NOINLINE u8* Player_GetState6AB4Ent_w3l(u8* self) {
    u32 state = *reinterpret_cast<u32*>(self + 0x6ab0);
    if (state == 1 || state == 2) {
        u32 h = *reinterpret_cast<u32*>(self + 0x6ab4);
        if (ResolveSvHandle(h)) {
            return ResolveSvHandle(h);
        }
    }
    return nullptr;
}

// @decomp va=0x141000b80 size=100 status=cleaned symbol=Weapon_ClearNetHandles12B0_w3l
extern "C" DECOMP_NOINLINE void Weapon_ClearNetHandles12B0_w3l(u8* self) {
    reinterpret_cast<NetHandleReset<0x58>*>(self + 0x12b0)->Clear();
    reinterpret_cast<NetHandleReset<0x5c>*>(self + 0x12b4)->Clear();
}
} // namespace ag_u9

// --- Merged from sh_combat_ops_19.cpp ---
namespace ag_u10 {
// Source Engine: Compact weapons_and_combat exact helpers.

struct ClientEntInfo_we { void* ent; s32 serial; u8 pad[0x14]; };
struct ServerEntInfo_we { void* ent; s32 serial; u8 pad[0x24]; };
struct ServerGlobals_we { u8 pad[0x78]; s16* edictFlags; };

struct WepCliAmmo_we
{
    u8 pad00[0x1300];
    u32 hOwner;   // +0x1300
    u8 pad1304[0x858];
    s32 reserve;  // +0x1b5c
};

struct WepForceRel_we
{
    u8 pad00[0x58];
    s16 edictIndex; // +0x58
    u8 pad5a[0x11e6];
    u8 forceRel;    // +0x1240
    u8 pad1241[0x150f];
    s32 state;      // +0x2750
};

struct WepCliSlots_we
{
    u8 pad00[0x16dc];
    u32 handles[6]; // +0x16dc
};

struct WepOwner139_we
{
    u8 pad00[0x11f0];
    u32 hOwner;   // +0x11f0
    u8 pad11f4[0x130];
    s32 modIdx;   // +0x1324
    u8 pad1328[0x280];
    u8* settings; // +0x15a8
    u8 pad15b0[0x11c6];
    u16 flag2776; // +0x2776
};

struct DualOwner_unused_we {};
struct WepSlotMap_we
{
    u8 pad00[0x16b4];
    u32 slots[5];    // +0x16b4
    u32 special18;   // +0x16c8
    u32 special0;    // +0x16cc
};

extern "C" {
    extern ClientEntInfo_we g_ClientEntList_we[];
    extern ServerEntInfo_we g_ServerEntList_we[];
    extern ServerGlobals_we* g_Globals_we;
    void Warning_8ddb70(const char* msg);
}

static FORCEINLINE void* GetCliSlot_we(WepCliSlots_we* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ClientEntInfo_we* info = &g_ClientEntList_we[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a5a880 symbol=ClientWep_GetAmmo_a5a880 status=cleaned name=sub_140a5a880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 ClientWep_GetAmmo_a5a880(WepCliAmmo_we* self, s32 mode)
{
    if (mode == 0)
        return self->reserve > 0 ? self->reserve : 0;
    u32 h = self->hOwner;
    u8* owner = (h != ~0u && g_ClientEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        ? static_cast<u8*>(g_ClientEntList_we[static_cast<u16>(h)].ent)
        : nullptr;
    return *reinterpret_cast<s32*>(owner + 0x219c);
}

// @decomp va=0x14101aa70 symbol=ServerWep_ForceRelease_101aa70 status=cleaned name=sub_14101aa70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWep_ForceRelease_101aa70(WepForceRel_we* self)
{
    if (static_cast<u32>(self->state - 1) > 4u)
        return Warning_8ddb70("Calling ForceRelease() only makes sense for offhand weapons right now.");
    if (self->forceRel != 1)
    {
        if (self->edictIndex != -1)
            _InterlockedOr16(g_Globals_we->edictFlags + 32 + self->edictIndex, 0x200);
        self->forceRel = 1;
    }
}

// @decomp va=0x140a5e580 symbol=ClientWep_FindFlaggedSlot_a5e580 status=cleaned name=sub_140a5e580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWep_FindFlaggedSlot_a5e580(WepCliSlots_we* self)
{
    for (s32 i = 0; i < 6; ++i)
    {
        u8* wep = static_cast<u8*>(GetCliSlot_we(self, i));
        if (wep && wep[0x27c0])
            return wep;
    }
    return nullptr;
}

// @decomp va=0x140ff8ba0 symbol=CWeaponX_GetEffectiveOwner_ff8ba0 status=cleaned name=CWeaponX::vfunc_139 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_GetEffectiveOwner_ff8ba0(WepOwner139_we* self)
{
    s32 idx = self->modIdx;
    if ((idx >= 0 && self->settings[static_cast<s64>(idx) * 256 + 0x578a4]) || self->flag2776)
        return self;
    u32 h = self->hOwner;
    if (h != ~0u && g_ServerEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ServerEntList_we[static_cast<u16>(h)].ent;
    return nullptr;
}

// @decomp va=0x140fa5cb0 symbol=ServerWep_GetSlotByBit_fa5cb0 status=cleaned name=sub_140fa5cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerWep_GetSlotByBit_fa5cb0(WepSlotMap_we* self, s32 bit)
{
    u32 h;
    switch (1u << bit)
    {
    case 1u:
        h = self->special0;
        break;
    case 0x40000u:
        h = self->special18;
        break;
    default:
        if (static_cast<u32>(bit - 20) >= 6u)
            return nullptr;
        h = self->slots[bit - 20];
        break;
    }
    if (h != ~0u && g_ServerEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ServerEntList_we[static_cast<u16>(h)].ent;
    return nullptr;
}
} // namespace ag_u10

// --- Merged from sh_combat_ops_2.cpp ---
namespace ag_u11 {
// Source Engine: Trace/physics filter entity flag and studiohdr check (client and server).

namespace
{
struct StudioHdrBlock
{
    uint8_t pad_0000[0x4];
    int32_t count; // 0x4
};

struct StudioHdr
{
    uint8_t pad_0000[0xb4];
    int32_t blockOffset; // 0xb4
};

struct ModelHandle
{
    uint8_t pad_0000[0x8];
    StudioHdr* hdr; // 0x8
};

struct FilterState
{
    uint8_t pad_0000[0xed];
    uint8_t m_bTriggered; // 0xed
};

struct ClientEntity
{
    void** vtable;
    uint8_t pad_0008[0x4d4];
    uint32_t m_flags; // 0x4dc
};

struct ServerEntity
{
    void** vtable;
    uint8_t pad_0008[0x3a0];
    uint32_t m_flags; // 0x3a8
};

typedef void* (*GetModelFn)(void* ent);
} // namespace

extern "C" ModelHandle* GetClientStudioHdr_1405A7500(void* model);
extern "C" ModelHandle* GetServerStudioHdr_140B38A40(void* model);

// @decomp va=0x1409e9080 symbol=Filter_CheckEntityFlag_Client_1409E9080 status=cleaned name=Filter_CheckEntityFlag_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Filter_CheckEntityFlag_Client_1409E9080(
    FilterState* self,
    ClientEntity* ent,
    uint32_t contentsMask)
{
    if (self->m_bTriggered || (contentsMask & 0x40000000u))
        return;

    if (ent->m_flags & 0x40000000u)
    {
        self->m_bTriggered = 1;
        return;
    }

    void* model = reinterpret_cast<GetModelFn>(ent->vtable[0x110 / 8])(ent);
    if (!model)
        return;

    ModelHandle* handle = GetClientStudioHdr_1405A7500(model);
    if (!handle)
        return;

    StudioHdr* hdr = handle->hdr;
    StudioHdrBlock* block = reinterpret_cast<StudioHdrBlock*>(
        reinterpret_cast<uint8_t*>(hdr) + hdr->blockOffset);
    if (block && block->count > 0)
        self->m_bTriggered = 1;
}

// @decomp va=0x140faf0d0 symbol=Filter_CheckEntityFlag_Server_140FAF0D0 status=cleaned name=Filter_CheckEntityFlag_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Filter_CheckEntityFlag_Server_140FAF0D0(
    FilterState* self,
    ServerEntity* ent,
    uint32_t contentsMask)
{
    if (self->m_bTriggered || (contentsMask & 0x40000000u))
        return;

    if (ent->m_flags & 0x40000000u)
    {
        self->m_bTriggered = 1;
        return;
    }

    void* model = reinterpret_cast<GetModelFn>(ent->vtable[0x188 / 8])(ent);
    if (!model)
        return;

    ModelHandle* handle = GetServerStudioHdr_140B38A40(model);
    if (!handle)
        return;

    StudioHdr* hdr = handle->hdr;
    StudioHdrBlock* block = reinterpret_cast<StudioHdrBlock*>(
        reinterpret_cast<uint8_t*>(hdr) + hdr->blockOffset);
    if (block && block->count > 0)
        self->m_bTriggered = 1;
}
} // namespace ag_u11

// --- Merged from sh_combat_ops_20.cpp ---
namespace ag_u12 {
// Source Engine: Compact weapons_and_combat exact helpers (batch 2).

struct ClientEntInfo_wl3 { void* ent; s32 serial; u8 pad[0x14]; };
struct ServerEntInfo_wl3 { void* ent; s32 serial; u8 pad[0x24]; };

struct WepCliSlots3_wl3
{
    u8 pad00[0x16dc];
    u32 handles[6];  // +0x16dc
    u8 pad16f4[0xef0];
    u32 mask25e4;    // +0x25e4
};

struct WepSrvSlots3_wl3
{
    u8 pad00[0x16b4];
    u32 handles[6];  // +0x16b4
    u8 pad16cc[0x4a10];
    u32 mask60dc;    // +0x60dc
};

struct WepCliSlotMap_wl3
{
    u8 pad00[0x16dc];
    u32 slots[5];    // +0x16dc
    u32 special18;   // +0x16f0
    u32 special0;    // +0x16f4
};

struct RingErase_wl3
{
    u8 pad00[0x4b];
    s8 items[8];     // +0x4b
    u8 head;         // +0x53
    u8 count;        // +0x54
};

extern "C" {
    extern ClientEntInfo_wl3 g_ClientEntList_wl3[];
    extern ServerEntInfo_wl3 g_ServerEntList_wl3[];
}

static FORCEINLINE void* GetCliSlot_wl3(WepCliSlots3_wl3* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ClientEntInfo_wl3* info = &g_ClientEntList_wl3[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

static FORCEINLINE void* GetSrvSlot_wl3(WepSrvSlots3_wl3* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ServerEntInfo_wl3* info = &g_ServerEntList_wl3[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a426b0 symbol=ClientWep_IsSlotMaskSet_a426b0 status=cleaned name=sub_140a426b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWep_IsSlotMaskSet_a426b0(WepCliSlots3_wl3* self, void* target)
{
    for (s32 i = 0; i < 5; ++i)
    {
        if (target == GetCliSlot_wl3(self, i))
            return (self->mask25e4 & (0x100000u << i)) != 0;
    }
    return false;
}

// @decomp va=0x141006530 symbol=ServerWep_IsSlotMaskSet_1006530 status=cleaned name=sub_141006530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWep_IsSlotMaskSet_1006530(WepSrvSlots3_wl3* self, void* target)
{
    for (s32 i = 0; i < 5; ++i)
    {
        if (target == GetSrvSlot_wl3(self, i))
            return (self->mask60dc & (0x100000u << i)) != 0;
    }
    return false;
}

// @decomp va=0x140a3ce20 symbol=RingBuf_Erase_a3ce20 status=cleaned name=sub_140a3ce20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RingBuf_Erase_a3ce20(RingErase_wl3* self, s32 val)
{
    u64 start = self->head;
    u64 end = start + self->count;
    for (u64 i = start; i < end; ++i)
    {
        if (self->items[i & 7] == val)
        {
            for (u64 j = i; j < end - 1; ++j)
                self->items[j & 7] = self->items[(j + 1) & 7];
            --self->count;
            return true;
        }
    }
    return false;
}

// @decomp va=0x1409dd800 symbol=ClientWep_GetSlotByBit_9dd800 status=cleaned name=sub_1409dd800 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWep_GetSlotByBit_9dd800(WepCliSlotMap_wl3* self, s32 bit)
{
    u32 h;
    switch (1u << bit)
    {
    case 1u:
        h = self->special0;
        break;
    case 0x40000u:
        h = self->special18;
        break;
    default:
        if (static_cast<u32>(bit - 20) >= 6u)
            return nullptr;
        {
            u32 hs = self->slots[bit - 20];
            if (hs == ~0u)
                return nullptr;
            ClientEntInfo_wl3* info = &g_ClientEntList_wl3[static_cast<u16>(hs)];
            return (info->serial == static_cast<s32>(hs >> 16)) ? info->ent : nullptr;
        }
    }
    if (h != ~0u && g_ClientEntList_wl3[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ClientEntList_wl3[static_cast<u16>(h)].ent;
    return nullptr;
}
} // namespace ag_u12

// --- Merged from sh_combat_ops_3.cpp ---
namespace ag_u13 {
// Source Engine: Server NPC leechable flag setters with edict state dirty marking.

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

typedef bool (*IsNpcFn)(void* self);

struct ServerLeechEntity
{
    void** vtable;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x644e];
    uint32_t m_npcFlags;  // 0x64a8
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void MarkEdictDirty(ServerLeechEntity* self)
{
    int16_t idx = self->m_edictIndex;
    if (idx != -1)
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
}

// @decomp va=0x140fa14e0 symbol=Entity_EnableLeech_140FA14E0 status=cleaned name=Entity_EnableLeech subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Entity_EnableLeech_140FA14E0(ServerLeechEntity* self)
{
    if (!reinterpret_cast<IsNpcFn>(self->vtable[0x230 / 8])(self))
    {
        ScriptError_1408DDB70("Only npc's can be leeched");
        return;
    }

    uint32_t oldFlags = self->m_npcFlags;
    uint32_t newFlags = oldFlags | 4u;
    if (oldFlags != newFlags)
    {
        MarkEdictDirty(self);
        self->m_npcFlags = newFlags;
    }
}

// @decomp va=0x140fa1550 symbol=Entity_DisableLeech_140FA1550 status=cleaned name=Entity_DisableLeech subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Entity_DisableLeech_140FA1550(ServerLeechEntity* self)
{
    if (!reinterpret_cast<IsNpcFn>(self->vtable[0x230 / 8])(self))
    {
        ScriptError_1408DDB70("Only npc's can be leeched");
        return;
    }

    uint32_t oldFlags = self->m_npcFlags;
    uint32_t newFlags = oldFlags & ~4u;
    if (oldFlags != newFlags)
    {
        MarkEdictDirty(self);
        self->m_npcFlags = newFlags;
    }
}
} // namespace ag_u13

// --- Merged from sh_combat_ops_4.cpp ---
namespace ag_u14 {
// Source Engine: Client physics body dirty-bit marker.

namespace
{
struct PhysFrameCtx
{
    uint8_t pad_0000[0x10];
    uint64_t frameId; // 0x10
};

struct PhysBodyTag
{
    uint8_t pad_0000[0x8];
    uint64_t* pFrameId; // 0x8
};

struct PhysBody
{
    uint8_t pad_0000[0x38];
    uint32_t m_bitIndex;  // 0x38
    uint8_t pad_003c[0x73c];
    PhysBodyTag* m_tag;   // 0x778
};
} // namespace

extern "C" PhysFrameCtx* g_PhysFrameCtx_1417242E8;
extern "C" volatile int64_t g_PhysDirtyBits_165710480[];

// @decomp va=0x140a884e0 symbol=PhysBody_MarkDirtyBit_Client_140A884E0 status=cleaned name=PhysBody_MarkDirtyBit_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysBody_MarkDirtyBit_Client_140A884E0(const PhysBody* self)
{
    PhysBodyTag* tag = self->m_tag;
    if (tag && *tag->pFrameId == g_PhysFrameCtx_1417242E8->frameId)
    {
        uint32_t bit = self->m_bitIndex;
        _InterlockedOr64(&g_PhysDirtyBits_165710480[bit >> 6], 1LL << (bit & 63));
    }
}
} // namespace ag_u14

// --- Merged from sh_combat_ops_5.cpp ---
namespace ag_u15 {
// Source Engine: Server networked bullet and projectile counter mutators.

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

struct ServerCounterEntity
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex;      // 0x58
    uint8_t pad_005a[0xac6];
    int32_t m_bulletCount;     // 0xb20
    int32_t m_projectileCount; // 0xb24
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void SetCounter(ServerCounterEntity* self, int32_t& field, int32_t value)
{
    if (field != value)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
        field = value;
    }
}

// @decomp va=0x140fc19f0 symbol=WeaponCounter_AddBullet_140FC19F0 status=cleaned name=WeaponCounter_AddBullet subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_AddBullet_140FC19F0(ServerCounterEntity* self)
{
    int32_t count = self->m_bulletCount;
    if (count == 31)
    {
        ScriptError_1408DDB70("Max number of bullets added!");
        return;
    }
    SetCounter(self, self->m_bulletCount, count + 1);
}

// @decomp va=0x140fc1a50 symbol=WeaponCounter_AddProjectile_140FC1A50 status=cleaned name=WeaponCounter_AddProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_AddProjectile_140FC1A50(ServerCounterEntity* self)
{
    int32_t count = self->m_projectileCount;
    if (count == 31)
    {
        ScriptError_1408DDB70("Max number of projectiles added!");
        return;
    }
    SetCounter(self, self->m_projectileCount, count + 1);
}

// @decomp va=0x140fc1ab0 symbol=WeaponCounter_RemoveBullet_140FC1AB0 status=cleaned name=WeaponCounter_RemoveBullet subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_RemoveBullet_140FC1AB0(ServerCounterEntity* self)
{
    int32_t count = self->m_bulletCount;
    if (count == 0)
    {
        ScriptError_1408DDB70("Cannot remove a bullet when none exist!");
        return;
    }
    SetCounter(self, self->m_bulletCount, count - 1);
}

// @decomp va=0x140fc1b00 symbol=WeaponCounter_RemoveProjectile_140FC1B00 status=cleaned name=WeaponCounter_RemoveProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_RemoveProjectile_140FC1B00(ServerCounterEntity* self)
{
    int32_t count = self->m_projectileCount;
    if (count == 0)
    {
        ScriptError_1408DDB70("Cannot remove a projectile when none exist!");
        return;
    }
    SetCounter(self, self->m_projectileCount, count - 1);
}
} // namespace ag_u15

// --- Merged from sh_combat_ops_6.cpp ---
namespace ag_u16 {
// Source Engine: Client turret name notification and vortex sphere update vfuncs.

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x10];
    float frametime; // 0x10
};

struct ClientVortexDraw
{
    uint8_t pad_0000[0x9e0];
    uint8_t m_bUseAlt; // 0x9e0
};

struct StringPool
{
    struct Methods
    {
        void* pad[2];
        void (*dispatch)(StringPool*, const char*);
    }* methods;
};

typedef void (*VortexDrawFn)(void* baseEnt, float frametime);
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" StringPool* g_TurretPool_14D413E20;
extern "C" const char* Turret_GetName_1407DBD40(void* self);
extern "C" void VortexSphere_DrawAlt_1409FBCF0(void* baseEnt);

// @decomp va=0x1409f9c10 symbol=C_Turret_NotifyName_1409F9C10 status=cleaned name=C_Turret::vfunc_26 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Turret_NotifyName_1409F9C10(void* self)
{
    const char* name = Turret_GetName_1407DBD40(self);
    if (name && name[0])
        g_TurretPool_14D413E20->methods->dispatch(g_TurretPool_14D413E20, name);
}

// @decomp va=0x1409fda90 symbol=C_VortexSphere_Update_1409FDA90 status=cleaned name=C_VortexSphere::vfunc_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_VortexSphere_Update_1409FDA90(ClientVortexDraw* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x20;
    if (self->m_bUseAlt)
    {
        VortexSphere_DrawAlt_1409FBCF0(base);
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(base);
    reinterpret_cast<VortexDrawFn>(vtbl[0x3a0 / 8])(base, gpGlobals_Client_14171F448->frametime);
}
} // namespace ag_u16

// --- Merged from sh_combat_ops_7.cpp ---
namespace ag_u17 {
// Source Engine: Client predicted weapon mod mask updater.

namespace
{
struct ClientWeaponModMask
{
    uint8_t pad_0000[0x7fc];
    uint8_t m_bPredicted;  // 0x7fc
    uint8_t pad_07fd[0xe87];
    uint32_t m_baseMask;   // 0x1684
    uint32_t m_activeMask; // 0x1688
    uint32_t m_mergedMask; // 0x168c
};
} // namespace

extern "C" uint8_t g_bPredicting_1423312E8;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);
extern "C" void Weapon_RebuildModState_Client_140A58780(ClientWeaponModMask* self);

// @decomp va=0x140a58a70 symbol=Weapon_SetModMask_Client_140A58A70 status=cleaned name=Weapon_SetModMask_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetModMask_Client_140A58A70(
    ClientWeaponModMask* self,
    uint32_t mask)
{
    if (!g_bPredicting_1423312E8)
    {
        ScriptError_1408DDB70("Cannot be called from non-predicted client script");
        return;
    }
    if (!self->m_bPredicted)
    {
        ScriptError_1408DDB70("Cannot be called on nonpredicted weapons from client script");
        return;
    }

    uint32_t merged = self->m_baseMask | mask;
    self->m_activeMask = mask;
    self->m_mergedMask = merged;
    Weapon_RebuildModState_Client_140A58780(self);
}
} // namespace ag_u17

// --- Merged from sh_combat_ops_8.cpp ---
namespace ag_u18 {
// Source Engine: Client zipline and vortex sphere virtual method implementations.

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x10];
    float frametime; // 0x10
};

struct ZiplineSystem
{
    struct Methods
    {
        void* pad[2];
        bool (*registerEntity)(ZiplineSystem*, void*);
    }* methods;
};

struct ClientZipline
{
    uint8_t pad_0000[0xe30];
    int32_t m_mode;     // 0xe30
    uint8_t pad_0e34[0x1bc];
    uint32_t m_value;   // 0xff0
};

struct ClientVortexSphere
{
    uint8_t pad_0000[0x440];
    uint8_t m_effectList[0x80]; // 0x440
    int32_t m_activeCount;      // 0x4c0
};

typedef void (*UpdateVortexFn)(void* baseEnt, float frametime);
} // namespace

extern "C" ZiplineSystem g_ZiplineSystem_1422C98C8;
extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" void VortexSphere_BaseOnDataChanged_14061DE50(ClientVortexSphere* self, int32_t updateType);
extern "C" void VortexSphere_CleanupEffects_1407F17D0(void* effectList);

// @decomp va=0x140a0f590 symbol=C_Zipline_OnPostData_140A0F590 status=cleaned name=C_Zipline::vfunc_12 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int32_t C_Zipline_OnPostData_140A0F590(
    ClientZipline* self,
    void* arg1,
    void* arg2,
    const uint32_t* pValue)
{
    (void)arg1;
    (void)arg2;
    if (self->m_mode <= 1)
        return 0;

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x10;
    if (g_ZiplineSystem_1422C98C8.methods->registerEntity(&g_ZiplineSystem_1422C98C8, base))
        self->m_value = *pValue;
    return 1;
}

// @decomp va=0x1409fda30 symbol=C_VortexSphere_OnDataChanged_1409FDA30 status=cleaned name=C_VortexSphere::vfunc_6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_VortexSphere_OnDataChanged_1409FDA30(
    ClientVortexSphere* self,
    int32_t updateType)
{
    VortexSphere_BaseOnDataChanged_14061DE50(self, updateType);
    if (updateType == 1)
    {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x18;
        void** vtbl = *reinterpret_cast<void***>(base);
        reinterpret_cast<UpdateVortexFn>(vtbl[0x3a0 / 8])(base, gpGlobals_Client_14171F448->frametime);
    }

    if (self->m_activeCount != 0)
        self->m_activeCount = 0;

    VortexSphere_CleanupEffects_1407F17D0(self->m_effectList);
}
} // namespace ag_u18

// --- Merged from sh_combat_ops_9.cpp ---
namespace ag_u19 {
// Shared weapons, combat, zipline, entity item, and CUtlVector destructor helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_ws {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CUtlMem_w3d_ws {
    void* m_pMemory;  // +0x00
    s64 m_nAlloc;     // +0x08
    s64 m_nGrow;      // +0x10 (negative = external)
};

struct UtlVec18_w3d_ws {
    void* vtbl;
    u8 pad08[0x10];
    CUtlMem_w3d_ws m_vec; // +0x18
};

struct UtlVec2_w3d_ws {
    void* vtbl;
    u8 pad08[0x10];
    CUtlMem_w3d_ws m_vec1; // +0x18
    u8 pad30[0x18];
    CUtlMem_w3d_ws m_vec2; // +0x48
};

struct ClientEntInfo_w3d_ws {
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x14];
};

struct EntInfo48_w3d_ws {
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0c[0x24];
};

struct EntOwnerVtbl_w3d_ws {
    bool Check4B8() {
        using Fn = bool (__fastcall*)(EntOwnerVtbl_w3d_ws*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[0x4b8 / 8])(this);
    }
    bool Check438() {
        using Fn = bool (__fastcall*)(EntOwnerVtbl_w3d_ws*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[0x438 / 8])(this);
    }
};

struct WeaponX_w3d_ws {
    u8 pad00[0x1300];
    u32 m_hOwner;
};

struct ZiplineMgr_w3d_ws {
    void** vtbl;
    void* Get50(s32 idx) {
        using Fn = void* (__fastcall*)(ZiplineMgr_w3d_ws*, s32);
        return reinterpret_cast<Fn>(vtbl[0x50 / 8])(this, idx);
    }
    void Call40(bool a, void* b, s32 c, u64 d) {
        using Fn = void (__fastcall*)(ZiplineMgr_w3d_ws*, bool, void*, s32, u64);
        reinterpret_cast<Fn>(vtbl[0x40 / 8])(this, a, b, c, d);
    }
};

struct CZipline_w3d_ws {
    u8 pad00[0xe60];
    s32 m_idx;
};

extern "C" {
    IMemAlloc_w3d_ws* g_pMemAlloc_w3d_ws;
    IMemAlloc_w3d_ws* CreateGlobalMemAlloc_w3d_ws();
    u8 g_vtbl_vec_w3d_ws;

    ClientEntInfo_w3d_ws g_clientEntList_w3d_ws[0x10000];
    EntInfo48_w3d_ws g_entList48_w3d_ws[0x10000];
    ZiplineMgr_w3d_ws* g_pZiplineMgr_w3d_ws;

    void Vec_Destruct_w3d_ws(CUtlMem_w3d_ws* v);
    void Vec_BaseDtor_w3d_ws(void* self);
    const char* GetKey_7bee60_w3d_ws(void* self);
    s32 FindItem_c18a70_w3d_ws(void* ctx, const char* key, s32 a, s32 b, void* c);
    void SetItemI_c191c0_w3d_ws(void* ent, void* ctx, s32 idx, s32 val);
    void SetItemP_c19690_w3d_ws(void* ent, void* ctx, s32 idx, void* val);
}

static __forceinline void PurgeVec_w3d_ws(CUtlMem_w3d_ws* v) {
    if (v->m_nGrow >= 0) {
        if (v->m_pMemory) {
            void* pMem = v->m_pMemory;
            IMemAlloc_w3d_ws* pAlloc = g_pMemAlloc_w3d_ws;
            if (!pAlloc) {
                pAlloc = CreateGlobalMemAlloc_w3d_ws();
                pMem = v->m_pMemory;
                g_pMemAlloc_w3d_ws = pAlloc;
            }
            pAlloc->Free(pMem);
            v->m_pMemory = nullptr;
        }
        v->m_nAlloc = 0;
    }
}

static __forceinline void* LookupClient_w3d_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_clientEntList_w3d_ws[i].m_SerialNumber == static_cast<s32>(h >> 16)) {
        return g_clientEntList_w3d_ws[i].m_pEntity;
    }
    return nullptr;
}

static __forceinline void* LookupEnt48_w3d_ws(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    u32 i = static_cast<u16>(h);
    if (g_entList48_w3d_ws[i].m_SerialNumber == static_cast<s32>(h >> 16)) {
        return g_entList48_w3d_ws[i].m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140fd2fc0 size=71 status=cleaned symbol=CZipline_vfunc24_w3d
extern "C" DECOMP_NOINLINE void CZipline_vfunc24_w3d(CZipline_w3d_ws* self) {
    void* ent = g_pZiplineMgr_w3d_ws->Get50(self->m_idx);
    if (ent) {
        g_pZiplineMgr_w3d_ws->Call40(true, ent, -1, 0);
    }
}

// @decomp va=0x140a5bf30 size=106 status=cleaned symbol=WeaponX_vfunc135_w3d
extern "C" DECOMP_NOINLINE bool WeaponX_vfunc135_w3d(WeaponX_w3d_ws* self) {
    EntOwnerVtbl_w3d_ws* owner = static_cast<EntOwnerVtbl_w3d_ws*>(LookupClient_w3d_ws(self->m_hOwner));
    return owner && owner->Check4B8() && reinterpret_cast<u8*>(owner)[0x3a93] && owner->Check438();
}

// @decomp va=0x1410360d0 size=143 status=cleaned symbol=EntItemSetI_10360d0_w3d
extern "C" DECOMP_NOINLINE void EntItemSetI_10360d0_w3d(u8* self, void* ctx, s32 val) {
    const char* key = GetKey_7bee60_w3d_ws(self);
    s32 idx = FindItem_c18a70_w3d_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemI_c191c0_w3d_ws(LookupEnt48_w3d_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, val);
    }
}

// @decomp va=0x141036360 size=143 status=cleaned symbol=EntItemSetP_1036360_w3d
extern "C" DECOMP_NOINLINE void EntItemSetP_1036360_w3d(u8* self, void* ctx, void* val) {
    const char* key = GetKey_7bee60_w3d_ws(self);
    s32 idx = FindItem_c18a70_w3d_ws(ctx, key, 3, -1, nullptr);
    if (idx >= 0) {
        SetItemP_c19690_w3d_ws(LookupEnt48_w3d_ws(*reinterpret_cast<u32*>(self + 0xb10)), ctx, idx, val);
    }
}

// @decomp va=0x140fbc820 size=120 status=cleaned symbol=UtlVec18_Dtor_w3d
extern "C" DECOMP_NOINLINE void UtlVec18_Dtor_w3d(UtlVec18_w3d_ws* self) {
    Vec_Destruct_w3d_ws(&self->m_vec);
    PurgeVec_w3d_ws(&self->m_vec);
    self->vtbl = &g_vtbl_vec_w3d_ws;
    Vec_BaseDtor_w3d_ws(self);
}

// @decomp va=0x140fea740 size=193 status=cleaned symbol=UtlVec2_Dtor_w3d
extern "C" DECOMP_NOINLINE void UtlVec2_Dtor_w3d(UtlVec2_w3d_ws* self) {
    Vec_Destruct_w3d_ws(&self->m_vec2);
    PurgeVec_w3d_ws(&self->m_vec2);
    Vec_Destruct_w3d_ws(&self->m_vec1);
    PurgeVec_w3d_ws(&self->m_vec1);
    self->vtbl = &g_vtbl_vec_w3d_ws;
    Vec_BaseDtor_w3d_ws(self);
}
} // namespace ag_u19
