// Source Engine filesystem: in-place Huffman code-length calculation (Moffat-Katajainen).
#include "tier0/platform.h"

// @decomp va=0x1403692e0 symbol=CalcHuffmanLengths_1403692E0 status=cleaned name=sub_1403692e0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CalcHuffmanLengths_1403692E0(s32* A, s32 n)
{
    if (n == 1)
    {
        A[0] = 0;
        return;
    }
    A[0] += A[1];
    s32 root = 0;
    s32 leaf = 2;
    for (s32 next = 1; next < n - 1; ++next)
    {
        if (leaf >= n || A[root] < A[leaf])
        {
            A[next] = A[root];
            A[root++] = next;
        }
        else
        {
            A[next] = A[leaf++];
        }
        if (leaf >= n || (root < next && A[root] < A[leaf]))
        {
            A[next] += A[root];
            A[root++] = next;
        }
        else
        {
            A[next] += A[leaf++];
        }
    }
    A[n - 2] = 0;
    for (s32 next = n - 3; next >= 0; --next)
        A[next] = A[A[next]] + 1;
    s32 avbl = 1;
    s32 used = 0;
    s32 dpth = 0;
    root = n - 2;
    s32 next = n - 1;
    while (avbl > 0)
    {
        while (root >= 0 && A[root] == dpth)
        {
            ++used;
            --root;
        }
        while (avbl > used)
        {
            A[next--] = dpth;
            --avbl;
        }
        avbl = 2 * used;
        ++dpth;
        used = 0;
    }
}

// @decomp va=0x14037b300 symbol=BuildCanonicalCodes_14037B300 status=cleaned name=sub_14037b300 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool BuildCanonicalCodes_14037B300(u32 count, const u8* lengths, u16* outCodes)
{
    u32 blCount[17] = {};
    for (u32 i = 0; i < count; ++i)
        ++blCount[lengths[i]];

    u32 nextCode[17];
    nextCode[0] = 0;
    nextCode[1] = 0;
    u32 code = 0;
    for (u32 bits = 2; bits <= 16; ++bits)
    {
        code = (code + blCount[bits - 1]) << 1;
        nextCode[bits] = code;
    }

    if (((blCount[16] + nextCode[16]) << 1) != 0x20000u)
    {
        u32 total = 0;
        for (u32 bits = 1; bits <= 16; ++bits)
        {
            total += blCount[bits];
            if (total > 1u)
                return false;
        }
    }

    for (u32 i = 0; i < count; ++i)
    {
        u32 l = lengths[i];
        outCodes[i] = static_cast<u16>(nextCode[l]++);
    }
    return true;
}
