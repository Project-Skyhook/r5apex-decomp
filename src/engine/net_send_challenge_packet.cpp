// @decomp-ltcg
// @decomp-flags /GA
#include "tier0/platform.h"

namespace
{

struct BitWriter
{
    u32* data;
    s32 bytes;
    s32 bits;
    s32 position;
    bool overflow;

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
        {
            overflow = true;
            return;
        }
        if (!overflow)
        {
            u8* dst = reinterpret_cast<u8*>(data) + (static_cast<s64>(position) >> 3);
            if (bit)
                *dst |= static_cast<u8>(1u << (position & 7));
            else
                *dst &= static_cast<u8>(~(1u << (position & 7)));
            ++position;
        }
    }
};

extern "C"
{
    extern u32 g_WriteMasks_14D40D6A0[32][33];

    void NetAdr_SetFromString_140264090(void* adr, const char* str, bool useDNS);
    void NetAdr_Clear_140264300(void* adr);
    void SendRaw(void* chan, s32 sock, void* adr, const void* data, s32 length, bool compress, bool encrypt);
}

static DECOMP_NOINLINE void SendPacket_140266CE0(void* chan, s32 sock, void* adr, const void* data, s32 length, void*, bool compress, s32, bool encrypt)
{
    SendRaw(chan, sock, adr, data, length, compress, encrypt);
}

__declspec(dllexport) void SendQueryPacket(void* chan, s32 sock, void* adr, const void* data, s32 length, bool compress, bool encrypt)
{
    SendPacket_140266CE0(chan, sock, adr, data, length, nullptr, compress, 0, encrypt);
}

static FORCEINLINE void WriteUBits(BitWriter* w, u32 val, s32 numBits)
{
    if (w->position + numBits > w->bits)
    {
        w->position = w->bits;
        w->overflow = true;
        return;
    }
    u32 word = w->position >> 5;
    u32 offset = w->position & 31;
    u32* dst = &w->data[word];
    u32 mask = g_WriteMasks_14D40D6A0[offset][numBits];
    *dst = (*dst & mask) | (val << offset);
    s32 avail = 32 - offset;
    if (avail < numBits)
    {
        ++word;
        u32* next = &w->data[word];
        *next &= g_WriteMasks_14D40D6A0[0][numBits - avail];
        *next |= val >> avail;
    }
    w->position += numBits;
}

static FORCEINLINE void WriteSigned(BitWriter* w, s32 val, s32 numBits)
{
    if (val < 0)
    {
        WriteUBits(w, static_cast<u32>(val) + 0x80000000u, numBits - 1);
        w->WriteBit(true);
    }
    else
    {
        WriteUBits(w, static_cast<u32>(val), numBits - 1);
        w->WriteBit(false);
    }
}

} // namespace

// @decomp va=0x14028adf0 symbol=SendChallengePacket_14028ADF0 status=cleaned name=SendChallengePacket_14028ADF0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendChallengePacket_14028ADF0(void* unused, void* adr, const char* targetAddr)
{
    (void)unused;
    u32 buf[0x12c];
    BitWriter w;
    w.data = buf;
    w.bytes = 0x4b0;
    w.bits = 0x2580;
    w.position = 0;
    w.overflow = false;

    WriteUBits(&w, 0x7fffffffu, 31);
    w.WriteBit(true);
    WriteUBits(&w, 0x4du, 8);
    WriteUBits(&w, 0x06u, 8);

    const char* s = "";
    for (;;)
    {
        WriteSigned(&w, *s, 8);
        ++s;
        if (!s[-1])
            break;
    }

    while (((w.bits - w.position) & ~7) > 32)
    {
        WriteSigned(&w, 0, 32);
    }

    if (targetAddr && *targetAddr)
        NetAdr_SetFromString_140264090(adr, targetAddr, true);
    else
        NetAdr_Clear_140264300(adr);

    SendPacket_140266CE0(nullptr, 0, adr, buf, (w.position + 7) >> 3, nullptr, false, 0, targetAddr != nullptr);
}
