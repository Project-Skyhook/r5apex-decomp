#include "tier0/platform.h"

struct RsonToken_446450
{
    u32 m_nOffset;    // +0x00
    u8 pad_04[0x0a];
    u16 m_nType;      // +0x0e
    u8 pad_10[0x08];
};
static_assert(sizeof(RsonToken_446450) == 0x18, "RsonToken_446450");

struct RsonParser_446450
{
    const char* m_pFilename;   // +0x00
    const char* m_pSource;     // +0x08
    RsonToken_446450* m_pToks; // +0x10
    u32 m_nStartTok;           // +0x18
    u32 m_nNumToks;            // +0x1c
};

extern "C" const char* Rson_Fmt_140437B60(const char* fmt, ...);
extern "C" const char* Rson_Fmt2_140437C30(const char* fmt, ...);
extern "C" u8 g_rsonVerbose_14D403A2B;
extern "C" void ConMsg_1401EAF50(s32 level, const char* fmt, ...);

// @decomp va=0x140446450 symbol=RSON_MatchClosingBracket_140446450 status=cleaned name=RSON_MatchClosingBracket subsys=rendering
extern "C" DECOMP_NOINLINE bool RSON_MatchClosingBracket_140446450(
    RsonParser_446450* self, u16 closeTok, u32* pIdx)
{
    u32 idx = *pIdx;
    while (idx != self->m_nNumToks)
    {
        u16 tok = self->m_pToks[idx].m_nType;
        ++idx;
        if (tok == closeTok)
        {
            *pIdx = idx;
            return true;
        }
        if (tok == '[' || tok == '{')
        {
            if (!RSON_MatchClosingBracket_140446450(self, static_cast<u16>(tok + 2), &idx))
                return false;
        }
    }
    u32 off = self->m_pToks[self->m_nStartTok].m_nOffset;
    const char* src = self->m_pSource;
    u32 line = 1;
    u32 col = 1;
    for (u32 i = 0; i != off; ++i)
    {
        u8 ch = static_cast<u8>(src[i]);
        if (ch == '\n')
        {
            ++line;
            col = 1;
        }
        else if (ch == '\t')
        {
            col = (col & ~3u) + 5;
        }
        else
        {
            ++col;
        }
    }
    const char* loc = Rson_Fmt_140437B60("%s(%u,%u)", self->m_pFilename, line, col);
    const char* msg = Rson_Fmt2_140437C30("No matching '%c' for array starting at %s", static_cast<s16>(closeTok), loc);
    if (g_rsonVerbose_14D403A2B)
        ConMsg_1401EAF50(5, "%s\n", msg);
    return false;
}
