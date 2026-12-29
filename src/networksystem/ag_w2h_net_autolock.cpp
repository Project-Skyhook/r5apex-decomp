// Network CAutoLock slot release helper.
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

struct NetTable {
    u8 pad00[0x08];
    u8* m_slots; // 0x08 (stride 0xa0)
};

extern "C" {
    extern u8 g_sentinel_1634f4390[];                             // 0x1634f4390
    extern NetTable g_tblA_1418744b0;                             // 0x1418744b0
    extern NetTable g_tblB_1418744e0;                             // 0x1418744e0
    extern u8 g_csA_1634f42d8[];                                  // 0x1634f42d8
    extern u8 g_csB_1634f4300[];                                  // 0x1634f4300
    extern void (__fastcall* EnterCriticalSection_imp)(void* cs); // 0x1412969c0
    extern void (__fastcall* LeaveCriticalSection_imp)(void* cs); // 0x1412969b0

    u16 __fastcall sub_14033f5e0(NetTable* tbl, void* key);       // 0x14033f5e0
}

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection_imp(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection_imp(m_cs); }
};

extern "C" {

// @decomp va=0x14033f180 size=146 status=cleaned symbol=sub_14033f180
void __fastcall sub_14033f180(s32 kind, u8* item) {
    if (!item || item == g_sentinel_1634f4390)
        return;
    NetTable* tbl = (kind == 1) ? &g_tblA_1418744b0 : &g_tblB_1418744e0;
    void* cs = (kind == 1) ? g_csA_1634f42d8 : g_csB_1634f4300;
    CAutoLock lock(cs);
    u16 idx = sub_14033f5e0(tbl, item + 0x38);
    --*reinterpret_cast<s32*>(tbl->m_slots + static_cast<unsigned long long>(idx) * 0xa0 + 0x94);
}

} // extern "C"
