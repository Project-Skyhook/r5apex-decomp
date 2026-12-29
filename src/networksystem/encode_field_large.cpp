// Source Engine networksystem: EncodeNetField implementation.
#include "tier0/platform.h"

struct NetField
{
    int type;
};

struct NetWriter
{
    byte pad[12];
    int position;
};

struct EncodeStats
{
    int field;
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
