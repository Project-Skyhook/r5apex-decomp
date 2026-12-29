// Engine core client state and CEngineClient helpers.
typedef unsigned char u8;
typedef int s32;

struct Vec3 {
    float x, y, z;
};

struct StringTable {
    u8 pad00[0x10];
    void** m_items; // 0x10
    s32 m_count;    // 0x18
};

struct ClientState {
    void** vtable;
    u8 pad08[0x18d24];
    s32 m_prev18D2C;          // 0x18d2c
    Vec3 m_vec18D30;          // 0x18d30
    s32 m_val18D3C;           // 0x18d3c
    s32 m_id18D40;            // 0x18d40
    u8 pad18D44[0x34a28 - 0x18d44];

    __forceinline s32 GetLocalSlot() {
        return reinterpret_cast<s32(__fastcall*)(ClientState*)>(vtable[0x28 / 8])(this);
    }
};
static_assert(sizeof(ClientState) == 0x34a28, "ClientState size");

extern "C" {
    extern ClientState g_cl_14180a080[];   // 0x14180a080
    extern Vec3 g_vec_167215070;           // 0x167215070
    extern u8 g_strTblBase_1634f4630[];    // 0x1634f4630
    extern void** g_pHost_14d40b378;       // 0x14d40b378
    extern s32 g_bFlag_14b37bd20;          // 0x14b37bd20

    StringTable* __fastcall sub_14035d810(const char* name, void* base); // 0x14035d810
    s32 __fastcall sub_14020c090(void* buf);                             // 0x14020c090

    // @decomp va=0x140203ff0 size=126 status=cleaned symbol=sub_140203ff0
    void __fastcall sub_140203ff0() {
        s32 slot = g_cl_14180a080[0].GetLocalSlot();
        g_cl_14180a080[slot].m_prev18D2C = -1;
        Vec3& dst = g_cl_14180a080[slot].m_vec18D30;
        dst.x = g_vec_167215070.x;
        dst.y = g_vec_167215070.y;
        dst.z = g_vec_167215070.z;
        g_cl_14180a080[slot].m_val18D3C = 7;
        g_cl_14180a080[slot].m_id18D40 = -1;
    }

    // @decomp va=0x1401ff680 size=86 status=cleaned symbol=sub_1401ff680
    bool __fastcall sub_1401ff680(void* /*self*/, const char* name, s32 idx, void** out) {
        StringTable* tbl;
        if (idx < 0)
            return false;
        tbl = sub_14035d810(name, g_strTblBase_1634f4630);
        if (!tbl)
            return false;
        if (idx >= tbl->m_count)
            return false;
        *out = tbl->m_items[idx];
        return true;
    }

    // @decomp va=0x140205560 size=89 status=cleaned symbol=sub_140205560
    void __fastcall sub_140205560() {
        void** host = g_pHost_14d40b378;
        void** obj = reinterpret_cast<void**(__fastcall*)(void**)>(
            reinterpret_cast<void**>(*host)[0x3f0 / 8])(host);
        char buf[0x500];
        s32 len = !g_bFlag_14b37bd20 ? 0 : sub_14020c090(buf);
        reinterpret_cast<void(__fastcall*)(void**, s32, char*)>(
            reinterpret_cast<void**>(*obj)[0xa8 / 8])(obj, len, buf);
        reinterpret_cast<void(__fastcall*)(void**)>(
            reinterpret_cast<void**>(*obj)[0x08 / 8])(obj);
    }
}
