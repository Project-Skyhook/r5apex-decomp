// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// --- Merged from sh_combat_ops_ltcg_fpprecise_4.cpp ---
namespace ag_u0 {
// Weapons and combat LTCG helpers with dead-arg elimination and RB-tree purge.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct SQObject_w3hl {
    u8 data[0x10];
};

struct SQVMShared_w3hl {
    u8 pad00[0x4428];
    void* stack;
    u8 pad4430[0x08];
    s32 errCount;
};

struct SQVM_w3hl {
    u8 pad00[0x58];
    void* args;
    SQVMShared_w3hl* shared;
};

struct IMemAlloc_w3hl {
    void** vtbl;
    void Free(void* p) {
        reinterpret_cast<void (__fastcall*)(IMemAlloc_w3hl*, void*)>(vtbl[5])(this, p);
    }
};

struct CUtlMem_w3hl {
    void* mem;
    s64 allocCount;
    s64 growFlags;

    void Purge(IMemAlloc_w3hl*& gAlloc, IMemAlloc_w3hl* (__fastcall* createFn)()) {
        if (growFlags >= 0) {
            if (mem) {
                IMemAlloc_w3hl* pAlloc = gAlloc;
                void* pMem = mem;
                if (!pAlloc) {
                    pAlloc = createFn();
                    pMem = mem;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                mem = nullptr;
            }
            allocCount = 0;
        }
    }
};

struct RBTree_w3hl {
    CUtlMem_w3hl mem;
    u8 pad18[0x04];
    u16 root;
    u8 pad1e[0x02];
    u16 firstFree;
    u16 numFree;
    void* elements;
};

static volatile u64 g_sink_w3hl;

static DECOMP_NOINLINE void Srv_DamageCall_w3hl(
    u8* self, u64 z, const void* arg, u32 negOne, s32 v, u64 /*unused28*/, u8 one, u8 zero, u64 /*unused40*/) {
    g_sink_w3hl += reinterpret_cast<u64>(self) + z + reinterpret_cast<u64>(arg) + negOne + v + one + zero;
}

static DECOMP_NOINLINE void* sq_getentity_obj_w3hl(SQVM_w3hl* /*vm*/, SQObject_w3hl* obj, void* typeTag) {
    g_sink_w3hl += reinterpret_cast<u64>(obj) + reinterpret_cast<u64>(typeTag);
    return nullptr;
}

extern "C" __declspec(dllexport) void Keep_w3hl() {
    Srv_DamageCall_w3hl(nullptr, 1, nullptr, 0, 0, 0, 0, 1, 0);
    g_sink_w3hl += reinterpret_cast<u64>(sq_getentity_obj_w3hl(nullptr, nullptr, nullptr));
}

extern "C" {
bool __fastcall sq_getentity_w3hl(SQVM_w3hl* vm, void** outEnt);
extern u8 g_EntTypeTag_w3hl;
void __fastcall WepWarn_w3hl(const char* msg);
void __fastcall SmartAmmo_TrackEnt_w3hl(void* self, void* target);
void __fastcall sq_throw_w3hl(void* stack, SQVM_w3hl* vm);
void __fastcall RBTree_Clear_w3hl(RBTree_w3hl* self);
extern IMemAlloc_w3hl* g_pMemAlloc_w3hl;
IMemAlloc_w3hl* __fastcall CreateGlobalMemAlloc_w3hl();
}

// @decomp va=0x1410113c0 size=40 status=cleaned symbol=SrvWep_DamageWrap_w3h
extern "C" DECOMP_NOINLINE void SrvWep_DamageWrap_w3h(u8* self, const void* arg, s32 v) {
    Srv_DamageCall_w3hl(self, 0, arg, 0xffffffffu, v, 0, 1, 0, 0);
}

// @decomp va=0x141020d30 size=112 status=cleaned symbol=SrvRBTree_Purge_w3h
extern "C" DECOMP_NOINLINE void SrvRBTree_Purge_w3h(RBTree_w3hl* self) {
    RBTree_Clear_w3hl(self);
    self->mem.Purge(g_pMemAlloc_w3hl, CreateGlobalMemAlloc_w3hl);
    self->firstFree = 0;
    self->numFree = 0xffffu;
    self->root = 0xffffu;
    self->elements = self->mem.mem;
}

// @decomp va=0x141025800 size=132 status=cleaned symbol=SQ_SmartAmmo_TrackEntity_w3h
extern "C" DECOMP_NOINLINE s32 SQ_SmartAmmo_TrackEntity_w3h(SQVM_w3hl* vm) {
    void* ent;
    if (!sq_getentity_w3hl(vm, &ent)) {
        return -1;
    }
    SQObject_w3hl obj = *reinterpret_cast<SQObject_w3hl*>(reinterpret_cast<u8*>(vm->args) + 0x10);
    void* other = sq_getentity_obj_w3hl(vm, &obj, &g_EntTypeTag_w3hl);
    if (!other) {
        WepWarn_w3hl("SmartAmmo_TrackEntity(): no entity given.\n");
    } else {
        SmartAmmo_TrackEnt_w3hl(ent, other);
    }
    SQVMShared_w3hl* shared = vm->shared;
    if (shared->errCount == 0) {
        return 0;
    }
    sq_throw_w3hl(shared->stack, vm);
    return -1;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_ltcg_fpprecise_5.cpp ---
namespace ag_u1 {
// Weapons and combat Stricmp-based KeyValue and attachment helpers.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef short s16;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace WpnStricmpW3I {

static volatile u64 g_sink_w3iws = 0;

static DECOMP_NOINLINE s32 Stricmp_140466D30_w3iws(const char* a, const char* b) {
    u64 p = reinterpret_cast<u64>(a);
    u64 q = reinterpret_cast<u64>(b);
    u64 t1 = (p ^ q) + static_cast<u64>(*a);
    u64 t2 = (p + q) + static_cast<u64>(*b);
    g_sink_w3iws += t1 ^ (t2 >> 3) ^ (p >> 1) ^ (q << 1);
    return static_cast<s32>(t1 - t2);
}

struct EntSlot32 {
    u8* ent;
    u32 serial;
    u8 pad0c[0x14];
};

extern "C" {
extern u8* g_NetDirtyMgr_14D4EC368_w3iws;
extern u32 g_RefHandle_14172EA9C_w3iws;
extern EntSlot32 g_EntList32_141F33F58_w3iws[];
s32 __cdecl Atoi_1411ADD80_w3iws(const char* s);
s32 __cdecl Sscanf_1401DBD60_w3iws(const char* s, const char* fmt, ...);
u8 __fastcall BaseKeyValue_140B5B2E0_w3iws(u8* self, const char* key, const char* val);
void __fastcall StopAttachment_1409A7690_w3iws(u8* self, const char* name);
void __fastcall StartAttachment_1409A7600_w3iws(u8* self, const char* name, float blend);
}

static __forceinline void MarkNetDirty(u8* self) {
    s16 idx = *reinterpret_cast<s16*>(self + 0x58);
    if (idx != -1) {
        s16* flags = *reinterpret_cast<s16**>(g_NetDirtyMgr_14D4EC368_w3iws + 0x78);
        _InterlockedOr16(&flags[static_cast<s64>(idx) + 0x20], 0x200);
    }
}

static __forceinline u8* LookupEnt32(u32 h) {
    if (h == 0xffffffffu) {
        return nullptr;
    }
    EntSlot32* slot = &g_EntList32_141F33F58_w3iws[h & 0xffffu];
    if (slot->serial != (h >> 16)) {
        return nullptr;
    }
    return slot->ent;
}

} // namespace WpnStricmpW3I

using namespace WpnStricmpW3I;

extern "C" __declspec(dllexport) s32 Keep_WpnStricmp_w3i(const char* a, const char* b) {
    return Stricmp_140466D30_w3iws(a, b);
}

// @decomp va=0x140fd1750 size=363 status=cleaned symbol=CZiplineEnd_vfunc27_w3i
extern "C" DECOMP_NOINLINE u8 CZiplineEnd_vfunc27_w3i(u8* self, const char* key, const char* val) {
    if (Stricmp_140466D30_w3iws(key, "ZiplineAutoDetachDistance") == 0) {
        float dist = static_cast<float>(Atoi_1411ADD80_w3iws(val));
        float cur = *reinterpret_cast<float*>(self + 0xb10);
        if (cur != dist) {
            MarkNetDirty(self);
            *reinterpret_cast<float*>(self + 0xb10) = dist;
        }
        return 1;
    }
    if (Stricmp_140466D30_w3iws(key, "ZiplinePushOffInDirectionX") == 0) {
        if (Atoi_1411ADD80_w3iws(val) != 0 && self[0xb14] != 1) {
            MarkNetDirty(self);
            self[0xb14] = 1;
        }
        return 1;
    }
    if (Stricmp_140466D30_w3iws(key, "ZiplineBreakableBasePosition") == 0) {
        struct Vec3 { float x, y, z; };
        Vec3 v;
        if (Sscanf_1401DBD60_w3iws(val, "%g %g %g", &v.x, &v.y, &v.z) == 3) {
            *reinterpret_cast<float*>(self + 0xb1c) = v.x;
            *reinterpret_cast<float*>(self + 0xb20) = v.y;
            *reinterpret_cast<float*>(self + 0xb24) = v.z;
        }
        return 1;
    }
    return BaseKeyValue_140B5B2E0_w3iws(self, key, val);
}

// @decomp va=0x140a5f6e0 size=298 status=cleaned symbol=Weapon_SwitchAttachment_w3i
extern "C" DECOMP_NOINLINE const char* Weapon_SwitchAttachment_w3i(
    u8* self, const char* oldName, const char* newName, float blend) {
    u8* ref = LookupEnt32(g_RefHandle_14172EA9C_w3iws);
    if (ref) {
        void** vt = *reinterpret_cast<void***>(self);
        u8* ownerObj = reinterpret_cast<u8* (__fastcall*)(void*)>(vt[0x608 / 8])(self);
        u8* ownerEnt = nullptr;
        u32 oh = *reinterpret_cast<u32*>(ownerObj + 0x1300);
        if (oh != 0xffffffffu) {
            u64 idx = static_cast<u16>(oh);
            EntSlot32* list = g_EntList32_141F33F58_w3iws;
            if (list[idx].serial == (oh >> 16)) {
                ownerEnt = list[idx].ent;
            }
        }
        if (ownerEnt) {
            void** ovt = *reinterpret_cast<void***>(ownerEnt);
            u8* player = reinterpret_cast<u8* (__fastcall*)(void*)>(ovt[0x550 / 8])(ownerEnt);
            if (player) {
                u64 mask = *reinterpret_cast<u64*>(ref + 0x9e8);
                if ((*reinterpret_cast<u64*>(self + 0x9e8) & mask) == 0 ||
                    (*reinterpret_cast<u64*>(player + 0x9e8) & mask) == 0) {
                    return oldName;
                }
            }
        }
    }
    const char* a = oldName ? oldName : "";
    const char* b = newName ? newName : "";
    if (Stricmp_140466D30_w3iws(a, b) != 0) {
        if (a[0] != '\0') {
            StopAttachment_1409A7690_w3iws(self, a);
        }
        if (b[0] != '\0') {
            StartAttachment_1409A7600_w3iws(self, b, blend);
        }
    }
    return b;
}
} // namespace ag_u1
