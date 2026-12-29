// Server networked variable setter helpers.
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
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct NetVarDesc {
    u8 m_pad00[0x0c];
    s32 m_type;   // +0x0c
    u32 m_offset; // +0x10
    u8 m_pad14[0x0c];
};
static_assert(sizeof(NetVarDesc) == 0x20, "NetVarDesc size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    extern NetVarDesc g_netVars_169509820[]; // 0x169509820

    s32 __cdecl sub_140b62790(void* self, const char* name); // 0x140b62790
    void __cdecl sub_1408ddb70(const char* fmt, ...); // 0x1408ddb70
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x494];
    CBaseHandle m_h49c; // 0x49c
};

extern "C" {

// @decomp va=0x140d0c200 size=168 status=cleaned symbol=sub_140d0c200
void __fastcall sub_140d0c200(CBaseEntity* self, const char* name, bool val) {
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return;
    CBaseEntity* target = self->m_h49c.Get();
    if (g_netVars_169509820[idx].m_type != 0) {
        sub_1408ddb70("Network var \"%s\" is not a bool", name);
        return;
    }
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, u32, bool)>(target->vtable[0x8f0 / 8])(
        target, g_netVars_169509820[idx].m_offset, val);
}

// @decomp va=0x140d0c420 size=166 status=cleaned symbol=sub_140d0c420
void __fastcall sub_140d0c420(CBaseEntity* self, const char* name, float val) {
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return;
    CBaseEntity* target = self->m_h49c.Get();
    if (g_netVars_169509820[idx].m_type != 6) {
        sub_1408ddb70("Network var \"%s\" is not a time", name);
        return;
    }
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, u32, float)>(target->vtable[0x908 / 8])(
        target, g_netVars_169509820[idx].m_offset, val);
}

} // extern "C"
