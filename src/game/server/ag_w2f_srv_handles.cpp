// Server entity handle resolution and traversal helpers.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u64 m_pad20;
    u64 m_pad28;
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct EdictTable {
    u8 pad0[0x78];
    u8* m_base;
};

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    extern u8* g_pGlobals_14d4ec368; // 0x14d4ec368
    extern u8 g_clsBase_142895798[]; // 0x142895798
    extern u8 g_clsTarget_14289aa08[]; // 0x14289aa08

    void __cdecl shared_vfunc_cf8940(void* self, void* a, void* b); // 0x140cf8940
    void __cdecl sub_14101e1e0(CBaseEntity* ent); // 0x14101e1e0
    CBaseEntity* __cdecl DynamicCast_Ent(CBaseEntity* p, u32 unused, void* src, void* dst, int isRef); // 0x14119fa5c
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[m_Index & 0xffffu];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }
    __forceinline bool IsValid() const {
        if (m_Index == 0xffffffffu)
            return false;
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return e->m_serialNumber == (m_Index >> 16) && e->m_pEntity != nullptr;
    }
    __forceinline CBaseEntity* GetNoInvalid() const {
        CEntInfo* e = &g_entInfoList[static_cast<u16>(m_Index)];
        return (e->m_serialNumber != (m_Index >> 16)) ? nullptr : e->m_pEntity;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad0[0x308];
    CBaseHandle m_h310; // 0x310
    u8 pad1[0x8c];
    CBaseHandle m_hOwner; // 0x3a0
    u8 pad2[0xec];
    void (__fastcall* m_cb490)(CBaseEntity*, void*, void*); // 0x490
    u8 pad3[0x7fc];
    CBaseHandle m_hC94; // 0xc94
    u8 pad4[0x1d40];
    CBaseHandle m_h29d8; // 0x29d8
    u8 m_flag29dc; // 0x29dc
};

extern "C" {

// @decomp va=0x140d7c740 size=72 status=cleaned symbol=CBoneFollower_vfunc_130
void __fastcall CBoneFollower_vfunc_130(CBaseEntity* self, void* a, void* b) {
    if (CBaseEntity* o = self->m_hOwner.Get()) {
        reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*)>(o->vtable[0x410 / 8])(o, a, b);
        return;
    }
    shared_vfunc_cf8940(self, a, b);
}

// @decomp va=0x140d6ba60 size=71 status=cleaned symbol=CMoveHelperServer_vfunc_8
bool __fastcall CMoveHelperServer_vfunc_8(void* unused, CBaseHandle* pHandle) {
    EdictTable* globals = reinterpret_cast<EdictTable*>(g_pGlobals_14d4ec368);
    void* world = *reinterpret_cast<void**>(globals->m_base + 0x3c040);
    return pHandle->Get() == world;
}

// @decomp va=0x140cd9bd0 size=113 status=cleaned symbol=sub_140cd9bd0
void __fastcall sub_140cd9bd0(CBaseEntity* self, void* a, void* b, CBaseEntity* target, bool flag) {
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*, CBaseEntity*, bool)>(self->vtable[0x9f0 / 8])(self, a, b, target, flag);
    if (target->m_h29d8.Get() != self && target->m_flag29dc == 0) {
        sub_14101e1e0(target);
    }
}

// @decomp va=0x140e04dc0 size=122 status=cleaned symbol=sub_140e04dc0
void __fastcall sub_140e04dc0(CBaseEntity* self, void* a, void* b, CBaseEntity* stopAt) {
    CBaseEntity* cur = self;
    for (;;) {
        CBaseEntity* next = cur->m_hC94.Get();
        cur = DynamicCast_Ent(next, 0, &g_clsBase_142895798, &g_clsTarget_14289aa08, 0);
        if (!cur || cur == stopAt)
            break;
    }
}

} // extern "C"
