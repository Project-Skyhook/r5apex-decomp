// @decomp-ltcg
// Reads and dispatches incoming bit-stream network messages until exhausted or overflowed.
#include <intrin.h>
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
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
        if (!start)
            return 0;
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

extern "C"
{
static DECOMP_NOINLINE bool BitRead_ReadString(BitReaderEC3* reader, char* output, int capacity, bool, int* length)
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

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool ReadNetString(BitReaderEC3* reader, char* output, int capacity, int* length)
{
    return BitRead_ReadString(reader, output, capacity, false, length);
}

namespace
{
struct Handler
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Closing(const char*, bool) = 0;
    virtual void Crashed(const char*) = 0;
};
struct Channel
{
    bool processing, shouldDelete, stopped;
    byte pad[0x39];
    bool failed;
    byte reserved[0x133];
    Handler* handler;
};
struct Message
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual bool Process() = 0;
    virtual bool Read(BitReaderEC3*) = 0;
};
extern "C" bool ReadIndex_140350FB0_Read(int*, BitReaderEC3*);
extern "C" Message* IdLookup_FindById(Channel*, int);
extern "C" void CNetChan_Dtor(Channel*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE bool ProcessControl(Channel* self, int type, BitReaderEC3* reader)
{
    switch (type)
    {
    case 0:
        return true;
    case 1:
        char reason[1024];
        BitRead_ReadString(reader, reason, sizeof(reason), false, nullptr);
        self->handler->Closing(reason, true);
        return false;
    default:
        return false;
    }
}
}

// @decomp va=0x1402623a0 symbol=ProcessMessages_1402623A0 status=cleaned name=CNetChan::ProcessMessages subsys=engine_core
extern "C" bool ProcessMessages_1402623A0(Channel* self, BitReaderEC3* reader)
{
    self->stopped = false;
    while (reader->bitCount - reader->Position() >= 7)
    {
        int type = 0;
        if (!ReadIndex_140350FB0_Read(&type, reader) && reader->overflow)
        {
            self->handler->Crashed("Buffer overflow in net message");
            return false;
        }
        if (type <= 1)
        {
            self->processing = true;
            bool ok = ProcessControl(self, type, reader);
            self->processing = false;
            if (!ok)
            {
                if (self->shouldDelete)
                    goto destroy;
                return false;
            }
            continue;
        }
        Message* message = IdLookup_FindById(self, type);
        if (!message || !message->Read(reader))
            return false;
        self->processing = true;
        bool ok = message->Process();
        self->processing = false;
        if (self->shouldDelete)
            goto destroy;
        if (self->stopped || !ok || self->failed)
            return false;
    }
    return true;

destroy:
    CNetChan_Dtor(self);
    Delete_14117FCF0(self, 0x1ac8);
    return false;
}
