// HUD container array element destructor cleanup.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int64_t s64;

namespace AgW5dHudBatch {

extern "C" void Dtor_8ad630_hb(void* p);

struct Elem4_hb {
    u32 v;
    ~Elem4_hb() { Dtor_8ad630_hb(this); }
};

struct Elem68_hb {
    u8 pad00[0x30];
    Elem4_hb m_items[14];
}; // size 0x68

struct Array68_hb {
    Elem68_hb* m_pData;    // +0x00
    u8 pad08[0x698];
    s64 m_nCount;          // +0x6A0
};

} // namespace AgW5dHudBatch

using namespace AgW5dHudBatch;

// @decomp va=0x1409b0d10 size=149 status=cleaned symbol=Array68_Clear_hb
extern "C" DECOMP_NOINLINE void Array68_Clear_hb(Array68_hb* self) {
    for (s64 i = self->m_nCount - 1; i >= 0; --i) {
        self->m_pData[i].~Elem68_hb();
    }
    self->m_nCount = 0;
}
