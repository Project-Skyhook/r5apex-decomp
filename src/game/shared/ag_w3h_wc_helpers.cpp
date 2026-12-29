// Weapon entity handle lookup, viewmodel updates, game-mode tags, and predicate helpers.

#include <stddef.h>
#include <stdint.h>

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
