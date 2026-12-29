// Shared weapons and combat helper functions and Squirrel bindings.

#include <stddef.h>
#include <stdint.h>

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
