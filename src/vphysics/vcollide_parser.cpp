#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include "physics_text_parser.h"

namespace
{
struct Solid
{
    u16 type;
    u16 values[3];
};
struct Header
{
    u32 version;
    u16 count;
    u16 descriptionSize;
    u32 reserved;
};
struct ParserBase
{
    static FORCEINLINE void* operator new(size_t n) noexcept { return MemAlloc_Get()->AllocImpl(n); }
};
struct PackedParser : ParserBase
{
    void** methods;
    Header* header;
    Solid* solids;
    byte* data;
    byte* end;
    int index;
    int current;
    FORCEINLINE PackedParser(Header* header);
};
struct TextParser : ParserBase
{
    PhysicsTextParser::State state;
    FORCEINLINE TextParser(Header* header);
};
static_assert(offsetof(TextParser, state) == 0 && sizeof(TextParser) == sizeof(PhysicsTextParser::State),
              "Text parser allocation layout");
extern "C" void* g_PackedMethods_1413A9CD0[];
extern "C" void* g_TextMethods_1413A9DB8[];
extern "C" void Error_140464C60(const char*, ...);

PackedParser::PackedParser(Header* header)
{
    methods = g_PackedMethods_1413A9CD0;
    this->header = header;
    index = 0;
    solids = reinterpret_cast<Solid*>(header + 1);
    data = reinterpret_cast<byte*>(header + 1) + header->count * sizeof(Solid);
    end = reinterpret_cast<byte*>(header) + (size_t(header->descriptionSize) + size_t(header->count) * 4 + 6) * 2;
    if (header->version != 0x100)
        Error_140464C60("Bad packed vcollide!\n");
    while (index < this->header->count)
    {
        int i = index;
        u16 type = solids[i].type;
        index = i + 1;
        if (type == 1)
        {
            current = i;
            break;
        }
    }
}

TextParser::TextParser(Header* header)
{
    state.methods = g_TextMethods_1413A9DB8;
    state.current = reinterpret_cast<const char*>(header);
    NextBlock_140593410(&state);
}
}

// @decomp va=0x140596650 symbol=VCollide_CreateParser_140596650 status=cleaned name=VCollide_CreateParser subsys=physics
extern "C" DECOMP_NOINLINE void* VCollide_CreateParser_140596650(Header* header, bool packed)
{
    if (packed)
        return new PackedParser(PointerOps::ThroughCarry(header));
    return new TextParser(header);
}
