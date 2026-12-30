// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier1/stricmp.h"
#include "tier1/string_to_int4.h"
#include <intrin.h>

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* color, int, const char* text)
{
    ParseInt4(color, text);
}

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}

extern "C" bool MoverKeyValue_140DEFFC0(u8*, const char*, const char*);

static FORCEINLINE void SetValue(u8* entity, u8& field, const int& value)
{
    if (field != u8(value))
    {
        NetworkStateChanged(entity);
        field = u8(value);
    }
}

static FORCEINLINE void SetColor(u8* entity, u8* dest, const char* value)
{
    int color[4];
    StringToInt4_14047D7F0(color, 0, value);
    SetValue(entity, dest[0], color[0]);
    SetValue(entity, dest[1], color[1]);
    SetValue(entity, dest[2], color[2]);
}
}

// @decomp va=0x140c21de0 size=477 symbol=ScriptMoverKeyValue_140C21DE0 status=cleaned name=ScriptMoverKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ScriptMoverKeyValue_140C21DE0(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "BreakZiplines"))
    {
        entity[0x14a8] = ToInt_1411ADD80(value) != 0;
        return true;
    }
    if (!Compare_140466D30(key, "AllowZiplines"))
    {
        const auto allow = ToInt_1411ADD80(value) != 0;
        _ReadWriteBarrier();
        auto& flags = *reinterpret_cast<volatile u32*>(entity + 0xd8);
        constexpr u32 kAllowZiplines = 1u << 20;
        u32 oldFlags;
        u32 updated;
        if (!allow)
        {
            oldFlags = flags;
            updated = oldFlags & ~kAllowZiplines;
        }
        else
        {
            oldFlags = flags;
            updated = oldFlags | kAllowZiplines;
        }
        if (oldFlags != updated)
        {
            NetworkStateChanged(entity);
            flags = updated;
        }
        return true;
    }
    if (!Compare_140466D30(key, "rendercolorfriendly"))
    {
        SetColor(entity, entity + 0x1391, value);
        if (entity[0x1390] != 1)
        {
            NetworkStateChanged(entity);
            entity[0x1390] = 1;
        }
        return true;
    }
    return MoverKeyValue_140DEFFC0(entity, key, value);
}
