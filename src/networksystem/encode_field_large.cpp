// Source Engine networksystem: EncodeNetField implementation.
#include "tier0/platform.h"

struct NetField
{
    int type;
};

struct NetWriter
{
    u32* words;
    int capacity;
    u32 position;
};

struct EncodeStats
{
    int isZero;
    int bits;
};

using EncodeField = void(void*, const void*, NetField*, NetWriter*, int, EncodeStats*);
extern "C" EncodeField Encode_140338B30;
extern "C" EncodeField Encode_140338E10;
extern "C" EncodeField Encode_140338EF0;
extern "C" EncodeField Encode_140338E80;
extern "C" EncodeField Encode_140339320;
extern "C" EncodeField Encode_1403391D0;
extern "C" EncodeField Encode_140339120;
extern "C" EncodeField Encode_140338B50;
extern "C" EncodeField EncodeType8_140338B30;
extern "C" EncodeField Encode_140338E40;

// @decomp va=0x1403393c0 symbol=EncodeNetField_1403393C0 status=cleaned name=EncodeNetField subsys=network
extern "C" DECOMP_NOINLINE void EncodeNetField_1403393C0(void* context, const void* data, NetField* field, NetWriter* writer, int index, EncodeStats* stats)
{
    EncodeField* encoders[] = {
        Encode_140338B30,
        Encode_140338E10,
        Encode_140338EF0,
        Encode_140338E80,
        Encode_140339320,
        Encode_1403391D0,
        Encode_140339120,
        Encode_140338B50,
        EncodeType8_140338B30,
        Encode_140338E40,
        nullptr
    };
    int start = writer->position;
    encoders[field->type](context, data, field, writer, index, stats);
    stats->bits = writer->position - start;
}

// @decomp va=0x140338b30 symbol=Encode_140338B30 status=cleaned name=EncodeWord subsys=network
extern "C" DECOMP_NOINLINE void Encode_140338B30(void*, const void* data, NetField*, NetWriter* writer, int, EncodeStats* stats)
{
    const u32* value = static_cast<const u32*>(data);
    writer->words[writer->position] = *value;
    ++writer->position;
    stats->isZero = *value == 0;
}

// @decomp va=0x140338b50 symbol=Encode_140338B50 status=cleaned name=EncodeDoubleWord subsys=network
extern "C" DECOMP_NOINLINE void Encode_140338B50(void*, const void* data, NetField*, NetWriter* writer, int, EncodeStats* stats)
{
    const u64* value = static_cast<const u64*>(data);
    u64 bits = *value;
    writer->words[writer->position] = u32(bits);
    writer->words[writer->position + 1] = u32(bits >> 32);
    writer->position += 2;
    stats->isZero = *value == 0;
}
