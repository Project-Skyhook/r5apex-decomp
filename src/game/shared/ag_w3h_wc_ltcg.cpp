// @decomp-ltcg
// @decomp-flags /fp:precise
// Weapons and combat LTCG helpers with dead-arg elimination and RB-tree purge.

#include <stddef.h>
#include <stdint.h>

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
