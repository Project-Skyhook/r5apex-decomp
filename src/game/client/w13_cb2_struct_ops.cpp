#include "tier0/platform.h"
extern "C" void* Clear_14119FFD0(void*, int, size_t);
namespace ClientStateAssign {
struct SubBlock48 { u32 m_dw[18]; };
struct Block1C { u32 m_00, m_04, m_08, m_0c, m_10, m_14, m_18; };
struct Vec4f { float x, y, z, w; };
struct ClientStateRecord {
    u32 m_00,m_04,m_08,m_0c,m_10,m_14,m_18,m_1c,m_20,m_24,m_28,m_2c,m_30;
    u8 m_34,m_35,m_36,m_37,m_38,m_39; u16 m_3a; u32 m_3c;
    u8 m_40,m_41,m_42,m_43,m_44,m_45; u8 m_pad46[2];
    SubBlock48 m_48[2];
    u8 m_d8; u8 m_pd9[3]; u32 m_dc;
    float m_e0,m_e4,m_e8,m_ec,m_f0,m_f4,m_f8,m_fc,m_100,m_104,m_108,m_10c,m_110;
    Block1C m_114[4];
    u32 m_184; u8 m_188,m_189,m_18a,m_18b,m_18c,m_18d; u8 m_p18e[2];
    float m_190,m_194,m_198; u32 m_19c; Vec4f m_1a0; u8 m_p1b0[0x78];
    u32 m_228,m_22c,m_230,m_234,m_238,m_23c; u8 m_240; u8 m_p241[3];
    u32 m_244,m_248,m_24c; u8 m_250; u8 m_p251[3];
    u32 m_254,m_258,m_25c,m_260,m_264,m_268,m_26c,m_270,m_p274; u64 m_278;
    ClientStateRecord* Assign(const ClientStateRecord& rhs);
};
// @decomp va=0x1408a63d0 symbol=?Assign@ClientStateRecord@ClientStateAssign@@QEAAPEAU12@AEBU12@@Z status=cleaned name=ClientStateRecord::Assign subsys=client_entities
DECOMP_NOINLINE ClientStateRecord* ClientStateRecord::Assign(const ClientStateRecord& rhs) {
    if (this != &rhs) {
        m_00 = rhs.m_00; m_04 = rhs.m_04; m_08 = rhs.m_08; m_0c = rhs.m_0c;
        m_10 = rhs.m_10; m_14 = rhs.m_14; m_18 = rhs.m_18; m_1c = rhs.m_1c;
        m_20 = rhs.m_20; m_24 = rhs.m_24; m_28 = rhs.m_28; m_2c = rhs.m_2c; m_30 = rhs.m_30;
        m_34 = rhs.m_34; m_35 = rhs.m_35; m_36 = rhs.m_36;
        *(u16*)&m_37 = *(const u16*)&rhs.m_37; m_3a = rhs.m_3a; m_3c = rhs.m_3c;
        m_184 = rhs.m_184; m_270 = rhs.m_270;
        for (int i = 0; i < 4; ++i) {
            m_114[i].m_00 = rhs.m_114[i].m_00; m_114[i].m_04 = rhs.m_114[i].m_04;
            m_114[i].m_08 = rhs.m_114[i].m_08; m_114[i].m_0c = rhs.m_114[i].m_0c;
            m_114[i].m_10 = rhs.m_114[i].m_10; m_114[i].m_14 = rhs.m_114[i].m_14;
            m_114[i].m_18 = rhs.m_114[i].m_18;
        }
        m_40 = rhs.m_40; m_41 = rhs.m_41; m_42 = rhs.m_42;
        for (int i = 0; i < 2; ++i) { u32* d = m_48[i].m_dw; const u32* s = rhs.m_48[i].m_dw; for (u32 j = 0; j < 18; ++j) d[j] = s[j]; }
        m_d8 = rhs.m_d8; m_dc = rhs.m_dc;
        m_e0 = rhs.m_e0; m_e4 = rhs.m_e4; m_e8 = rhs.m_e8; m_ec = rhs.m_ec;
        m_f0 = rhs.m_f0; m_f4 = rhs.m_f4; m_f8 = rhs.m_f8; m_fc = rhs.m_fc;
        m_100 = rhs.m_100; m_104 = rhs.m_104; m_108 = rhs.m_108; m_10c = rhs.m_10c; m_110 = rhs.m_110;
        m_188 = rhs.m_188; m_189 = rhs.m_189; m_18d = rhs.m_18d;
        m_190 = rhs.m_190; m_194 = rhs.m_194; m_198 = rhs.m_198; m_19c = rhs.m_19c;
        m_1a0 = rhs.m_1a0; m_278 = rhs.m_278; m_18a = rhs.m_18a;
        m_228 = rhs.m_228; m_22c = rhs.m_22c; m_230 = rhs.m_230; m_234 = rhs.m_234; m_238 = rhs.m_238; m_23c = rhs.m_23c;
        m_240 = rhs.m_240; m_244 = rhs.m_244; m_248 = rhs.m_248; m_24c = rhs.m_24c;
        m_250 = rhs.m_250; m_254 = rhs.m_254; m_258 = rhs.m_258; m_25c = rhs.m_25c;
        m_18b = rhs.m_18b; m_18c = rhs.m_18c;
        m_260 = rhs.m_260; m_264 = rhs.m_264; m_268 = rhs.m_268; m_26c = rhs.m_26c;
        *(u16*)((u8*)this + 0x43) = *(const u16*)((const u8*)&rhs + 0x43);
        m_45 = rhs.m_45;
    }
    return this;
}
}
