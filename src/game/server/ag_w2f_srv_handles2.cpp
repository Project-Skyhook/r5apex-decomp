// Server entity virtual dispatch helpers using IsValid + GetNoInvalid handle checks.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    void __cdecl sub_140b38a40(void* p); // 0x140b38a40
}

struct CBaseHandle {
    u32 m_Index;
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
    u8 pad08[0x308];
    CBaseHandle m_h310; // 0x310
    u8 pad314[0x17c];
    void (__fastcall* m_cb490)(CBaseEntity*, void*, void*); // 0x490
};

extern "C" {

// @decomp va=0x140cf8940 size=133 status=cleaned symbol=shared_vfunc_cf8940
void __fastcall shared_vfunc_cf8940(CBaseEntity* self, void* a, void* b) {
    if (self->m_cb490)
        self->m_cb490(self, a, b);
    CBaseHandle h = self->m_h310;
    if (h.IsValid()) {
        CBaseEntity* o = h.GetNoInvalid();
        reinterpret_cast<void(__fastcall*)(CBaseEntity*, void*, void*)>(o->vtable[0x410 / 8])(o, a, b);
    }
}

// @decomp va=0x140cfc2d0 size=131 status=cleaned symbol=sub_140cfc2d0
void __fastcall sub_140cfc2d0(CBaseEntity* self) {
    CBaseHandle h = self->m_h310;
    if (!h.IsValid())
        return;
    CBaseEntity* owner = h.GetNoInvalid();
    void* res = reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(owner->vtable[0x188 / 8])(owner);
    if (res)
        sub_140b38a40(res);
    if (reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(self->vtable[0x188 / 8])(self))
        reinterpret_cast<void*(__fastcall*)(CBaseEntity*)>(self->vtable[0x188 / 8])(self);
}

} // extern "C"
