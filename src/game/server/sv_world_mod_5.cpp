// Server world: copies a ServerCommandRecord value.
#include "tier0/platform.h"

namespace ServerCommandAssign {
struct SubBlock48 { u32 m_dw[18]; };
struct Block1C { u32 m_00, m_04, m_08, m_0c, m_10, m_14, m_18; };
struct ServerCommandRecord {
    u32 m_00,m_04,m_08,m_0c,m_10,m_14,m_18,m_1c,m_20,m_24,m_28,m_2c,m_30;
    u8 m_34,m_35,m_36,m_37,m_38,m_39; u16 m_3a; u32 m_3c;
    u8 m_40,m_41,m_42,m_43,m_44,m_45; u8 m_pad46[2];
    SubBlock48 m_48[2];
    u8 m_d8; u8 m_pd9[3]; u32 m_dc;
    float m_e0,m_e4,m_e8,m_ec,m_f0,m_f4,m_f8,m_fc,m_100,m_104,m_108,m_10c,m_110;
    Block1C m_114[4];
    u32 m_184; u8 m_188,m_189,m_18a,m_18b,m_18c,m_18d; u8 m_p18e[2];
    float m_190,m_194,m_198; u32 m_19c;
    u32 m_1a0,m_1a4; u8 m_1a8; u8 m_p1a9[3];
    u32 m_1ac,m_1b0,m_1b4; u8 m_1b8; u8 m_p1b9[3];
    u32 m_1bc,m_1c0,m_1c4,m_1c8,m_1cc,m_1d0,m_1d4,m_1d8;
    ServerCommandRecord* Assign(const ServerCommandRecord& rhs);
};
// @decomp va=0x140c3be20 symbol=?Assign@ServerCommandRecord@ServerCommandAssign@@QEAAPEAU12@AEBU12@@Z status=cleaned name=ServerCommandRecord::Assign subsys=server_and_world
DECOMP_NOINLINE ServerCommandRecord* ServerCommandRecord::Assign(const ServerCommandRecord& rhs) {
    if (this != &rhs) {
        m_00 = rhs.m_00; m_04 = rhs.m_04; m_08 = rhs.m_08; m_0c = rhs.m_0c;
        m_10 = rhs.m_10; m_14 = rhs.m_14; m_18 = rhs.m_18; m_1c = rhs.m_1c;
        m_20 = rhs.m_20; m_24 = rhs.m_24; m_28 = rhs.m_28; m_2c = rhs.m_2c; m_30 = rhs.m_30;
        m_34 = rhs.m_34; m_35 = rhs.m_35; m_36 = rhs.m_36;
        *(u16*)&m_37 = *(const u16*)&rhs.m_37; m_3a = rhs.m_3a; m_3c = rhs.m_3c;
        m_184 = rhs.m_184; m_1d8 = rhs.m_1d8;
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
        m_188 = rhs.m_188; m_189 = rhs.m_189; m_18a = rhs.m_18a;
        m_190 = rhs.m_190; m_194 = rhs.m_194; m_198 = rhs.m_198; m_19c = rhs.m_19c;
        m_1a0 = rhs.m_1a0;
        m_1a4 = rhs.m_1a4;
        m_1a8 = rhs.m_1a8;
        m_1ac = rhs.m_1ac;
        m_1b0 = rhs.m_1b0;
        m_1b4 = rhs.m_1b4;
        m_1b8 = rhs.m_1b8;
        m_1bc = rhs.m_1bc;
        m_1c0 = rhs.m_1c0;
        m_1c4 = rhs.m_1c4;
        m_18b = rhs.m_18b;
        m_18c = rhs.m_18c;
        m_1c8 = rhs.m_1c8;
        m_1cc = rhs.m_1cc;
        m_1d0 = rhs.m_1d0;
        m_1d4 = rhs.m_1d4;
        m_18d = rhs.m_18d;
        *(u16*)((u8*)this + 0x43) = *(const u16*)((const u8*)&rhs + 0x43);
        m_45 = rhs.m_45;
    }
    return this;
}
}
