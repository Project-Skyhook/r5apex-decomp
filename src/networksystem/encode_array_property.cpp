// @decomp-flags /favor:AMD64
#include "tier0/platform.h"

namespace NetArrayEncode
{
struct PropDesc
{
    int m_nIndex;              // 0x00
    u8 pad04[0x44];
    int m_nElemSize;           // 0x48
    u8 pad4C[0x14];
    void (*m_pfnDecode)(PropDesc*, const void*, const void*, void*, int, int); // 0x60
    u8 pad68[0x10];
    u32 m_nOffset;             // 0x78
};

struct ArrayPropDesc
{
    u8 pad00[0x18];
    PropDesc* m_pElemProp;     // 0x18
    int (*m_pfnGetCount)(const void*, int); // 0x20
    int m_nMaxElements;        // 0x28
    int m_nStride;             // 0x2C
};

struct BitWriter
{
    u32* m_pData;
    u32 m_nPad;
    u32 m_nCount;
};

extern "C"
{
void* Copy_14119E100(void*, const void*, size_t);
void EncodeNetField_1403393C0(const void*, const void*, PropDesc*, BitWriter*, int, int*);
}
} // namespace NetArrayEncode

using namespace NetArrayEncode;

// @decomp va=0x1403391d0 symbol=EncodeArrayProp_1403391D0 status=cleaned name=EncodeArrayProp subsys=network
extern "C" DECOMP_NOINLINE void EncodeArrayProp_1403391D0(
    const u8* base, const void* unused, const ArrayPropDesc* prop, BitWriter* writer, int entIdx, int* isZero)
{
    (void)unused;
    PropDesc* elem = prop->m_pElemProp;
    int count;
    if (prop->m_pfnGetCount)
    {
        int c = prop->m_pfnGetCount(base, entIdx);
        count = (c < prop->m_nMaxElements) ? c : prop->m_nMaxElements;
    }
    else
    {
        count = prop->m_nMaxElements;
    }

    int i = 0;

    int stride = prop->m_nStride;
    writer->m_pData[writer->m_nCount++] = static_cast<u32>(count);

    u32 shifted = static_cast<u32>(prop->m_nMaxElements) >> 1;
    int bits = 0;
    while (shifted)
    {
        ++bits;
        shifted >>= 1;
    }
    writer->m_pData[writer->m_nCount++] = static_cast<u32>(bits + 1);
    writer->m_pData[writer->m_nCount++] = static_cast<u32>(elem->m_nIndex);
    *isZero = (count == 0);

    const u8* cur = base + (elem->m_nOffset & 0xFFFFFu);
    for (; i < count; ++i)
    {
        u8 temp[32];
        if (elem->m_pfnDecode)
            elem->m_pfnDecode(elem, base, cur, temp, i, entIdx);
        else
            Copy_14119E100(temp, cur, elem->m_nElemSize);

        int elemZero;
        EncodeNetField_1403393C0(base, temp, elem, writer, entIdx, &elemZero);
        cur += stride;
    }
}
