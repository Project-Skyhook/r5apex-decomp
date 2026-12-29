// @decomp-flags /d2SSAOptimizer-
// Engine dispatch table lookup helpers.
typedef unsigned char u8;
typedef int s32;
typedef long long s64;

struct Obj456 {
    u8 m_pad00[0x48];
    void* m_table[3][10]; // 0x48
    s32 m_types[3];       // 0x138
    s32 m_cur;            // 0x144
};

extern "C" {
    extern u8* g_pCtx_14d3f7d38; // 0x14d3f7d38
    extern void** g_arr_167edd8f0[]; // 0x167edd8f0

// @decomp va=0x1404563d0 size=95 status=cleaned symbol=sub_1404563d0
void* __fastcall sub_1404563d0(Obj456* self, u8 col, u8 row) {
    void* res;
    s64 cur = self->m_cur;
    switch (self->m_types[cur]) {
    case 6:
        res = g_arr_167edd8f0[row][col];
        break;
    case 7: {
        void** base = *reinterpret_cast<void***>(g_pCtx_14d3f7d38 + 0x60);
        if (row)
            base += 10;
        res = base[col];
        break;
    }
    default:
        res = self->m_table[cur][col];
        break;
    }
    return res;
}

} // extern "C"
