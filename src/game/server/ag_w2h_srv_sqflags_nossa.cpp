// @decomp-flags /d2SSAOptimizer-
// Server entity Squirrel VM netvar flag setter bindings.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

struct SQRefObj {
    void** vtable;
    s32 m_uiRef; // 0x08
};

struct SQObject {
    u32 m_type;   // 0x00
    u32 m_pad;    // 0x04
    union {
        s32 m_int;
        float m_float;
        SQRefObj* m_ref;
        u64 m_raw;
    };            // 0x08
};

struct SQArgSlot {
    u8 pad00[0x10];
    SQObject m_obj; // 0x10
};

struct CSQVMState {
    u8 pad00[0x4428];
    void* m_pMgr4428;  // 0x4428
    u8 pad4430[0x08];
    s32 m_hasErr4438; // 0x4438
};

struct HSQUIRRELVM {
    u8 pad00[0x58];
    SQArgSlot* m_pArg;  // 0x58
    CSQVMState* m_pSt;  // 0x60
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField {
    T m_val;

    __forceinline void Set(const T& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }

    __forceinline void operator|=(T bit) { Set(m_val | bit); }
    __forceinline void operator&=(T mask) { Set(m_val & mask); }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x22c];
    CNetVarField<u32, 0x234, 0x6f8> m_flags234;  // 0x234
    u8 pad238[0xa78];
    CNetVarField<u64, 0xcb0, 0x8e0> m_flagsCB0;  // 0xcb0
};

extern "C" {
    bool __fastcall sub_1410586e0(HSQUIRRELVM* vm, CBaseEntity** outEnt); // 0x1410586e0
    void __fastcall sub_141055b50(void* mgr, HSQUIRRELVM* vm);            // 0x141055b50
}

static __forceinline s32 FinishSqVoid(HSQUIRRELVM* vm) {
    CSQVMState* st = vm->m_pSt;
    if (!st->m_hasErr4438)
        return 0;
    sub_141055b50(st->m_pMgr4428, vm);
    return -1;
}

static __forceinline void SetBit64(CNetVarField<u64, 0xcb0, 0x8e0>& field, u64 bit, bool set) {
    if (set)
        field |= bit;
    else
        field &= ~bit;
}

static __forceinline void SetBit32(CNetVarField<u32, 0x234, 0x6f8>& field, u32 bit, bool set) {
    if (set)
        field |= bit;
    else
        field &= ~bit;
}

extern "C" {

// @decomp va=0x140e66950 size=154 status=cleaned symbol=sub_140e66950
s32 __fastcall sub_140e66950(HSQUIRRELVM* vm) {
    CBaseEntity* ent;
    if (sub_1410586e0(vm, &ent)) {
        SetBit64(ent->m_flagsCB0, 1ull << 0x11, vm->m_pArg->m_obj.m_int != 0);
        return FinishSqVoid(vm);
    }
    return -1;
}

// @decomp va=0x140e669f0 size=154 status=cleaned symbol=sub_140e669f0
s32 __fastcall sub_140e669f0(HSQUIRRELVM* vm) {
    CBaseEntity* ent;
    if (sub_1410586e0(vm, &ent)) {
        SetBit64(ent->m_flagsCB0, 1ull << 0x10, vm->m_pArg->m_obj.m_int != 0);
        return FinishSqVoid(vm);
    }
    return -1;
}

// @decomp va=0x140d1ce70 size=149 status=cleaned symbol=sub_140d1ce70
s32 __fastcall sub_140d1ce70(HSQUIRRELVM* vm) {
    CBaseEntity* ent;
    if (sub_1410586e0(vm, &ent)) {
        SetBit32(ent->m_flags234, 1u << 0x0f, vm->m_pArg->m_obj.m_int != 0);
        return FinishSqVoid(vm);
    }
    return -1;
}

} // extern "C"
