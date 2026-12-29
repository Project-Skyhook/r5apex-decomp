// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Stream { char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Document;
struct Local
{
    Stream copy;
    Stream& original;
    ~Local() { original = copy; }
};
}
extern "C" const char g_escape_1413252B0[256];
extern "C" bool PushString_1401F30C0(Document*, char*, unsigned);

static DECOMP_NOINLINE void Encode_1401F3300(Stream& stream, unsigned code)
{
    if (code <= 0x7f)
        *stream.output++ = char(code);
    else
    {
        if (code <= 0x7ff)
            *stream.output++ = char(0xc0 | (code >> 6));
        else
        {
            if (code <= 0xffff)
                *stream.output++ = char(0xe0 | (code >> 12));
            else
            {
                *stream.output++ = char(0xf0 | (code >> 18));
                *stream.output++ = char(0x80 | ((code >> 12) & 63));
            }
            *stream.output++ = char(0x80 | ((code >> 6) & 63));
        }
        *stream.output++ = char(0x80 | (code & 63));
    }
}

static FORCEINLINE void Error(Reader* reader, int code, size_t offset)
{
    reader->error = code;
    reader->offset = offset;
}

static FORCEINLINE unsigned Hex(Reader* reader, Stream& stream, size_t offset, unsigned& code)
{
    int error;
    code = 0;
    for (int i = 0; i < 4; ++i)
    {
        char c = *stream.cursor;
        code <<= 4;
        code += c;
        if (c >= '0' && c <= '9')
            code -= '0';
        else if (c >= 'A' && c <= 'F')
            code -= 'A' - 10;
        else if (c >= 'a' && c <= 'f')
            code -= 'a' - 10;
        else
        {
            reader->error = 8;
            reader->offset = offset;
            code = 0;
            error = reader->error;
            return error;
        }
        ++stream.cursor;
    }
    error = reader->error;
    return error;
}

static FORCEINLINE void ParseContents(Reader* reader, Stream& stream)
{
    for (;;)
    {
        char c = *stream.cursor;
        if (c == '\\')
        {
            size_t offset = stream.cursor - stream.start;
            char escape = stream.cursor[1];
            ++stream.cursor;
            char escaped = g_escape_1413252B0[(unsigned char)escape];
            if (escaped)
            {
                ++stream.cursor;
                *stream.output++ = escaped;
            }
            else if (escape == 'u')
            {
                ++stream.cursor;
                unsigned code;
                int err = Hex(reader, stream, offset, code);
                _ReadBarrier();
                if (err)
                    return;
                if (code >= 0xd800 && code <= 0xdbff)
                {
                    if (*stream.cursor != '\\' || *++stream.cursor != 'u')
                        return Error(reader, 9, offset);
                    ++stream.cursor;
                    unsigned low;
                    err = Hex(reader, stream, offset, low);
                    _ReadBarrier();
                    if (err)
                        return;
                    if (low < 0xdc00 || low > 0xdfff)
                        return Error(reader, 9, offset);
                    code = 0x10000 + (((code - 0xd800) << 10) | (low - 0xdc00));
                }
                Encode_1401F3300(stream, code);
            }
            else
                return Error(reader, 10, offset);
        }
        else if (c == '"')
        {
            ++stream.cursor;
            *stream.output++ = 0;
            return;
        }
        else if ((unsigned char)c < 0x20)
        {
            if (!c)
                return Error(reader, 11, stream.cursor - stream.start);
            return Error(reader, 10, stream.cursor - stream.start);
        }
        else
        {
            ++stream.cursor;
            *stream.output++ = c;
        }
    }
}

// @decomp va=0x1401f20f0 symbol=ParseString_1401F20F0 status=matched name=sub_1401f20f0 subsys=engine_core
extern "C" void ParseString_1401F20F0(Reader* reader, Stream* src, Document* doc, bool key)
{
    Local local = {*src, *src};
    Stream& stream = local.copy;
    ++stream.cursor;
    char* first = stream.output = stream.cursor;
    ParseContents(reader, stream);
    if (reader->error)
        return;
    unsigned length = unsigned(stream.output - first) - 1;
    if (!(key ? PushString_1401F30C0(doc, first, length) : PushString_1401F30C0(doc, first, length)))
        Error(reader, 16, stream.cursor - stream.start);
}
