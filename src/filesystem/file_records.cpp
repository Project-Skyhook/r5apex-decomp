// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <utility>

namespace
{
#pragma pack(push, 4)
struct FileRecord
{
    u64 a, b;
    u8 flags;
    u8 reserved[3];
    u64 data;
    u32 size;
    char paths[6][256];

    FORCEINLINE void Reset() volatile
    {
        a = 0;
        b = 0;
        data = 0;
        size = 0;
        paths[1][0] = 0;
        paths[2][0] = 0;
        paths[0][0] = 0;
        flags = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(FileRecord) == 0x620, "File record stride");

template<size_t... I>
static FORCEINLINE void ResetBatch(volatile FileRecord* records, std::index_sequence<I...>)
{
    int reset[] = { (records[I].Reset(), 0)... };
    (void)reset;
}
}

extern "C" FileRecord g_fileRecords_163597680[32];

// @decomp va=0x140362100 symbol=FileRecords_Reset_140362100 status=matched name=sub_140362100 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileRecords_Reset_140362100()
{
    const auto base = reinterpret_cast<s64>(&g_fileRecords_163597680[1].data);
    // The loop cursor points at the second record's data field in each batch.
    auto current = base;
    do
    {
        ResetBatch(reinterpret_cast<FileRecord*>(current - 0x634), std::make_index_sequence<16>{});
        current += 16 * sizeof(FileRecord);
    } while (current < base + 32 * int(sizeof(FileRecord)));
}
