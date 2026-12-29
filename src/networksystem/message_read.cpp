// Source Engine networksystem: CLC_LoadingProgress and CLC_GamepadMsg bitstream deserialization.
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[23];
    u32 word;
    int available;
    const u32* next;
    const u32* end;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

struct LoadingProgress { byte pad[32]; int progress; };
struct GamepadMsg { byte pad[32]; u64 value; };

// @decomp va=0x140352320 symbol=CLC_LoadingProgress_Read status=cleaned name=CLC_LoadingProgress::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_LoadingProgress_Read(LoadingProgress* msg, MessageReader* reader)
{
    msg->progress = byte(reader->Read(8));
    return !reader->overflow;
}

// @decomp va=0x140353c30 symbol=CLC_GamepadMsg_Read status=cleaned name=CLC_GamepadMsg::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_GamepadMsg_Read(GamepadMsg* msg, MessageReader* reader)
{
    msg->value = byte(reader->Read(8));
    return !reader->overflow;
}
