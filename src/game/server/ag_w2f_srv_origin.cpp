// Server entity local/world origin and angle accessors.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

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

struct Vec3 {
    float x, y, z;
};
static_assert(sizeof(Vec3) == 12, "Vec3 size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    void __cdecl CalcAbsPosition_140d00790(CBaseEntity* self); // 0x140d00790
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index != 0xffffffffu) {
            u32 i = m_Index;
            if (g_entInfoList[static_cast<u16>(i)].m_serialNumber == (i >> 16))
                return g_entInfoList[static_cast<u16>(i)].m_pEntity;
        }
        return nullptr;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x228];
    u32 m_flags230; // 0x230
    u8 pad234[0xdc];
    CBaseHandle m_hParent; // 0x310
    u8 pad314[0x13c];
    Vec3 m_absOrigin; // 0x450
    Vec3 m_absAngles; // 0x45c
    u8 pad468[0xec];
    Vec3 m_localOrigin; // 0x554
    Vec3 m_localAngles; // 0x560
};

extern "C" {

// @decomp va=0x140d03c40 size=132 status=cleaned symbol=shared_vfunc_d03c40
Vec3* __fastcall shared_vfunc_d03c40(CBaseEntity* self, Vec3* out) {
    Vec3 tmp;
    if (self->m_hParent.Get()) {
        tmp = self->m_localOrigin;
    } else {
        if (u8(self->m_flags230 >> 11) & 1)
            CalcAbsPosition_140d00790(self);
        tmp = self->m_absOrigin;
    }
    *out = tmp;
    return out;
}

// @decomp va=0x140d03cd0 size=132 status=cleaned symbol=shared_vfunc_d03cd0
Vec3* __fastcall shared_vfunc_d03cd0(CBaseEntity* self, Vec3* out) {
    Vec3 tmp;
    if (self->m_hParent.Get()) {
        tmp = self->m_localAngles;
    } else {
        if (u8(self->m_flags230 >> 11) & 1)
            CalcAbsPosition_140d00790(self);
        tmp = self->m_absAngles;
    }
    *out = tmp;
    return out;
}

} // extern "C"
