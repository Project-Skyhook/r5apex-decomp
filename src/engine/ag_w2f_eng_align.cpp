// @decomp-ltcg
// Engine core: buffer alignment helper.

typedef unsigned char u8;
typedef unsigned long long u64;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct AlignPool_w2fb3 {
    u64 pad00;
    u64 pad08;
    u64 m_size;
    u64 pad18;
    u64 pad20;
    void* m_pBase;
    u64 m_token;
};

extern "C" {
    extern u64 g_poolToken_w2fb3;
}

// @decomp va=0x140469990 size=64 status=cleaned symbol=sub_140469990
extern "C" DECOMP_NOINLINE void sub_140469990(AlignPool_w2fb3* self, u8* buf, u64 size) {
    u64 mis = reinterpret_cast<u64>(buf) & 0xfu;
    u64 pad;
    if (mis == 0) {
        pad = 0;
    } else {
        pad = (-static_cast<s64>(mis)) & 0xfu;
    }
    buf += pad;
    size -= pad;
    self->m_pBase = buf;
    u64 hdr = size | 1;
    self->m_size = size;
    *reinterpret_cast<u64*>(buf + 8) = hdr;
    u64 tok = g_poolToken_w2fb3;
    *reinterpret_cast<u64*>(buf + size + 8) = 0x50;
    self->m_token = tok;
}
