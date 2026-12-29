// @decomp-ltcg
#include "tier0/platform.h"

namespace TextMessage
{
struct Filter;
struct Writer
{
    byte* data;
    int bytes, bits, cursor;
    bool overflow;
};
struct Engine;
struct Methods
{
    void* slots[0xe8 / 8];
    void (*EndMessage)(Engine*);
};
struct Engine { Methods* methods; };
extern Engine* engine_14D4EC388;
extern Writer* active_14D4ECAF0;
extern void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern void Error_140464C60(const char*, ...);
extern void WriteByte_1401F9620(Writer*, unsigned, int);
static DECOMP_NOINLINE void WriteSigned_14046D090(Writer* writer, int value, int bits, int = 0, int = 0)
{
    bool negative = value < 0;
    WriteByte_1401F9620(writer, unsigned(value) & 0x7fffffff, bits - 1);
    int pos = writer->cursor;
    if (pos + 1 > writer->bits)
        writer->overflow = true;
    else if (!writer->overflow)
    {
        byte& dest = writer->data[pos >> 3];
        unsigned mask = 1u << (pos & 7);
        if (negative)
            dest |= mask;
        else
            dest &= ~mask;
        ++writer->cursor;
    }
}
extern "C" __declspec(dllexport) void KeepClientPrintWriteSigned(Writer* writer, int value, int bits)
{
    WriteSigned_14046D090(writer, value, bits);
}
extern bool WriteString_14046DE30(Writer*, const char*);

static FORCEINLINE void Check(Writer*& writer, const char* message)
{
    if (!writer)
    {
        Error_140464C60(message);
        writer = active_14D4ECAF0;
    }
}

static FORCEINLINE void WriteEmptyString(Writer*& writer)
{
    Check(writer, "WriteString called with no active message\n");
    const char* p = "";
    do
    {
        WriteSigned_14046D090(writer, *p, 8);
        ++p;
    } while (p[-1] != 0);
}
}
using namespace TextMessage;

// @decomp va=0x140e38850 symbol=ClientPrint_140E38850 status=cleaned name=ClientPrint subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClientPrint_140E38850(Filter* filter, int destination, const char* message)
{
    BeginMessage_140D5FBF0(filter, "TextMsg", 0);
    Writer* writer = active_14D4ECAF0;
    Check(writer, "WRITE_BYTE called with no active message\n");
    WriteByte_1401F9620(writer, destination, 8);
    Check(writer, "WriteString called with no active message\n");
    WriteString_14046DE30(writer, message);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    engine_14D4EC388->methods->EndMessage(engine_14D4EC388);
    active_14D4ECAF0 = nullptr;
}
