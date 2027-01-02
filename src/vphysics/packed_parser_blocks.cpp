#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Header
{
    u32 version;
    u16 count;
    u16 reserved[2];
    u16 dataOffset;
};
struct Token
{
    u16 kind, group, field, value;
};
struct Property
{
    const char* name;
    int offset, type;
    u32 flags;
    int capacity;
    u64 reserved;
};
struct Group
{
    const char* name;
    Property* properties;
    u64 reserved;
};
extern "C" Group g_PhysicsGroups_14171F280[];
struct Parser
{
    void* methods;
    Header* header;
    Token* tokens;
    u16* offsets;
    const char* strings;
    int cursor, block;
    const char* String(u16 i) const { return strings + offsets[i]; }
};
struct Handler
{
    struct Table
    {
        void (*Parse)(Handler*, byte*, const char*, const char*);
        void (*Reset)(Handler*);
    }* methods;
};

static DECOMP_NOINLINE void ParsePacked_140595B50(Parser* parser, byte* out,
    const char*, const Property*, Handler* handler)
{
    for (int i = parser->cursor; i < parser->header->count; ++i)
    {
        const Token& token = parser->tokens[i];
        if (token.kind == 2)
        {
            parser->cursor = i + 1;
            while (parser->cursor < parser->header->count)
            {
                int next = parser->cursor++;
                if (parser->tokens[next].kind == 1)
                {
                    parser->block = next;
                    break;
                }
            }
            return;
        }
        if (token.kind != 0)
            continue;
        const char* name;
        if (token.group < 7)
        {
            const Property& property = g_PhysicsGroups_14171F280[token.group].properties[token.field];
            if (!(property.flags & 3))
            {
                byte* dst = out + property.offset;
                const byte* data = reinterpret_cast<const byte*>(parser->header) + parser->header->dataOffset + token.value;
                switch (property.type)
                {
                case 1:
                case 2:
                case 5:
                    memcpy(dst, data, 4);
                    break;
                case 3:
                    memcpy(dst, data, 12);
                    break;
                case 4:
                    strncpy(reinterpret_cast<char*>(dst), parser->String(token.value), property.capacity);
                    if (property.capacity > 0)
                        dst[property.capacity - 1] = 0;
                    break;
                case 6:
                    memcpy(dst, data, 16);
                    break;
                }
                continue;
            }
            name = property.name;
        }
        else
            name = parser->String(token.field);
        if (handler)
            handler->methods->Parse(handler, out, name, parser->String(token.value));
    }
}
}

// @decomp va=0x140595ec0 size=95 status=cleaned subsys=physics symbol=VPhysParser_vfunc3_w3d
extern "C" DECOMP_NOINLINE void VPhysParser_vfunc3_w3d(
    Parser* self, u8* out, Handler* stream)
{
    out = PointerOps::ThroughCarry(out);
    if (stream) {
        stream->methods->Reset(stream);
    } else {
        memset(out, 0, 0x658);
    }
    out[0x650] = 0;
    ParsePacked_140595B50(self, out, nullptr, nullptr, stream);
}

// @decomp va=0x140595f80 size=103 status=cleaned subsys=physics symbol=VPhysParser_vfunc5_w3d
extern "C" DECOMP_NOINLINE void VPhysParser_vfunc5_w3d(
    Parser* self, u8* out, Handler* stream)
{
    out = PointerOps::ThroughCarry(out);
    if (stream) {
        stream->methods->Reset(stream);
    } else {
        memset(out, 0, 0xb4);
        *reinterpret_cast<s64*>(out + 0x78) = -1;
    }
    out[0xb2] = 1;
    ParsePacked_140595B50(self, out, nullptr, nullptr, stream);
}

// @decomp va=0x140596140 symbol=CVPhysicsPackedParser_vfunc10 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc10(Parser* self, byte* out, Handler* stream)
{
    out = PointerOps::ThroughCarry(out);
    if (stream)
        stream->methods->Reset(stream);
    else
    {
        const int invalid = -1;
        const int zero = 0;
        memcpy(out, &invalid, sizeof(invalid));
        memcpy(out + 4, &zero, sizeof(zero));
    }
    ParsePacked_140595B50(self, out, nullptr, nullptr, stream);
}
