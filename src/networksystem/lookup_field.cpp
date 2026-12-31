#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
// Network hash-table field lookup.
#include "tier0/platform.h"

namespace NetworkFieldLookup
{
struct BucketDesc
{
    u16 base;     // +0x00
    u16 size;     // +0x02
    u8 mul;       // +0x04
    u8 add;       // +0x05
    u16 pad06[2]; // +0x06
    u16 stride;   // +0x0a
    u8 pad0c[6];  // +0x0c
}; // size 0x12

struct FieldEntry
{
    u8 type;      // +0x00
    u8 group;     // +0x01
    u16 offset;   // +0x02
    u16 pad04;
    u16 hashTag;  // +0x06
}; // size 0x08

struct Schema
{
    u8 pad00[0x30];
    BucketDesc* buckets;   // +0x30
    FieldEntry* fields;    // +0x38
    u8 pad40[0x0e];
    u16 maxIndex;          // +0x4e
};

struct Block
{
    Schema* schema;        // +0x00
};

struct Handle
{
    Block* block;          // +0x00
    u32 baseOffset;        // +0x08
    u16 bucketIdx;         // +0x0c
    u16 itemIdx;           // +0x0e
};

// @decomp va=0x140301840 size=288 status=cleaned symbol=Net_LookupField_140301840 subsys=network
extern "C" DECOMP_NOINLINE u8* Net_LookupField_140301840(Handle* hInput, const char* nameInput, u8 group, u8 type)
{
    Handle* h = PointerOps::ThroughCarry(hInput);
    const char* name = PointerOps::ThroughCarry(nameInput);
    Block* block = h->block;
    Schema* schema = PointerOps::ThroughCarry(block->schema);
    if (h->itemIdx < schema->maxIndex)
    {
        BucketDesc* b = &schema->buckets[h->bucketIdx];
        if (b->size != 0)
        {
            u32 hash = group;
            for (const char* p = name; *p != '\0'; ++p)
            {
                hash = (static_cast<u32>(*p) + (IndexOps::ThroughSimd(b->mul) * hash + b->add)) ^ (hash >> 20);
            }

            u32 idx = b->base + (hash & (b->size - 1));
            FieldEntry* f = PointerOps::ThroughCarry(schema->fields + idx);
            if (f->hashTag == static_cast<u16>(hash >> 4) &&
                (type == f->type || (type == 1 && f->type == 0xc)) &&
                f->group == group)
            {
                return reinterpret_cast<u8*>(block) + static_cast<s64>(b->stride * h->itemIdx) + f->offset + h->baseOffset + 0x60;
            }
        }
    }
    return nullptr;
}
} // namespace NetworkFieldLookup
