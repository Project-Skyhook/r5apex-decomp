// @decomp-ltcg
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
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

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

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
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


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

}

struct ClientState
{
    byte pad[40];
    MessageReader reader;
};
struct Status
{
    int index;
    char name[64];
    char fields[6][64];
};
struct Option { byte pad[108]; int value; };
extern "C" {
extern Status g_Status_14B37C530;
extern const char* g_StatusNames_1412FF5B0[256];
extern Option* g_Preload_141736478;
extern int g_State_14180A128, g_Ready_14180A380;
void Copy_1401F9C10(char*, const char*, size_t);
const char* Party_GetTargetMap_140245D50();
int Format_14047CBE0(char*, size_t, const char*, ...);
void Preload_140341700(const char*, const char*, bool);
void Update_140332360(Status*);
}

// @decomp va=0x140245f40 symbol=ClientState_UpdateStatusFromBuffer status=cleaned name=ClientState_UpdateStatusFromBuffer subsys=network
extern "C" DECOMP_NOINLINE void ClientState_UpdateStatusFromBuffer(ClientState* client)
{
    MessageReader& reader = client->reader;
    int index = byte(reader.Read(8));
    g_Status_14B37C530.index = index;
    Copy_1401F9C10(g_Status_14B37C530.name, g_StatusNames_1412FF5B0[index], 64);
    for (int i = 0; unsigned(i) < 6u; ++i)
        BitRead_ReadString(&reader, g_Status_14B37C530.fields[i], 64, false, nullptr);
    if (g_Preload_141736478->value &&
        (g_State_14180A128 < 2 || (g_State_14180A128 == 8 && g_Ready_14180A380 == 1)))
    {
        const char* name = Party_GetTargetMap_140245D50();
        if (*name)
        {
            char path[260];
            Format_14047CBE0(path, sizeof(path), "vpk/client_%s.bsp", name);
            Preload_140341700(path, name, true);
        }
    }
    Update_140332360(&g_Status_14B37C530);
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadStatusString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
