// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    byte* obj = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry.serial)) == (handle >> 16) ? entry.entity : nullptr;
    return obj ? obj : nullptr;
}



namespace ServerZipline
{
extern "C" byte* GetOtherEnd_140FD89F0(byte*);
extern "C" byte* GetStart_140FD8910(byte*);
extern "C" void UpdateLine_140FD3700(byte*);
extern "C" void UpdateEntity_140C14A00(byte*);

static FORCEINLINE byte* GetEntity(byte* object)
{
    using Get = byte* (*)(byte*);
    return Field<Get*>(object, 0)[0x1a0/8](object);
}

static FORCEINLINE bool IsLine(byte* object)
{
    using Check = bool (*)(byte*);
    return Field<Check*>(object, 0)[0x310/8](object);
}

static FORCEINLINE bool IsEnd(byte* object)
{
    using Check = bool (*)(byte*);
    return Field<Check*>(object, 0)[0x318/8](object);
}

// @decomp va=0x140fdb740 symbol=ZiplineChildren_140FDB740 status=cleaned name=ZiplineChildren subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ZiplineChildren_140FDB740(byte* self)
{
    if (!Field<int>(self, 0x320))
        return;
    for (byte* child = Resolve(Field<unsigned>(self, 0x314)); child; child = Resolve(Field<unsigned>(child, 0x318)))
    {
        if (byte* entity = GetEntity(child))
        {
            UpdateEntity_140C14A00(entity);
            if (byte* other = Resolve(Field<unsigned>(entity, 0xc98)))
                if (byte* linked = GetEntity(other))
                    UpdateEntity_140C14A00(linked);
        }
        else if (IsLine(child))
        {
            byte* end = GetOtherEnd_140FD89F0(child);
            if (end && (IsLine(end) || IsEnd(end)))
                UpdateLine_140FD3700(child);
            byte* start = GetStart_140FD8910(child);
            if (start && (IsLine(start) || IsEnd(start)))
                UpdateLine_140FD3700(start);
        }
        else if (IsEnd(child))
        {
            byte* start = GetStart_140FD8910(child);
            if (start && IsLine(start))
                UpdateLine_140FD3700(start);
        }
        ZiplineChildren_140FDB740(child);
    }
}
}


