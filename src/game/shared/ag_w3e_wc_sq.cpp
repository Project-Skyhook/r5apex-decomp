// Shared weapons/combat Squirrel script bindings.
#include "vscript/script_instance.h"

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
