// @decomp-ltcg
#include <string.h>
#include "networksystem/message_checked_bits.h"
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

using NetMessageWriter::Writer;

static FORCEINLINE void WriteOneBit(Writer* writer, byte value)
{
    if (writer->position + 1 > writer->bits)
    {
        writer->overflow = true;
        return;
    }
    if (!writer->overflow)
    {
        s64 bit = writer->position;
        auto* base = reinterpret_cast<byte*>(writer->data);
        byte& target = base[bit >> 3];
        if (value)
            target |= 1u << (bit & 7);
        else
            target &= ~(1u << (bit & 7));
        ++writer->position;
    }
}

struct CLC_FileCRCCheckMsg
{
    u8 header[0x20];
    char m_szPathID[260];
    char m_szFilename[260];
    u32 m_CRC;
};

extern "C" const char* const g_CrcPathIds_141306E80[2];
extern "C" const char* const g_AssetDirectories_141306E90[4];
using NetMessageWriter::WriteCheckedBits_1401F9620;
extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" int AssetDirectoryIndex_140352AF0(const char*);

// @decomp va=0x140352c60 symbol=CLC_FileCRCCheck_vfunc_5 status=cleaned name=CLC_FileCRCCheck::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CLC_FileCRCCheck_vfunc_5(const CLC_FileCRCCheckMsg* self, Writer* buf)
{
    WriteOneBit(buf, 0);
    s32 pathIdx = -1;
    for (u32 i = 0; i < 2; ++i)
    {
        if (Compare_140466D30(self->m_szPathID, g_CrcPathIds_141306E80[i]) == 0)
        {
            pathIdx = (s32)i;
            break;
        }
    }
    if (pathIdx == -1)
    {
        WriteCheckedBits_1401F9620(buf, 0, 2);
        WriteString_14046DE30(buf, self->m_szPathID);
    }
    else
    {
        WriteCheckedBits_1401F9620(buf, pathIdx + 1, 2);
    }
    s32 pfxIdx = AssetDirectoryIndex_140352AF0(self->m_szFilename);
    const char* filename = self->m_szFilename;
    if (pfxIdx == -1)
    {
        WriteCheckedBits_1401F9620(buf, 0, 3);
    }
    else
    {
        WriteCheckedBits_1401F9620(buf, pfxIdx + 1, 3);
        const char* pfx = g_AssetDirectories_141306E90[pfxIdx];
        filename = self->m_szFilename + 1 + strlen(pfx);
    }
    WriteString_14046DE30(buf, filename);
    WriteCheckedBits_1401F9620(buf, (s32)self->m_CRC, 32);
    return !buf->overflow;
}
}
