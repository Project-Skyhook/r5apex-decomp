// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Particle initializer flag helper matched under /fp:precise.

typedef unsigned char u8;
typedef unsigned int u32;

#define DECOMP_NOINLINE __declspec(noinline)

struct CInitSeqCP_w3d {
    u8 pad00[0x78];
    u8 m_bLocal;
    u8 pad79[0x07];
    float m_vec[3];
};

extern "C" {
    float g_refVec_SeqCP_w3d[3];
}

// @decomp va=0x140ab7160 size=96 status=cleaned symbol=C_INIT_SequenceFromCP_vfunc7_w3d
extern "C" DECOMP_NOINLINE u32 C_INIT_SequenceFromCP_vfunc7_w3d(CInitSeqCP_w3d* self) {
    bool diff = !(g_refVec_SeqCP_w3d[0] == self->m_vec[0] &&
                  g_refVec_SeqCP_w3d[1] == self->m_vec[1] &&
                  g_refVec_SeqCP_w3d[2] == self->m_vec[2]);
    u32 flags = 0x200u;
    if (diff) {
        flags = 0x205u;
    }
    if (self->m_bLocal == 1) {
        flags |= 2u;
    }
    return flags;
}
