// Source Engine: combat event message reader.

#include "tier0/platform.h"
#include "tier0/index_bits.h"

namespace CombatEventRead
{

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    u8 reserved[7];
    s64 bitCount;
    s32 byteCount;
    s32 reserved2;
    u32 word;
    s32 available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate)
                overflow = true;
        }
        else if (next > end)
        {
            if (!overflow)
                overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
        }
    }

    FORCEINLINE u32 ReadUBitLong(s32 bits)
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

    FORCEINLINE u32 ReadOneBit()
    {
        u32 bit = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
        {
            word >>= 1;
        }
        return bit;
    }

    FORCEINLINE s8 ReadChar()
    {
        return static_cast<s8>(ReadUBitLong(8));
    }

    FORCEINLINE u32 ReadLong()
    {
        return ReadUBitLong(32);
    }

    FORCEINLINE float ReadFloat()
    {
        union { u32 u; float f; } v;
        v.u = ReadUBitLong(32);
        return v.f;
    }
};

struct Entity
{
    u8 pad00[0x08];
    s32 m_hHandle; // +0x08
};

struct CombatEventRecord
{
    s32 m_nEventType;      // +0x00
    s32 m_hEntity;         // +0x04
    float m_flVals[11];    // +0x08..+0x33
    u32 m_u34;             // +0x34
    u32 m_u38;             // +0x38
    u32 m_u3c;             // +0x3c
    u8 m_b40;              // +0x40
    u8 m_b41;              // +0x41
    u8 m_pad42[2];         // +0x42..+0x43
    u32 m_u44;             // +0x44
};
static_assert(sizeof(CombatEventRecord) == 0x48, "CombatEventRecord size");

extern "C"
{
extern Entity* LookupEntity_1408AFAD0(u32);
extern u32 g_EventWriteIdx_14D4E6D1C;
extern u32 g_EventReadIdx_14D4E6D28;
extern CombatEventRecord g_EventRing_142344D40[32];
extern void StoreEvent_140A4B660(CombatEventRecord*, const CombatEventRecord*);
}

} // namespace CombatEventRead

using namespace CombatEventRead;

// @decomp va=0x140a4a410 symbol=ReadCombatEvent_140A4A410 status=cleaned name=sub_140a4a410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadCombatEvent_140A4A410(MessageReader* reader)
{
    CombatEventRecord rec;
    rec.m_hEntity = -1;

    Entity* ent = LookupEntity_1408AFAD0(reader->ReadLong());
    rec.m_hEntity = ent ? ent->m_hHandle : -1;

    rec.m_flVals[0] = reader->ReadFloat();
    rec.m_flVals[1] = reader->ReadFloat();
    rec.m_flVals[2] = reader->ReadFloat();
    rec.m_flVals[3] = reader->ReadFloat();
    rec.m_flVals[4] = reader->ReadFloat();
    rec.m_flVals[5] = reader->ReadFloat();
    rec.m_flVals[6] = reader->ReadFloat();
    rec.m_flVals[7] = reader->ReadFloat();
    rec.m_flVals[8] = reader->ReadFloat();
    rec.m_flVals[9] = reader->ReadFloat();
    rec.m_flVals[10] = reader->ReadFloat();

    rec.m_u34 = reader->ReadLong();
    rec.m_u38 = reader->ReadLong();
    rec.m_u3c = reader->ReadLong();
    rec.m_nEventType = reader->ReadChar();
    rec.m_b40 = static_cast<u8>(reader->ReadOneBit());
    rec.m_b41 = static_cast<u8>(reader->ReadOneBit());
    rec.m_u44 = reader->ReadLong();

    if (IndexOps::ThroughCarry(g_EventWriteIdx_14D4E6D1C) < g_EventReadIdx_14D4E6D28 + 32)
    {
        u64 idx = g_EventWriteIdx_14D4E6D1C & 31;
        ++g_EventWriteIdx_14D4E6D1C;
        StoreEvent_140A4B660(&g_EventRing_142344D40[idx], &rec);
    }
}
