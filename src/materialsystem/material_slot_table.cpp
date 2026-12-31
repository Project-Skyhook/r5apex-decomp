#include "tier0/index_bits.h"
#include "tier0/memalloc.h"

struct MaterialSlot
{
    u16 key, offset;
    u8 type;
    u8 pad05;
};
static_assert(sizeof(MaterialSlot) == 6, "Material slot layout");

struct MaterialSlotTable
{
    MaterialSlot* entries;
    byte* buffers[2];
    u16 count;
};

extern "C" u16 Lookup_1403DB220(const char*);
extern "C" const u8 g_Compatible_14130A0D0[10][10];
extern "C" u32 g_MaterialSlotMisses_1696A9FBC;

// @decomp va=0x1403dda00 symbol=MaterialSlot_FindCompatible status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE s16 MaterialSlot_FindCompatible(MaterialSlotTable* table, const char* name, int kind, int flags)
{
    u16 key = Lookup_1403DB220(name);
    if (key != 0xffff)
    {
        for (u64 i = 0; i < table->count; ++i)
        {
            if (table->entries[i].key == key)
            {
                if (kind == 11 || g_Compatible_14130A0D0[kind][table->entries[i].type])
                    return static_cast<u16>(i);
                return -1;
            }
        }
    }
    if (!(flags & 1))
        ++g_MaterialSlotMisses_1696A9FBC;
    return -1;
}

extern "C" void sub_1403dce40(u8* desc, void** slot);

// @decomp va=0x1403dcec0 symbol=MaterialSlot_ReleaseAll status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void MaterialSlot_ReleaseAll(MaterialSlotTable* table, int buffer)
{
    for (u64 i = 0; i < table->count; ++i)
    {
        MaterialSlot* slot = &table->entries[(int)i];
        switch ((unsigned)slot->type)
        {
        case 7:
        {
            auto** field = reinterpret_cast<void**>(table->buffers[buffer] + slot->offset);
            void* value = *field;
            if (value)
            {
                MemAlloc_Get()->FreeImpl(value);
                *field = nullptr;
            }
            break;
        }
        case 8:
            sub_1403dce40(reinterpret_cast<u8*>(slot), reinterpret_cast<void**>(table->buffers[buffer] + slot->offset));
            break;
        }
    }
}

extern "C" u32 g_MaterialLookupMisses_1696A9FB8;
extern "C" u32 g_MaterialTypeMisses_1696A9FB4;

// @decomp va=0x1403ddab0 symbol=MaterialSlot_FindPreferred status=cleaned name=MaterialSlot_FindPreferred subsys=rendering
extern "C" DECOMP_NOINLINE s16 MaterialSlot_FindPreferred(MaterialSlotTable* table, const char* name, const int* kinds,
                                          int count, int flags, int* selected)
{
    u16 key = Lookup_1403DB220(name);
    if (key != 0xffff)
    {
        for (u64 i = 0; i < table->count; ++i)
        {
            if (table->entries[i].key == key)
            {
                int type = table->entries[i].type;
                for (int j = 0; j < count; ++j)
                {
                    if (type == kinds[j])
                    {
                        *selected = IndexOps::ThroughCarry(kinds[j]);
                        return static_cast<u16>(i);
                    }
                }
                for (s64 j = 0; j < count; ++j)
                {
                    if (g_Compatible_14130A0D0[kinds[j]][type])
                    {
                        *selected = kinds[j];
                        return static_cast<u16>(i);
                    }
                }
                if (!(flags & 1))
                    ++g_MaterialTypeMisses_1696A9FB4;
                *selected = 9;
                return -1;
            }
        }
    }
    if (!(flags & 1))
        ++g_MaterialLookupMisses_1696A9FB8;
    return -1;
}
