#include "tier1/utlbuffer_read.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
using UtlBufferRead::Buffer;
using UtlBufferRead::ParseSigned_1411ADE3C;
extern "C" u32 ParseUnsigned_1411ADE6C(const char*, char**, int);

template<class R, R (*Parse)(const char*, char**, int)>
static FORCEINLINE R ReadHeaderNumber(Buffer* b, char*& end)
{
    static_assert(sizeof(R) == 4, "Network header fields are 32-bit");
    if (!(b->flags & 1))
    {
        if (!UtlBufferRead::CanRead(b, 4))
            return 0;
        R result;
        memcpy(&result, b->data + (b->get - b->offset), sizeof(result));
        b->get += 4;
        return result;
    }
    R result;
    UtlBufferRead::ReadNumber<R, R, Parse>(b, &result, end);
    return result;
}

struct Globals { byte pad[0x58]; const char* map; int version; };
struct Network { byte pad[0xb24]; int version; unsigned checksum, mapCRC; bool initialized; };
struct MapInfo
{
    struct Methods { void* reserved[2]; void (*lookup)(MapInfo*, const char*, unsigned*); }* methods;
};
}
extern "C" Globals* g_Globals_14D4EC368;
extern "C" MapInfo* g_MapInfo_14D4EC388;
extern "C" void UpdateMapCRC_140F1DD00(unsigned*);

// @decomp va=0x140f1e0e0 symbol=ReadNetworkHeader_140F1E0E0 status=cleaned name=ReadNetworkHeader subsys=ai_and_nav
extern "C" int ReadNetworkHeader_140F1E0E0(Network* self, Buffer* b, char* end)
{
    self = PointerOps::ThroughSimd(self);
    const u8 error = b->error;
    b->get = 0;
    if (b->limit < 0)
        b->error = error | 2;
    else
    {
        b->error = error & ~2;
        if (b->offset > 0 || b->offset + b->capacity <= 0)
            b->overflow(b, -1);
    }
    char* mapVersionEnd;
    char* checksumEnd;
    int version = ReadHeaderNumber<s32, ParseSigned_1411ADE3C>(b, end);
    int mapVersion = ReadHeaderNumber<s32, ParseSigned_1411ADE3C>(b, mapVersionEnd);
    unsigned checksum = ReadHeaderNumber<u32, ParseUnsigned_1411ADE6C>(b, checksumEnd);
    self->version = version;
    self->checksum = checksum;
    if (!self->initialized)
    {
        const char* map = g_Globals_14D4EC368->map;
        unsigned* crc = &self->mapCRC;
        const char* name = PointerOps::ThroughCarry(map ? map : "");
        auto* maps = g_MapInfo_14D4EC388;
        maps->methods->lookup(maps, name, crc);
        UpdateMapCRC_140F1DD00(&self->mapCRC);
        self->initialized = true;
    }
    if (version < 57) return 1;
    if (mapVersion != g_Globals_14D4EC368->version) return 3;
    return 0;
}
