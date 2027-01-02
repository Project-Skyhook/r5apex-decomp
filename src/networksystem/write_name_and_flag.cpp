#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizerCFG-
// Write a name and a single flag bit, propagating overflow.

namespace {
struct BitBuf {
    u8* m_data;     // 0x00
    u32 m_nBytes;   // 0x08
    s32 m_nBits;    // 0x0c
    s32 m_iCurBit;  // 0x10
    bool m_bOverflow; // 0x14
};

struct NamedFlag {
    u8 pad00[0x20];
    char m_name[0x100]; // 0x20
    u8 m_bit;         // 0x120
};

extern "C" bool WriteString_14046DE30(BitBuf*, const char*);

}

// @decomp va=0x140357f90 size=136 status=cleaned symbol=WriteNameAndFlag_140357F90
extern "C" DECOMP_NOINLINE bool WriteNameAndFlag_140357F90(NamedFlag* self, BitBuf* buf) {
    if (!WriteString_14046DE30(buf, self->m_name))
        return false;
    s32 cur = buf->m_iCurBit;
    u8 bit = self->m_bit;
    if (cur + 1 > buf->m_nBits) {
        buf->m_bOverflow = true;
    }
    if (!buf->m_bOverflow) {
        u8* data = PointerOps::ThroughSimd(buf->m_data);
        u8* p = data + (static_cast<s64>(cur) >> 3);
        if (bit)
            *p |= static_cast<u8>(1u << (cur & 7));
        else
            *p &= static_cast<u8>(~(1u << (cur & 7)));
        ++buf->m_iCurBit;
    }
    return !buf->m_bOverflow;
}
