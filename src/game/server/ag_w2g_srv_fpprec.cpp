// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Server timestamp offset calculation helper.
typedef unsigned int u32;
typedef long long s64;

struct ConVarFloat {
    unsigned char pad00[0x68];
    float m_val; // 0x68
};

extern "C" {
    extern ConVarFloat* g_cvar_142388778; // 0x142388778
    void __cdecl sub_1411bbd44(s64* out); // 0x1411bbd44
}

extern "C" {

// @decomp va=0x140c68120 size=87 status=cleaned symbol=sub_140c68120
s64 __fastcall sub_140c68120() {
    s64 t;
    sub_1411bbd44(&t);
    float hrs = g_cvar_142388778->m_val;
    if (hrs == 0.0f)
        return static_cast<u32>(t);
    t += static_cast<s64>(hrs * 24.0f * 60.0f * 60.0f);
    return t;
}

} // extern "C"
