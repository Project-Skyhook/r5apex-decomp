#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

namespace
{
struct WeaponField
{
    u16 type, flags;
    u32 offset;
};

struct FieldIndex
{
    u16 index, flags;
};

struct FieldList
{
    void* reserved;
    const WeaponField* fields;
    const FieldIndex* indices;
    u32 capacity;
    u32 count;
};

static FORCEINLINE void FormatOne(const byte* data, u16 type, unsigned offset)
{
    if (!data)
        return;
    char text[256];
    switch (type)
    {
    case 0:
        Format_14047CBE0(text, sizeof(text), "%s", data[offset] ? "true" : "false");
        break;
    case 1:
        Format_14047CBE0(text, sizeof(text), "%i", *reinterpret_cast<const int __unaligned*>(data + offset));
        break;
    case 2:
        Format_14047CBE0(text, sizeof(text), "%g", *reinterpret_cast<const float __unaligned*>(data + offset));
        break;
    case 3:
    {
        const float __unaligned* p = reinterpret_cast<const float __unaligned*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g", p[0], p[1]);
        break;
    }
    case 4:
    {
        const float __unaligned* p = reinterpret_cast<const float __unaligned*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g %g", p[0], p[1], p[2]);
        break;
    }
    case 5:
    case 6:
    case 7:
        Format_14047CBE0(text, sizeof(text), "\"%s\"", *reinterpret_cast<const char* const __unaligned*>(data + offset));
        break;
    case 8:
    case 9:
        return;
    }
}
}

// @decomp va=0x140fb4290 symbol=FormatWeaponFields_140FB4290 status=cleaned name=sub_140fb4290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FormatWeaponFields_140FB4290(const byte* data, const FieldList* list)
{
    data = PointerOps::ThroughCarry(data);
    for (u32 i = 0; i < list->count; ++i)
    {
        data = PointerOps::ThroughCarry(data);
        const WeaponField& field = list->fields[list->indices[i].index];
        FormatOne(data, field.type, field.offset);
    }
}
