// @decomp-ltcg
#include "tier1/strtools_numeric.h"

static DECOMP_NOINLINE u64 ReadU64_14047C4B0(const char* text)
{
    return StringTools::ParseUnsigned64(text);
}

namespace
{
struct Record
{
    u32 value;
    u8 flag;
    byte pad[3];
    byte data[0x188];
    byte tail[0x10];
};
extern "C" Record g_SubRecords_14184CFE8[];
extern "C" byte g_Context_14D4E7368[];
extern "C" int GetRecordIndex_14031C730(void*, u64, void*);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

// @decomp va=0x14078d260 symbol=ClearSubRecord_14078D260 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearSubRecord_14078D260(void* self, const char* text)
{
    const u64 handle = ReadU64_14047C4B0(text);
    if (!handle)
        return;
    const int index = GetRecordIndex_14031C730(self, handle, g_Context_14D4E7368);
    Record& record = g_SubRecords_14184CFE8[index];
    Clear_14119FFD0(record.data, 0, sizeof(record.data));
    record.value = 0;
    record.flag = 0;
}
