// Source Engine: Computes a CRC-32 checksum over a SendTable and its SendProps.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

extern "C" const u32 g_CrcTable_141314540[256];
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* state, const void* buffer, size_t length);

template<bool ValueFirst>
static FORCEINLINE u32 UpdateCrcByte(u32 crc, u32 value);

template<>
FORCEINLINE u32 UpdateCrcByte<false>(u32 crc, u32 value)
{
    u32 c = _mm_cvtsi128_si32(_mm_cvtsi32_si128(crc));
    return g_CrcTable_141314540[u8(c ^ value)] ^ (crc >> 8);
}

template<>
FORCEINLINE u32 UpdateCrcByte<true>(u32 crc, u32 value)
{
    u32 v = _mm_cvtsi128_si32(_mm_cvtsi32_si128(value));
    return g_CrcTable_141314540[u8(crc ^ v)] ^ (crc >> 8);
}

template<bool ValueFirst>
static FORCEINLINE void CRC32_ProcessWord(u32* state, const void* buffer, size_t length)
{
    u32 crc = *state;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 6: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 5: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            *state = crc;
            return;
        case 3: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 2: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 1: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 0:
            *state = crc;
            return;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 2: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
        case 1: crc = UpdateCrcByte<ValueFirst>(crc, *data++);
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

struct SendTable;

struct SendProp
{
    int m_Type;                     // 0x00
    int m_nBits;                    // 0x04
    u8 pad08[8];                    // 0x08
    float m_fLowValue;              // 0x10
    float m_fHighValue;             // 0x14
    u8 pad18[16];                   // 0x18
    int m_nElements;                // 0x28
    u8 pad2c[4];                    // 0x2c
    const char* m_pExcludeDTName;   // 0x30
    u8 pad38[8];                    // 0x38
    const char* m_pVarName;         // 0x40
    u8 pad48[16];                   // 0x48
    u32 m_Flags;                    // 0x58
    u8 pad5c[20];                   // 0x5c
    SendTable* m_pDataTable;        // 0x70
    u8 pad78[16];                   // 0x78
};
static_assert(sizeof(SendProp) == 136, "SendProp size");

struct SendTable
{
    SendProp* m_pProps;             // 0x00
    int m_nProps;                   // 0x08
    u8 pad0c[1208 - 12];            // 0x0c
    const char* m_pNetTableName;    // 0x4b8
};

// @decomp va=0x14021c850 symbol=SendTable_CalcCRC_14021C850 status=cleaned name=SendTable_CalcCRC subsys=engine_core
extern "C" DECOMP_NOINLINE u32 SendTable_CalcCRC_14021C850(u32* crc, SendTable* pTable)
{
    CRC32_ProcessBuffer_14046DEE0(crc, pTable->m_pNetTableName, strlen(pTable->m_pNetTableName));
    int nProps = pTable->m_nProps;
    CRC32_ProcessWord<false>(crc, &nProps, sizeof(nProps));

    for (int i = 0; i < pTable->m_nProps; ++i)
    {
        SendProp* pProp = &pTable->m_pProps[i];
        int type = pProp->m_Type;
        CRC32_ProcessWord<false>(crc, &type, sizeof(type));

        CRC32_ProcessBuffer_14046DEE0(crc, pProp->m_pVarName, strlen(pProp->m_pVarName));

        int flags = pProp->m_Flags;
        CRC32_ProcessWord<false>(crc, &flags, sizeof(flags));

        if (pProp->m_Type == 10)
        {
            const char* name = pProp->m_pDataTable->m_pNetTableName;
            CRC32_ProcessBuffer_14046DEE0(crc, name, strlen(name));
        }
        else if (bool((pProp->m_Flags >> 6) & 1))
        {
            const char* name = pProp->m_pExcludeDTName;
            CRC32_ProcessBuffer_14046DEE0(crc, name, strlen(name));
        }
        else
        {
            if (pProp->m_Type == 5)
            {
                int nElements = pProp->m_nElements;
                CRC32_ProcessWord<false>(crc, &nElements, sizeof(nElements));
            }
            else
            {
                float low = pProp->m_fLowValue;
                CRC32_ProcessWord<true>(crc, &low, sizeof(low));
                float high = pProp->m_fHighValue;
                CRC32_ProcessWord<true>(crc, &high, sizeof(high));
                int nBits = pProp->m_nBits;
                CRC32_ProcessWord<false>(crc, &nBits, sizeof(nBits));
            }
        }
    }
    return *crc;
}
