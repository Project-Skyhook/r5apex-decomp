// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zqec_cpu63.cpp ---
namespace src_m0 {
namespace
{
struct CPU
{
    int size;
    byte flags, logical, physical;
    u64 speed;
    const char* name;
};
struct State
{
    byte pad[0x20];
    int mode;
    byte reserved[0x24];
    unsigned flags;
};
extern "C"
{
extern bool g_Priority_14B37CA20;
CPU* Info_140463890();
State* State_1404669C0();
void Copy_1411BD6D0(char*, const char*, size_t);
char* Cat_1411C1A80(char*, const char*, size_t);
int Format_14047CBE0(char*, size_t, const char*, ...);
extern void* (*Process_1412968E0)();
extern void* (*Thread_141296820)();
extern int (*SetClass_1412965D0)(void*, unsigned);
extern int (*SetPriority_141296578)(void*, int);
}
static FORCEINLINE void Append(char* out, const char* text)
{
    size_t size = strlen(out);
    size_t count = strlen(text);
    if (size + count >= 256)
    {
        count = 255 - size;
        if (!count) return;
    }
    Cat_1411C1A80(out, text, count)[255] = 0;
}
static FORCEINLINE void AppendFeature(char* out, const char* text)
{
    size_t size = strlen(out);
    size_t count = strlen(text);
    if (size + count >= 256)
        count = 255 - size;
    if (count)
        Cat_1411C1A80(out, text, count)[255] = 0;
}
}

// @decomp va=0x1402359a0 symbol=SetupCPU_1402359A0 status=cleaned name=sub_1402359a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetupCPU_1402359A0()
{
    CPU* info = Info_140463890();
    char description[256];
    Copy_1411BD6D0(description, info->name, 256);
    description[255] = 0;
    Append(description, " ");
    if (info->flags & 8)
        Append(description, "SSE ");
    if (info->flags & 16)
        Append(description, "SSE2 ");
    if (info->flags & 64)
        Append(description, "MMX ");
    if (info->flags & 1)
        AppendFeature(description, "RDTSC ");
    if (info->flags & 2)
        AppendFeature(description, "CMOV ");
    if (info->flags & 4)
        AppendFeature(description, "FCMOV ");
    description[strlen(description) - 1] = 0;
    if (info->logical != 1)
    {
        char detail[256] = {};
        if (info->physical != info->logical)
            Format_14047CBE0(detail, 256, " (%i physical)", info->physical);
    }
    if (g_Priority_14B37CA20)
    {
        State* state = State_1404669C0();
        if (state && !state->mode && (state->flags & 0xf00) == 0xf00)
        {
            SetClass_1412965D0(Process_1412968E0(), 0x100);
            SetPriority_141296578(Thread_141296820(), 2);
        }
    }
}
} // namespace src_m0

// --- Merged from zqec_crc15.cpp ---
namespace src_m1 {
// Engine core: updates a running CRC-32 checksum over an input byte buffer.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

// @decomp va=0x14046dee0 symbol=CRC32_ProcessBuffer_14046DEE0 status=cleaned name=CRC32_ProcessBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE void CRC32_ProcessBuffer_14046DEE0(u32* state, const void* buffer, size_t length)
{
    u32 crc = *state;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            *state = crc;
            return;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            *state = crc;
            return;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}
} // namespace src_m1
