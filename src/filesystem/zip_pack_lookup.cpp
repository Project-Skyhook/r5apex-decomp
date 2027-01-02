#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>
namespace {
struct ZipDirEntry
{
    u32 offset; // +0x00
    u32 size;   // +0x04
    u32 hash;   // +0x08
    u32 pad_0c;
    u32 pad_10;
};
static_assert(sizeof(ZipDirEntry) == 0x14, "ZipDirEntry size");

struct ZipPackFile
{
    u8           pad_00[0x40];
    s64          baseOffset; // +0x40
    u8           pad_48[0x98];
    ZipDirEntry* entries;    // +0xe0
    u8           pad_e8[0x10];
    s32          entryCount; // +0xf8
};

}
extern "C" {
char* __cdecl   CopyText_1411BD6D0(char* dst, const char* src, size_t n);
char* __cdecl   NormalizeCase_1411C1878(char* s);
bool __fastcall V_RemoveDotSlashes_14047D2E0(char* path, char sep);
s32  __cdecl    ToLower_1411BC5AC(s32 ch);
}
// @decomp va=0x140380e30 symbol=ZipPack_Lookup_140380E30 status=cleaned name=CZipPackFile::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ZipPack_Lookup_140380E30(ZipPackFile* self, const char* name, s32* outIdx, s64& inOutOffset, s64* outSize)
{
    char path[0x200];
    CopyText_1411BD6D0(path, name, sizeof(path));
    path[sizeof(path) - 1] = '\0';
    NormalizeCase_1411C1878(path);

    for (char* p = path; *p != '\0'; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }

    if (!V_RemoveDotSlashes_14047D2E0(path, '\\'))
        return false;

    u32 hash = 0xaaaaaaaa;
    for (const char* p = path; *p != '\0'; ++p)
        hash = hash * 33 + static_cast<u8>(ToLower_1411BC5AC(*p));

    bool found;
    s32 lo = 0;
    s32 hi = self->entryCount - 1;
    while (lo <= hi)
    {
        s32 mid = (lo + hi) >> 1;
        u32 curHash = self->entries[mid].hash;
        if (hash > curHash)
        {
            lo = mid + 1;
        }
        else if (hash < curHash)
        {
            hi = mid - 1;
        }
        else
        {
            if (mid == -1)
                break;
            self = PointerOps::ThroughCarry(self);
            inOutOffset = self->entries[mid].offset;

            *outSize = static_cast<volatile u32&>(self->entries[mid].size);
            *outIdx = mid;
            found = true;
            goto done;
        }
    }

    found = false;
done:
    // The caller supplies an initialized relative offset even on a miss.
    inOutOffset = static_cast<s64>(static_cast<u64>(inOutOffset) + static_cast<u64>(self->baseOffset));
    return found;
}
