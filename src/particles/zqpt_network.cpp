// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern u8* g_pNetGlobals_14d4ec368;

static __forceinline void MarkDirty(u8* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + index, 0x200);
    }
}

template<typename T>
static __forceinline void SetField(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        MarkDirty(self);
        field = value;
    }
}

extern "C" void Warning_1408ddb70(const char*, ...);
extern "C" void Update_140b99b60(u8*);
extern "C" void RefreshEntityCollision_140CFA810(u8*);
extern "C" void SetCollisionMode_140b72690(u8*, int);
extern "C" void RefreshState_140d649b0(u8*);
extern "C" void SetCollisionFlags_140b72a90(u8*, int);

// @decomp va=0x140b5a1e0 symbol=EnableHighlighting status=cleaned name=sub_140b5a1e0 subsys=particles
extern "C" DECOMP_NOINLINE bool EnableHighlighting(u8* self)
{
    u32 flags = *reinterpret_cast<u32*>(self + 0xd8);
    if (!(static_cast<u8>(flags >> 15) & 1))
    {
        if (*reinterpret_cast<int*>(self + 0x88) != *reinterpret_cast<int*>(g_pNetGlobals_14d4ec368 + 0x40))
        {
            Warning_1408ddb70("Highlight: at least one highlight setter should be called at creation time to enable later usage of highlightings.\n");
            return false;
        }
        SetField(self, 0xd8, flags | 0x8000);
    }
    return true;
}

// @decomp va=0x140b99c10 symbol=UpdateOwnerTimestamp status=cleaned name=sub_140b99c10 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateOwnerTimestamp(u8* self)
{
    Update_140b99b60(self);
    u8* globals = g_pNetGlobals_14d4ec368;
    const float& time = *reinterpret_cast<float*>(globals + 0x10);
    u8* owner = *reinterpret_cast<u8**>(self + 8);
    float& field = *reinterpret_cast<float*>(owner + 0x66f8);
    if (field != time)
    {
        MarkDirty(owner);
        field = time;
    }
}

// @decomp va=0x140b55aa0 symbol=SetEntityInterval status=cleaned name=sub_140b55aa0 subsys=particles
extern "C" DECOMP_NOINLINE void SetEntityInterval(u8* __restrict self, float delay, float duration)
{
    float start = *reinterpret_cast<float*>(g_pNetGlobals_14d4ec368 + 0x28) + delay;
    SetField(self, 0x15b4, start);
    SetField(self, 0x15b8, *reinterpret_cast<float*>(self + 0x15b4) + duration);
}

// @decomp va=0x140b6cd20 symbol=RefreshCollisionFlags status=cleaned name=sub_140b6cd20 subsys=particles
extern "C" DECOMP_NOINLINE void RefreshCollisionFlags(u8* self)
{
    RefreshEntityCollision_140CFA810(self);
    SetCollisionMode_140b72690(self + 0x328, 0);
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    if (static_cast<u8>(flags >> 1) & 1)
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + *reinterpret_cast<short*>(self + 0x58), 4);
        RefreshState_140d649b0(self);
    }
    else if (!(flags & 1))
    {
        u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
        _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + *reinterpret_cast<short*>(self + 0x58), 8);
        RefreshState_140d649b0(self);
    }
    SetCollisionFlags_140b72a90(self + 0x328, *reinterpret_cast<int*>(self + 0x350) | 0x1000);
}
