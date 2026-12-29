// KeyValues token reader.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);

extern "C" bool EatComment_14047DD40(Buffer*);
extern "C" void GetQuoted_14047E6C0(Buffer*, void*);
extern "C" void ReportError_140472C70(byte, const char*);
extern "C" byte g_Escapes_141F08020, g_Literal_141F09240;
extern "C" char g_Token_167F4F640[1024];

static FORCEINLINE const byte* Peek(Buffer* b)
{
    if (b->error & 2)
        return nullptr;
    bool valid = CheckGet_14047E850(b, 1);
    b->error &= ~2;
    if (!valid)
        return nullptr;
    return b->data + (b->get - b->offset);
}

static FORCEINLINE void Advance(Buffer* b)
{
    ++b->get;
    if (b->get > b->maxPut)
        b->error |= 2;
    else
    {
        b->error &= ~2;
        if (b->get < b->offset || b->get >= b->offset + b->capacity)
            b->getOverflow(b, -1);
    }
}

static FORCEINLINE bool IsSpace(byte c)
{
    return (c >= 9 && c <= 13) || c == 32;
}

// @decomp va=0x140473350 symbol=ReadToken_140473350 status=matched name=KeyValues_ReadToken subsys=engine_core
extern "C" const char* ReadToken_140473350(byte* kv, Buffer* b, bool* __restrict quoted, bool* __restrict conditional)
{
    *quoted = false;
    *conditional = false;
    if (b->error)
        return nullptr;
    do
    {
        if (b->flags & 1)
        {
            if (b->error)
                return nullptr;
            while (CheckGet(b, 1))
            {
                ptrdiff_t pos = b->get;
                u64 start;
                _subborrow_u64(0, reinterpret_cast<u64>(b->data), b->offset, &start);
                byte c = reinterpret_cast<byte*>(start)[pos];
                if (c < 9)
                    break;
                _WriteBarrier();
                if (c > 13 && c != 32)
                    break;
                b->get = pos + 1;
            }
        }
        if (b->error)
            return nullptr;
    } while (EatComment_14047DD40(b));

    const byte* current = Peek(b);
    if (!current)
        return nullptr;
    if (*current == '"')
    {
        *quoted = true;
        GetQuoted_14047E6C0(b, !kv[41] ? &g_Literal_141F09240 : &g_Escapes_141F08020);
        return g_Token_167F4F640;
    }
    if (*current == '{' || *current == '}')
    {
        g_Token_167F4F640[0] = *current;
        g_Token_167F4F640[1] = 0;
        Advance(b);
        return g_Token_167F4F640;
    }

    bool bracket = false;
    bool overflow = false;
    int count = 0;
    while ((current = Peek(b)) != nullptr)
    {
        byte c = *current;
        if (!c || c == '"' || c == '{' || c == '}')
            break;
        if (c == '[')
            bracket = true;
        else if (c == ']')
        {
            if (bracket)
            {
                bracket = false;
                *conditional = true;
            }
        }
        else if (IsSpace(c) && !bracket)
            break;
        if (count < 1023)
            g_Token_167F4F640[count++] = c;
        else if (!overflow)
        {
            overflow = true;
            ReportError_140472C70(c, " ReadToken overflow");
        }
        Advance(b);
    }
    g_Token_167F4F640[count] = 0;
    return g_Token_167F4F640;
}
