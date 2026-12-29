// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Network display aspect-ratio scale helper.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct AspectObj_w2fnp {
    u8 pad00[0x18];
    void* m_pSub;
};

// @decomp va=0x1402fc4f0 size=82 status=cleaned symbol=sub_1402fc4f0
extern "C" DECOMP_NOINLINE float sub_1402fc4f0(AspectObj_w2fnp* self) {
    void* sub = *reinterpret_cast<void**>(static_cast<u8*>(self->m_pSub) + 0x18);
    void** vtbl = *reinterpret_cast<void***>(sub);
    u64 packed = reinterpret_cast<u64>(vtbl[0x48 / 8]);
    float w = *reinterpret_cast<float*>(&packed);
    float h = *(reinterpret_cast<float*>(&packed) + 1);
    float h9 = h / 9.0f;
    float w16 = w * 0.0625f;
    if (w16 > h9) {
        return 1920.0f / (h9 * 16.0f);
    }
    return 1920.0f / w;
}
