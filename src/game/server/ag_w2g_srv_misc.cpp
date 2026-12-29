// Server and world entity dirty-flag, handle, thread-local allocator, and constructor helpers.
#include <intrin.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef short s16;
typedef int s32;
typedef long long s64;

struct CBaseEntity;

struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* m_pEdicts; // 0x78
};

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const;
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;             // 0x58
    u8 pad5a[0x2ce];
    u8 m_phys328[0x28];        // 0x328
    u32 m_physFlags350;        // 0x350
    u8 pad354[0x2e8];
    u8 m_flag63c;              // 0x63c
    u8 pad63d[0xf1b];
    CBaseHandle m_ring1558[8]; // 0x1558
    s32 m_head1578;            // 0x1578
    s32 m_count157c;           // 0x157c
    u8 pad1580[0x48f4];
    u8 m_flag5e74;             // 0x5e74
    u8 pad5e75[0x4cf];
    CBaseHandle m_h6344;       // 0x6344
};

extern "C" {
    extern u8 __ImageBase[];
    extern CEntInfo g_entInfoList[];                   // 0x14241f1a8
    extern CGlobalVarsBase* g_pGlobals_14d4ec368;      // 0x14d4ec368
    extern void* g_pObj_14d4ec388;                     // 0x14d4ec388
    extern u32 g_tid_1641e443c;                        // 0x1641e443c
    extern void* g_pFallbackA_14d4d9700;               // 0x14d4d9700
    extern void* g_pFallbackB_14d4ea680;               // 0x14d4ea680
    extern u8 g_vtD03_14150da40[];                     // 0x14150da40

    extern u32 (__fastcall* GetCurrentThreadId_imp)(); // 0x141296978

    void __cdecl sub_1408ddb70(const char* fmt, ...);              // 0x1408ddb70
    void __cdecl sub_140ce3770(CBaseEntity* self, u8 flag);        // 0x140ce3770
    void __cdecl sub_140b72a90(void* phys, u32 flags);             // 0x140b72a90
    void __cdecl sub_140b75090(void* phys);                        // 0x140b75090
    void __cdecl sub_140b74d70(void* phys);                        // 0x140b74d70
}

__forceinline CBaseEntity* CBaseHandle::Get() const {
    if (m_Index == 0xffffffffu)
        return nullptr;
    CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
    return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
}

static __forceinline void MarkDirty(CBaseEntity* self) {
    s16 idx = self->m_edict58;
    if (idx != -1) {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        _InterlockedOr16(&flags[idx], 0x200);
    }
}

extern "C" {

// @decomp va=0x140c44b60 size=84 status=cleaned symbol=sub_140c44b60
void* __fastcall sub_140c44b60() {
    u32 isNotMain = (GetCurrentThreadId_imp() != g_tid_1641e443c) ? 1u : 0u;
    s32 slot = *reinterpret_cast<s32*>(__ImageBase + static_cast<u64>(isNotMain) * 4 + 0x0d4ee8b8);
    if (slot != 0) {
        void* p = *reinterpret_cast<void**>(
            __ImageBase + (static_cast<u64>(isNotMain) * 0x200 + static_cast<s64>(slot)) * 8 + 0x0d4ee8b8);
        if (p)
            return p;
    }
    return !isNotMain ? g_pFallbackA_14d4d9700 : g_pFallbackB_14d4ea680;
}

// @decomp va=0x140d03e00 size=97 status=cleaned symbol=sub_140d03e00
CBaseEntity* __fastcall sub_140d03e00(CBaseEntity* self) {
    sub_140ce3770(self, 1);
    self->vtable = reinterpret_cast<void**>(g_vtD03_14150da40);
    self->m_flag63c = 0;
    void* phys = self->m_phys328;
    sub_140b72a90(phys, *reinterpret_cast<u32*>(reinterpret_cast<u8*>(phys) + 0x28) | 0x4000u);
    sub_140b75090(self->m_phys328);
    sub_140b74d70(self->m_phys328);
    return self;
}

// @decomp va=0x140dd7ef0 size=98 status=cleaned symbol=sub_140dd7ef0
void __fastcall sub_140dd7ef0(CBaseEntity* self) {
    s16 idx = self->m_edict58;
    s32 edict = (idx != -1) ? idx : 0;
    void* obj = g_pObj_14d4ec388;
    u8 val = reinterpret_cast<u8(__fastcall*)(void*, s32)>((*reinterpret_cast<void***>(obj))[0x78 / 8])(obj, edict);
    if (self->m_flag5e74 != val) {
        MarkDirty(self);
        self->m_flag5e74 = val;
    }
}

// @decomp va=0x140dc59c0 size=193 status=cleaned symbol=sub_140dc59c0
void __fastcall sub_140dc59c0(CBaseEntity* self, CBaseEntity* pet) {
    if (pet && !reinterpret_cast<bool(__fastcall*)(CBaseEntity*)>(pet->vtable[0x230 / 8])(pet)) {
        sub_1408ddb70("SetPetTitan: Pet is not an NPC");
        return;
    }
    if (self->m_h6344.Get() != pet) {
        MarkDirty(self);
        if (pet) {
            self->m_h6344.m_Index = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pet) + 8);
            return;
        }
        self->m_h6344.m_Index = 0xffffffffu;
    }
}

// @decomp va=0x140c25120 size=195 status=cleaned symbol=sub_140c25120
int __fastcall sub_140c25120(CBaseEntity* self, CBaseEntity* target) {
    for (s32 i = self->m_count157c - 1; i > 0; --i) {
        s32 idx = (self->m_head1578 + i) % 8;
        if (self->m_ring1558[idx].Get() == target) {
            s32 prevIdx = (idx == 0) ? 7 : (idx - 1);
            CBaseEntity* prev = self->m_ring1558[prevIdx].Get();
            if (!prev)
                return 0;
            return reinterpret_cast<int(__fastcall*)(CBaseEntity*)>(prev->vtable[0x270 / 8])(prev);
        }
    }
    return 0;
}

} // extern "C"
